#ifndef FACELOGINDIALOG_H
#define FACELOGINDIALOG_H
#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QTimer>
#include <QProgressBar>
#include <QDir>
// ============================================================
//  FaceLoginDialog
//  Face enrollment + recognition login dialog using OpenCV.
//
//  Requirements:
//    - OpenCV 4.x with opencv_contrib (face module)
//    - haarcascade_frontalface_default.xml in the app directory
//      (copy from: <opencv_install>/data/haarcascades/)
//
//  Face data is stored in:
//    {applicationDirPath()}/face_data/{id_employe}/sample_NNN.jpg
// ============================================================
class FaceLoginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit FaceLoginDialog(QWidget *parent = nullptr);
    ~FaceLoginDialog();
    int     loggedInId()   const { return m_loginId;   }
    QString loggedInName() const { return m_loginName; }
signals:
    void loginAccepted(int id, const QString &name);
private slots:
    void processFrame();
    void onEnrollClicked();
private:
    // ── UI setup ────────────────────────────────────────────
    void setupUI();
    void applyStyles();
    // ── Face data helpers ───────────────────────────────────
    void loadEmployees();
    void trainModel();
    void saveFaceSample(int empId, const void *grayFaceMatPtr);
    QDir faceDir(int empId) const;
    bool verifyAdminBeforeEnrollment();
    bool validateAdminCredentials(const QString &email, const QString &password) const;
    void playVerificationAnimation(QLabel *iconLabel, bool success) const;
    // ── UI widgets ──────────────────────────────────────────
    QLabel       *m_feed;          // live camera feed
    QLabel       *m_status;        // status / instruction text
    QLabel       *m_enrollTitle;
    QComboBox    *m_enrollCombo;   // employee selector
    QPushButton  *m_enrollBtn;
    QPushButton  *m_cancelBtn;
    QProgressBar *m_progress;      // enrollment progress
    QTimer       *m_timer;
    // ── Login state ─────────────────────────────────────────
    int     m_loginId   = -1;
    QString m_loginName;
    // consecutive frames recognising the same person
    int     m_confirmId = -1;
    int     m_confirmN  =  0;
    static constexpr int CONFIRM_FRAMES = 35; // ~1.75 s at 20 fps
    // ── Enrollment state ────────────────────────────────────
    bool    m_enrolling  = false;
    int     m_enrollId   = -1;
    int     m_enrollN    =  0;
    static constexpr int ENROLL_SAMPLES = 40;
    bool    m_trained    = false;
    int     m_emptyFrameCount = 0;   // counts consecutive empty frames from camera
    // Recognition stabilisation to reduce false positives.
    int     m_lastPredictedId = -1;
    int     m_stablePredFrames = 0;
    double  m_confidenceEma = 999.0;
    // ── Employee list (loaded from DB) ──────────────────────
    struct Emp { int id; QString name; };
    QList<Emp> m_emps;
    // ── OpenCV objects (void* keeps <opencv2/...> out of .h) ─
    void *m_cap        = nullptr;  // cv::VideoCapture*
    void *m_cascade    = nullptr;  // cv::CascadeClassifier*
    void *m_recognizer = nullptr;  // cv::Ptr<cv::face::LBPHFaceRecognizer>*
};
#endif // FACELOGINDIALOG_H
