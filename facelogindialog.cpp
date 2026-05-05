/*==============================================================
 * facelogindialog.cpp
 *
 * Face enrollment + recognition using OpenCV LBPH.
 *
 * SETUP (do once before building):
 *  1. Install OpenCV 4.x with opencv_contrib:
 *       vcpkg install opencv[contrib] --triplet x64-mingw-dynamic
 *     OR download pre-built opencv-4.x-vc14_vc15 and add contrib.
 *  2. Copy haarcascade_frontalface_default.xml to the directory
 *     where Smart_Waste_App.exe is generated
 *     (usually: build/Desktop_Qt_.../Smart_Waste_App.exe)
 *     The file is at: <opencv>/data/haarcascades/
 *  3. In CMakeLists.txt: find_package(OpenCV REQUIRED) is already set.
 *
 * Face data lives in: {exe_dir}/face_data/{id_employe}/sample_NNN.jpg
 *============================================================*/

#include "facelogindialog.h"

#include <opencv2/opencv.hpp>
#include <opencv2/face.hpp>          // LBPHFaceRecognizer (opencv_contrib)

#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>
#include <QFont>
#include <QFileInfo>
#include <QThread>
#include <QDialog>
#include <QDialogButtonBox>
#include <QLineEdit>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <QEasingCurve>
#include <QEventLoop>

#include <vector>

namespace {
static cv::Mat normalizeFacePatch(const cv::Mat &grayFace)
{
    cv::Mat resized;
    cv::resize(grayFace, resized, cv::Size(128, 128));

    cv::Mat denoised;
    cv::GaussianBlur(resized, denoised, cv::Size(3, 3), 0.0);

    cv::Mat normalized;
    cv::equalizeHist(denoised, normalized);
    return normalized;
}

static double blurScoreVariance(const cv::Mat &grayFace)
{
    cv::Mat lap;
    cv::Laplacian(grayFace, lap, CV_64F);
    cv::Scalar mean, stddev;
    cv::meanStdDev(lap, mean, stddev);
    return stddev[0] * stddev[0];
}
}

// ============================================================
//  CONSTRUCTOR
// ============================================================
FaceLoginDialog::FaceLoginDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUI();
    applyStyles();
    loadEmployees();

    // Force DirectShow first on Windows. MSMF and GStreamer can report opened
    // successfully while still yielding empty frames in this app.
    cv::VideoCapture *cap = new cv::VideoCapture(0, cv::CAP_DSHOW);
    if (!cap->isOpened()) {
        cap->open(0);
    }

    bool cameraReady = false;
    if (cap->isOpened()) {
        cap->set(cv::CAP_PROP_FRAME_WIDTH,  640);
        cap->set(cv::CAP_PROP_FRAME_HEIGHT, 480);
        cap->set(cv::CAP_PROP_FPS,          20);

        QThread::msleep(400);

        cv::Mat dummy;
        for (int i = 0; i < 10; ++i) {
            cap->read(dummy);
        }

        cv::Mat probe;
        if (cap->read(probe) && !probe.empty()) {
            cameraReady = true;
            qDebug() << "Camera opened successfully on index 0"
                     << "frame size"
                     << cap->get(cv::CAP_PROP_FRAME_WIDTH)
                     << "x" << cap->get(cv::CAP_PROP_FRAME_HEIGHT);
        } else {
            qDebug() << "Camera opened, but first real frame was empty";
        }
    } else {
        qDebug() << "Camera FAILED to open";
    }

    m_cap = cap;

    // ── Load Haar cascade ─────────────────────────────────
    cv::CascadeClassifier *cascade = new cv::CascadeClassifier();
    QString appDir = QApplication::applicationDirPath();
    QStringList cascadeCandidates = {
        appDir + "/haarcascade_frontalface_default.xml",
        appDir + "/../haarcascade_frontalface_default.xml",
        "C:/opencv/data/haarcascades/haarcascade_frontalface_default.xml",
        "C:/tools/opencv/data/haarcascades/haarcascade_frontalface_default.xml",
        "C:/msys64/mingw64/share/opencv4/haarcascades/haarcascade_frontalface_default.xml"
    };
    bool cascadeLoaded = false;
    for (const QString &p : cascadeCandidates) {
        if (QFileInfo::exists(p) && cascade->load(p.toStdString())) {
            cascadeLoaded = true;
            qDebug() << "Cascade loaded from:" << p;
            break;
        }
    }
    if (!cascadeLoaded) {
        m_status->setText(
            "<b style='color:#c0392b;'>Detecteur de visage introuvable.<br>"
            "Copiez haarcascade_frontalface_default.xml dans le dossier de l'exe.</b>");
    }
    m_cascade = cascade;

    // ── Create LBPH recognizer ────────────────────────────
    auto *recPtr = new cv::Ptr<cv::face::LBPHFaceRecognizer>(
        cv::face::LBPHFaceRecognizer::create(1, 8, 8, 8, 85.0)
        );
    m_recognizer = recPtr;

    // ── Train on existing face data ───────────────────────
    trainModel();

    // ── Start frame timer (20 fps) ────────────────────────
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &FaceLoginDialog::processFrame);
    if (cameraReady) {
        m_timer->start(50);
    } else if (!cameraReady) {
        m_status->setText("<b style='color:#c0392b;'>Impossible d'ouvrir la camera.</b>");
    }
}

// ============================================================
//  DESTRUCTOR
// ============================================================
FaceLoginDialog::~FaceLoginDialog()
{
    if (m_timer) m_timer->stop();

    if (m_cap) {
        cv::VideoCapture *cap = static_cast<cv::VideoCapture*>(m_cap);
        cap->release();
        delete cap;
    }
    if (m_cascade)
        delete static_cast<cv::CascadeClassifier*>(m_cascade);

    if (m_recognizer)
        delete static_cast<cv::Ptr<cv::face::LBPHFaceRecognizer>*>(m_recognizer);
}

// ============================================================
//  UI SETUP
// ============================================================
void FaceLoginDialog::setupUI()
{
    setWindowTitle("Connexion par Reconnaissance Faciale");
    setFixedSize(1000, 620);

    QHBoxLayout *root = new QHBoxLayout(this);
    root->setSpacing(20);
    root->setContentsMargins(20, 20, 20, 20);

    // ── Left: camera feed ─────────────────────────────────
    QVBoxLayout *leftCol = new QVBoxLayout();
    leftCol->setSpacing(10);

    QLabel *camTitle = new QLabel("Flux Camera en Direct");
    camTitle->setAlignment(Qt::AlignCenter);
    camTitle->setObjectName("sectionTitle");

    m_feed = new QLabel();
    m_feed->setFixedSize(640, 480);
    m_feed->setAlignment(Qt::AlignCenter);
    m_feed->setObjectName("cameraFeed");
    m_feed->setText("Demarrage de la camera...");

    leftCol->addWidget(camTitle);
    leftCol->addWidget(m_feed);

    // ── Right: controls ───────────────────────────────────
    QVBoxLayout *rightCol = new QVBoxLayout();
    rightCol->setSpacing(14);

    QLabel *title = new QLabel("Reconnaissance\nFaciale");
    title->setAlignment(Qt::AlignCenter);
    title->setObjectName("dialogTitle");

    m_status = new QLabel("Initialisation...");
    m_status->setAlignment(Qt::AlignCenter);
    m_status->setWordWrap(true);
    m_status->setObjectName("statusLabel");
    m_status->setMinimumHeight(80);

    // divider
    QFrame *div = new QFrame();
    div->setFrameShape(QFrame::HLine);
    div->setStyleSheet("color:#ddd;");

    m_enrollTitle = new QLabel("Enregistrer un Employe");
    m_enrollTitle->setAlignment(Qt::AlignCenter);
    m_enrollTitle->setObjectName("sectionTitle");

    m_enrollCombo = new QComboBox();
    m_enrollCombo->setMinimumHeight(38);

    m_progress = new QProgressBar();
    m_progress->setRange(0, ENROLL_SAMPLES);
    m_progress->setValue(0);
    m_progress->setVisible(false);
    m_progress->setTextVisible(true);
    m_progress->setFormat("Capture %v / %m");

    m_enrollBtn = new QPushButton("Enregistrer Visage");
    m_enrollBtn->setObjectName("enrollBtn");
    m_enrollBtn->setMinimumHeight(44);
    m_enrollBtn->setCursor(Qt::PointingHandCursor);

    m_cancelBtn = new QPushButton("Annuler");
    m_cancelBtn->setObjectName("cancelBtn");
    m_cancelBtn->setMinimumHeight(44);
    m_cancelBtn->setCursor(Qt::PointingHandCursor);

    rightCol->addWidget(title);
    rightCol->addWidget(m_status);
    rightCol->addWidget(div);
    rightCol->addWidget(m_enrollTitle);
    rightCol->addWidget(m_enrollCombo);
    rightCol->addWidget(m_progress);
    rightCol->addWidget(m_enrollBtn);
    rightCol->addStretch();
    rightCol->addWidget(m_cancelBtn);

    root->addLayout(leftCol);
    root->addLayout(rightCol);

    connect(m_enrollBtn,  &QPushButton::clicked, this, &FaceLoginDialog::onEnrollClicked);
    connect(m_cancelBtn,  &QPushButton::clicked, this, &QDialog::reject);
}

void FaceLoginDialog::applyStyles()
{
    setStyleSheet(
        "QDialog { background-color: #f8f9fa; }"

        "QLabel#dialogTitle {"
        "  font-size: 22pt; font-weight: 800; color: #8e944e;"
        "  background: transparent; padding: 10px; }"

        "QLabel#sectionTitle {"
        "  font-size: 11pt; font-weight: 700; color: #2C3E50;"
        "  background: transparent; }"

        "QLabel#statusLabel {"
        "  background-color: white; border: 2px solid #e0e0e0;"
        "  border-radius: 10px; padding: 12px; font-size: 10pt;"
        "  color: #2C3E50; }"

        "QLabel#cameraFeed {"
        "  background-color: #1a1a2e; border: 3px solid #8e944e;"
        "  border-radius: 12px; color: white; font-size: 11pt; }"

        "QComboBox {"
        "  border: 2px solid #e0e0e0; border-radius: 8px;"
        "  padding: 6px 12px; background: white; color: #2C3E50;"
        "  font-size: 9.5pt; }"
        "QComboBox QAbstractItemView {"
        "  background: white; color: #2C3E50; selection-background-color: #8e944e; }"

        "QProgressBar {"
        "  border: 2px solid #8e944e; border-radius: 8px;"
        "  background: #f0f0f0; text-align: center; color: #2C3E50; }"
        "QProgressBar::chunk { background: #8e944e; border-radius: 6px; }"

        "QPushButton#enrollBtn {"
        "  background: #8e944e; color: white; border: none;"
        "  border-radius: 10px; font-size: 10pt; font-weight: bold; }"
        "QPushButton#enrollBtn:hover { background: #6d7339; }"

        "QPushButton#cancelBtn {"
        "  background: white; color: #8e944e;"
        "  border: 2px solid #8e944e; border-radius: 10px;"
        "  font-size: 10pt; font-weight: bold; }"
        "QPushButton#cancelBtn:hover { background: #f5f5f5; }"
        );
}

// ============================================================
//  LOAD EMPLOYEES FROM DB
// ============================================================
void FaceLoginDialog::loadEmployees()
{
    m_emps.clear();
    QSqlQuery q;
    if (!q.exec("SELECT ID_EMPLOYE, NOM, PRENOM FROM EMPLOYE ORDER BY NOM, PRENOM")) {
        qWarning() << "FaceLogin: failed to load employees:" << q.lastError().text();
        return;
    }
    while (q.next()) {
        Emp e;
        e.id   = q.value(0).toInt();
        e.name = q.value(1).toString().trimmed()
                 + " " + q.value(2).toString().trimmed();
        m_emps << e;
    }

    m_enrollCombo->clear();
    for (const auto &e : m_emps)
        m_enrollCombo->addItem(e.name, e.id);
}

// ============================================================
//  TRAIN LBPH ON ALL STORED FACE SAMPLES
// ============================================================
void FaceLoginDialog::trainModel()
{
    auto &rec = *static_cast<cv::Ptr<cv::face::LBPHFaceRecognizer>*>(m_recognizer);

    std::vector<cv::Mat> faces;
    std::vector<int>     labels;

    for (const auto &e : m_emps) {
        QDir dir = faceDir(e.id);
        if (!dir.exists()) continue;

        const QStringList files = dir.entryList({"*.jpg"}, QDir::Files);
        for (const QString &fn : files) {
            cv::Mat img = cv::imread(dir.filePath(fn).toStdString(), cv::IMREAD_GRAYSCALE);
            if (img.empty()) continue;
            faces.push_back(normalizeFacePatch(img));
            labels.push_back(e.id);
        }
    }

    m_trained = false;
    if (faces.empty()) {
        m_status->setText(
            "Aucun visage enregistre.<br>"
            "<small>Selectionnez un employe et cliquez<br>"
            "<b>Enregistrer Visage</b> pour commencer.</small>");
        return;
    }

    try {
        rec->train(faces, labels);
        m_trained = true;
        m_status->setText(
            QString("<b style='color:#8e944e;'>Pret</b><br>"
                    "<small>%1 echantillon(s) — Placez votre visage<br>"
                    "devant la camera pour vous connecter.</small>")
                .arg(int(faces.size())));
    } catch (const cv::Exception &ex) {
        m_status->setText("Erreur entrainement: " + QString::fromStdString(ex.what()));
    }
}

// ============================================================
//  SAVE ONE FACE SAMPLE TO DISK
// ============================================================
void FaceLoginDialog::saveFaceSample(int empId, const void *matPtr)
{
    const cv::Mat *face = static_cast<const cv::Mat*>(matPtr);
    QDir dir = faceDir(empId);
    dir.mkpath(".");
    QString path = dir.filePath(QString("sample_%1.jpg").arg(m_enrollN, 3, 10, QChar('0')));
    cv::imwrite(path.toStdString(), *face);
}

QDir FaceLoginDialog::faceDir(int empId) const
{
    return QDir(QApplication::applicationDirPath()
                + "/face_data/" + QString::number(empId));
}

// ============================================================
//  ENROLL BUTTON
// ============================================================
void FaceLoginDialog::onEnrollClicked()
{
    if (m_enrollCombo->count() == 0) {
        QMessageBox::warning(this, "Erreur", "Aucun employe charge depuis la base.");
        return;
    }

    if (m_enrolling) {
        // Cancel in-progress enrollment
        m_enrolling = false;
        m_enrollN   = 0;
        m_progress->setVisible(false);
        m_enrollBtn->setText("Enregistrer Visage");
        m_status->setText("Enregistrement annule.");
        return;
    }

    if (!verifyAdminBeforeEnrollment()) {
        m_status->setText("Action reservee a un administrateur.");
        return;
    }

    m_enrollId  = m_enrollCombo->currentData().toInt();
    m_enrollN   = 0;
    m_enrolling = true;

    m_progress->setValue(0);
    m_progress->setVisible(true);
    m_enrollBtn->setText("Annuler l'enregistrement");

    // Clear old samples for this employee
    QDir dir = faceDir(m_enrollId);
    if (dir.exists()) {
        for (const QString &f : dir.entryList({"*.jpg"}, QDir::Files))
            dir.remove(f);
    }

    m_status->setText(
        QString("<b>Enregistrement de: %1</b><br>"
                "<small>Restez face a la camera, bougez legerement la tete.<br>"
                "Capture automatique en cours...</small>")
            .arg(m_enrollCombo->currentText()));
}

bool FaceLoginDialog::verifyAdminBeforeEnrollment()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Verification administrateur");
    dialog.setModal(true);
    dialog.setFixedSize(430, 260);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setSpacing(10);

    QLabel *title = new QLabel("Authentification admin requise avant l'enregistrement du visage.");
    title->setWordWrap(true);

    QLineEdit *emailEdit = new QLineEdit();
    emailEdit->setPlaceholderText("Email admin");

    QLineEdit *passwordEdit = new QLineEdit();
    passwordEdit->setPlaceholderText("Mot de passe admin");
    passwordEdit->setEchoMode(QLineEdit::Password);

    QLabel *iconLabel = new QLabel(" ");
    iconLabel->setAlignment(Qt::AlignCenter);
    iconLabel->setMinimumHeight(56);
    iconLabel->setStyleSheet("font-size:38px; font-weight:800;");

    QLabel *status = new QLabel();
    status->setAlignment(Qt::AlignCenter);
    status->setStyleSheet("color:#c0392b; font-size:10pt;");

    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Verifier");
    buttons->button(QDialogButtonBox::Cancel)->setText("Annuler");

    layout->addWidget(title);
    layout->addWidget(emailEdit);
    layout->addWidget(passwordEdit);
    layout->addWidget(iconLabel);
    layout->addWidget(status);
    layout->addWidget(buttons);

    bool authorized = false;

    connect(buttons->button(QDialogButtonBox::Cancel), &QPushButton::clicked,
            &dialog, &QDialog::reject);

    connect(buttons->button(QDialogButtonBox::Ok), &QPushButton::clicked, this, [&]() {
        const QString email = emailEdit->text().trimmed();
        const QString password = passwordEdit->text();

        if (email.isEmpty() || password.isEmpty()) {
            status->setText("Email et mot de passe admin obligatoires.");
            playVerificationAnimation(iconLabel, false);
            return;
        }

        const bool ok = validateAdminCredentials(email, password);
        playVerificationAnimation(iconLabel, ok);

        if (ok) {
            status->setStyleSheet("color:#27ae60; font-size:10pt; font-weight:600;");
            status->setText("Verification validee.");
            authorized = true;
            dialog.accept();
        } else {
            status->setStyleSheet("color:#c0392b; font-size:10pt; font-weight:600;");
            status->setText("Identifiants admin invalides.");
            authorized = false;
        }
    });

    return dialog.exec() == QDialog::Accepted && authorized;
}

bool FaceLoginDialog::validateAdminCredentials(const QString &email, const QString &password) const
{
    QSqlQuery q;
    q.prepare(
        "SELECT ROLE "
        "FROM EMPLOYE "
        "WHERE LOWER(EMAIL) = LOWER(:email) "
        "  AND MOT_DE_PASSE = :pwd");
    q.bindValue(":email", email);
    q.bindValue(":pwd", password);

    if (!q.exec() || !q.next()) {
        return false;
    }

    const QString role = q.value(0).toString().trimmed().toLower();
    return role == "admin" || role.contains("administrateur");
}

void FaceLoginDialog::playVerificationAnimation(QLabel *iconLabel, bool success) const
{
    if (!iconLabel) {
        return;
    }

    iconLabel->setText(success ? QStringLiteral("✓") : QStringLiteral("✕"));
    iconLabel->setStyleSheet(
        QString("font-size:38px; font-weight:800; color:%1;")
            .arg(success ? "#27ae60" : "#e74c3c"));

    auto *opacityEffect = qobject_cast<QGraphicsOpacityEffect*>(iconLabel->graphicsEffect());
    if (!opacityEffect) {
        opacityEffect = new QGraphicsOpacityEffect(iconLabel);
        iconLabel->setGraphicsEffect(opacityEffect);
    }

    const QRect endRect = iconLabel->geometry();
    const QRect startRect(endRect.center().x() - 8, endRect.center().y() - 8, 16, 16);

    iconLabel->setGeometry(startRect);
    opacityEffect->setOpacity(0.0);

    auto *geomAnim = new QPropertyAnimation(iconLabel, "geometry");
    geomAnim->setDuration(320);
    geomAnim->setStartValue(startRect);
    geomAnim->setEndValue(endRect);
    geomAnim->setEasingCurve(QEasingCurve::OutCubic);

    auto *opacityAnim = new QPropertyAnimation(opacityEffect, "opacity");
    opacityAnim->setDuration(260);
    opacityAnim->setStartValue(0.0);
    opacityAnim->setEndValue(1.0);
    opacityAnim->setEasingCurve(QEasingCurve::OutQuad);

    auto *group = new QParallelAnimationGroup;
    group->addAnimation(geomAnim);
    group->addAnimation(opacityAnim);

    QEventLoop loop;
    QObject::connect(group, &QParallelAnimationGroup::finished, &loop, &QEventLoop::quit);
    group->start(QAbstractAnimation::DeleteWhenStopped);
    loop.exec();
}

// ============================================================
//  MAIN FRAME PROCESSING (called every 50 ms)
// ============================================================
void FaceLoginDialog::processFrame()
{
    cv::VideoCapture      *cap     = static_cast<cv::VideoCapture*>(m_cap);
    cv::CascadeClassifier *cascade = static_cast<cv::CascadeClassifier*>(m_cascade);
    auto &rec = *static_cast<cv::Ptr<cv::face::LBPHFaceRecognizer>*>(m_recognizer);

    cv::Mat frame;
    *cap >> frame;
    if (frame.empty()) {
        // Count consecutive empty frames — after ~2s show a clear error
        if (++m_emptyFrameCount > 40) {
            m_timer->stop();
            m_status->setText(
                "<b style='color:#c0392b;'>Camera indisponible.<br>"
                "Verifiez qu'aucune autre application n'utilise la camera.</b>");
            m_feed->setText("Camera indisponible");
        }
        return;
    }
    m_emptyFrameCount = 0; // reset on successful frame

    // Mirror horizontally (more natural for webcam)
    cv::flip(frame, frame, 1);

    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    cv::equalizeHist(gray, gray);

    const bool cascadeReady = (cascade && !cascade->empty());
    if (!cascadeReady) {
        m_status->setText(
            "<b style='color:#c0392b;'>Detecteur de visage introuvable.<br>"
            "Copiez haarcascade_frontalface_default.xml dans le dossier de l'exe.</b>");
    }

    if (cascadeReady) {
        // ── Face detection ─────────────────────────────────────
        std::vector<cv::Rect> faces;
        cascade->detectMultiScale(gray, faces,
                                  1.1,         // scaleFactor
                                  7,           // minNeighbors (stricter, fewer false detections)
                                  0,           // flags
                                  cv::Size(96, 96));

        if (!faces.empty()) {
            // Use the largest detected face
            cv::Rect best = *std::max_element(faces.begin(), faces.end(),
                                              [](const cv::Rect &a, const cv::Rect &b){ return a.area() < b.area(); });

            // Extract and normalise face ROI
            cv::Mat faceROI = gray(best);
            cv::Mat faceResized = normalizeFacePatch(faceROI);
            const double sharpness = blurScoreVariance(faceResized);

            // ── ENROLLMENT MODE ─────────────────────────────────
            if (m_enrolling) {
                saveFaceSample(m_enrollId, &faceResized);
                m_enrollN++;
                m_progress->setValue(m_enrollN);

                // Green rectangle during enrollment
                cv::rectangle(frame, best, cv::Scalar(46, 204, 113), 3);
                cv::putText(frame,
                            cv::String("Capture " + std::to_string(m_enrollN) + "/" + std::to_string(ENROLL_SAMPLES)),
                            cv::Point(best.x, best.y - 10),
                            cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(46, 204, 113), 2);

                if (m_enrollN >= ENROLL_SAMPLES) {
                    m_enrolling = false;
                    m_progress->setVisible(false);
                    m_enrollBtn->setText("Enregistrer Visage");
                    trainModel();   // retrain with new samples
                }

                // ── RECOGNITION MODE ────────────────────────────────
            } else if (m_trained) {
                int    label      = -1;
                double confidence =  0.0;

                try {
                    rec->predict(faceResized, label, confidence);
                } catch (...) {
                    label = -1;
                }

                // LBPH: lower confidence = better match. We apply temporal smoothing
                // and a sharper threshold to improve reliability.
                QString nameText;
                if (label >= 0) {
                    if (label == m_lastPredictedId) {
                        m_stablePredFrames++;
                        m_confidenceEma = 0.72 * m_confidenceEma + 0.28 * confidence;
                    } else {
                        m_lastPredictedId = label;
                        m_stablePredFrames = 1;
                        m_confidenceEma = confidence;
                    }
                } else {
                    m_lastPredictedId = -1;
                    m_stablePredFrames = 0;
                    m_confidenceEma = 999.0;
                }

                const bool goodQuality = (sharpness >= 35.0);
                bool recognized = (
                    label >= 0
                    && goodQuality
                    && confidence < 72.0
                    && m_confidenceEma < 66.0
                    && m_stablePredFrames >= 4
                    );

                if (recognized) {
                    for (const auto &e : m_emps) {
                        if (e.id == label) { nameText = e.name; break; }
                    }
                }

                // ── Draw overlay ───────────────────────────────
                cv::Scalar rectColor  = recognized ? cv::Scalar(142, 148, 78)   // brand green
                                                  : cv::Scalar(200, 200, 200); // grey = unknown
                int thick = recognized ? 3 : 2;
                cv::rectangle(frame, best, rectColor, thick);

                std::string displayName = recognized
                                              ? nameText.toStdString()
                                              : "Inconnu";

                // Name above the box
                int baseLine = 0;
                cv::Size textSz = cv::getTextSize(displayName,
                                                  cv::FONT_HERSHEY_DUPLEX, 0.75, 2, &baseLine);
                int tx = best.x;
                int ty = std::max(best.y - 12, textSz.height + 4);

                // Background pill for name
                cv::rectangle(frame,
                              cv::Point(tx - 2, ty - textSz.height - 4),
                              cv::Point(tx + textSz.width + 4, ty + baseLine + 2),
                              recognized ? cv::Scalar(142, 148, 78) : cv::Scalar(80, 80, 80),
                              cv::FILLED);
                cv::putText(frame, displayName,
                            cv::Point(tx, ty),
                            cv::FONT_HERSHEY_DUPLEX, 0.75,
                            cv::Scalar(255, 255, 255), 2);

                // Confidence bar below face
                if (recognized) {
                    int barW = int(best.width * (1.0 - confidence / 85.0));
                    cv::rectangle(frame,
                                  cv::Point(best.x, best.y + best.height + 4),
                                  cv::Point(best.x + barW, best.y + best.height + 12),
                                  cv::Scalar(142, 148, 78), cv::FILLED);

                    // Update status
                    m_status->setText(nameText);
                } else {
                    if (!goodQuality) {
                        m_status->setText("Image floue. Restez immobile face a la camera.");
                    } else {
                        m_status->setText("Visage inconnu. Essayez de vous rapprocher de la camera.");
                    }
                }

                // ── Consecutive confirmation ───────────────────
                if (recognized) {
                    if (label == m_confirmId) {
                        m_confirmN++;
                    } else {
                        m_confirmId = label;
                        m_confirmN  = 1;
                    }

                    if (m_confirmN >= CONFIRM_FRAMES) {
                        // SUCCESS — stop timer and close
                        m_timer->stop();
                        m_loginId   = label;
                        m_loginName = nameText;
                        emit loginAccepted(m_loginId, m_loginName);
                        accept();
                        return;
                    }
                } else {
                    m_confirmId = -1;
                    m_confirmN  = 0;
                }

            } else {
                // Not trained yet — just show detection
                cv::rectangle(frame, best, cv::Scalar(200, 200, 200), 2);
                cv::putText(frame, "Visage inconnu",
                            cv::Point(best.x, best.y - 10),
                            cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(200, 200, 200), 2);
            }

        } else {
            // No face detected
            if (!m_enrolling && m_trained) {
                m_status->setText("Aucun visage detecte. Placez-vous face a la camera.");
            }
            m_confirmId = -1;
            m_confirmN  = 0;
        }
    }

    // ── Convert cv::Mat → QPixmap → QLabel ────────────────
    cv::Mat rgb;
    cv::cvtColor(frame, rgb, cv::COLOR_BGR2RGB);
    QImage qimg(rgb.data, rgb.cols, rgb.rows,
                static_cast<int>(rgb.step),
                QImage::Format_RGB888);
    m_feed->setPixmap(QPixmap::fromImage(qimg.copy()));
}
