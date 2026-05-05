#include "zonepages.h"

#include <QHeaderView>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QFileDialog>
#include <QTextStream>
#include <QPrinter>
#include <QPainter>
#include <QPageLayout>
#include <QPageSize>
#include <QPen>
#include <QBrush>
#include <QFont>
#include <QDateTime>
#include <QDebug>
#include <QRegularExpression>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QDesktopServices>
#include <QUrl>
#include <QtMath>
#include <QLineF>
#include <QDialog>
#include <QDialogButtonBox>
#include <QPropertyAnimation>
#include <QPainterPath>
#include <QLinearGradient>
#include <QRadialGradient>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrlQuery>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QTimer>

#include <QChartView>
#include <QPieSeries>
#include <QPieSlice>
#include <QBarSeries>
#include <QBarSet>
#include <QBarCategoryAxis>
#include <QValueAxis>

using namespace Qt::StringLiterals;

// =============================================================================
// FORWARD DECLARATION
// =============================================================================
static QList<Zone> runQuery(const QString &sql,
                            const QMap<QString,QVariant> &params = {});

// =============================================================================
// STYLES
// =============================================================================
static const QString NAV_ACTIVE =
    "QPushButton {"
    "  background-color: #8e944e; color: white; border: none;"
    "  border-radius: 8px; padding: 12px 20px; font-size: 11pt; font-weight: bold; }"
    "QPushButton:hover { background-color: #6d7339; }";

static const QString NAV_INACTIVE =
    "QPushButton {"
    "  background-color: white; color: #8e944e; border: 2px solid #E0E0E0;"
    "  border-radius: 8px; padding: 12px 20px; font-size: 11pt; font-weight: bold; }"
    "QPushButton:hover { background-color: #F5F5F5; border-color: #8e944e; }";

static void setAllNav(QPushButton *a,QPushButton *b,QPushButton *c,
                      QPushButton *d,QPushButton *e, QPushButton *active)
{
    for (QPushButton *btn : {a,b,c,d,e})
        btn->setStyleSheet(btn==active ? NAV_ACTIVE : NAV_INACTIVE);
}

// =============================================================================
// GÉOCODEUR NOMINATIM
// =============================================================================
GeocoderNominatim::GeocoderNominatim(QObject *parent)
    : QObject(parent)
{
    m_nam = new QNetworkAccessManager(this);
    connect(m_nam, &QNetworkAccessManager::finished,
            this,  &GeocoderNominatim::onReplyFinished);
}

bool GeocoderNominatim::hasResult(int zoneId) const
{
    return m_cache.contains(zoneId);
}

QPointF GeocoderNominatim::getResult(int zoneId) const
{
    return m_cache.value(zoneId, QPointF(0, 0));
}

void GeocoderNominatim::geocode(int zoneId, const QString &adresse, const QString &nom)
{
    // Déjà en cache → émettre immédiatement
    if (m_cache.contains(zoneId)) {
        QPointF pt = m_cache[zoneId];
        QTimer::singleShot(0, this, [this, zoneId, pt](){
            emit resultReady(zoneId, pt.x(), pt.y());
            m_done++;
            if (m_done >= m_total) emit allDone();
        });
        return;
    }

    m_total++;

    // Construire la requête Nominatim
    // On essaie d'abord l'adresse complète + Tunisie, puis le nom + Tunis
    QString query = adresse + ", Tunisie";

    QUrl url("https://nominatim.openstreetmap.org/search");
    QUrlQuery params;
    params.addQueryItem("q",       query);
    params.addQueryItem("format",  "json");
    params.addQueryItem("limit",   "1");
    params.addQueryItem("countrycodes", "tn");
    url.setQuery(params);

    QNetworkRequest req(url);
    // Nominatim exige un User-Agent identifiable
    req.setRawHeader("User-Agent", "EYA-ZoneApp/1.0 (contact@eya.tn)");
    req.setRawHeader("Accept-Language", "fr");

    QNetworkReply *reply = m_nam->get(req);
    // Stocker le contexte : zoneId + adresse fallback (nom)
    reply->setProperty("zoneId",  zoneId);
    reply->setProperty("nom",     nom);
    reply->setProperty("adresse", adresse);
    m_pending[reply] = zoneId;
}

void GeocoderNominatim::onReplyFinished(QNetworkReply *reply)
{
    reply->deleteLater();
    int zoneId = reply->property("zoneId").toInt();
    m_pending.remove(reply);
    m_done++;

    bool found = false;
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        QJsonArray arr = doc.array();
        if (!arr.isEmpty()) {
            QJsonObject obj = arr[0].toObject();
            double lat = obj["lat"].toString().toDouble();
            double lng = obj["lon"].toString().toDouble();
            if (lat != 0.0 || lng != 0.0) {
                m_cache[zoneId] = QPointF(lat, lng);
                emit resultReady(zoneId, lat, lng);
                found = true;
            }
        }
    }

    if (!found) {
        // Pas trouvé → essai avec juste le nom + "Tunis"
        QString nom     = reply->property("nom").toString();
        QString adresse = reply->property("adresse").toString();

        // Si on n'a pas encore essayé avec le nom seul
        QString fallbackQ = nom + ", Tunis, Tunisie";
        if (!adresse.contains("Tunis", Qt::CaseInsensitive)) {
            QUrl url2("https://nominatim.openstreetmap.org/search");
            QUrlQuery p2;
            p2.addQueryItem("q",            fallbackQ);
            p2.addQueryItem("format",       "json");
            p2.addQueryItem("limit",        "1");
            p2.addQueryItem("countrycodes", "tn");
            url2.setQuery(p2);
            QNetworkRequest req2(url2);
            req2.setRawHeader("User-Agent", "EYA-ZoneApp/1.0 (contact@eya.tn)");
            req2.setRawHeader("Accept-Language", "fr");
            QNetworkReply *r2 = m_nam->get(req2);
            r2->setProperty("zoneId",      zoneId);
            r2->setProperty("nom",         nom);
            r2->setProperty("adresse",     adresse + "_retry"); // marquer pour éviter boucle
            m_pending[r2] = zoneId;
            m_total++;   // on attend une réponse de plus
            // ne pas décrémenter m_done — on laisse la prochaine réponse finir
            return;
        }

        // Échec définitif → mettre (0,0) pour utiliser le fallback interne
        m_cache[zoneId] = QPointF(0, 0);
        emit resultReady(zoneId, 0, 0);
    }

    if (m_done >= m_total) emit allDone();
}

// =============================================================================
// PROJECTION MERCATOR WEB (identique OpenStreetMap / Google Maps)
// =============================================================================
static double mercatorX(double lng, double zoom)
{
    return (lng + 180.0) / 360.0 * qPow(2.0, zoom) * 256.0;
}
static double mercatorY(double lat, double zoom)
{
    double r = qDegreesToRadians(lat);
    return (1.0 - qLn(qTan(r) + 1.0 / qCos(r)) / M_PI) / 2.0 * qPow(2.0, zoom) * 256.0;
}

QPointF ZoneMapWidget::gpsToScreen(double lat, double lng) const
{
    double cx = mercatorX(m_center.y(), m_zoom);
    double cy = mercatorY(m_center.x(), m_zoom);
    return QPointF(mercatorX(lng, m_zoom) - cx + width()  / 2.0,
                   mercatorY(lat, m_zoom) - cy + height() / 2.0);
}

// =============================================================================
// FALLBACK GPS (si Nominatim ne trouve rien)
// =============================================================================
QPointF ZoneMapWidget::fallbackGps(const Zone &z) const
{
    struct KP { const char *mot; double lat; double lng; };
    static const KP known[] = {
        {"ariana",         36.8625,10.1956},{"manouba",     36.8080,10.0978},
        {"ben arous",      36.7531,10.2282},{"la marsa",    36.8778,10.3247},
        {"carthage",       36.8525,10.3236},{"sidi bou",    36.8720,10.3473},
        {"tunis centre",   36.8190,10.1658},{"bardo",       36.8094,10.1344},
        {"ennasr",         36.8467,10.1747},{"menzah",      36.8519,10.1903},
        {"cite el khadra", 36.8244,10.1489},{"hammam lif",  36.7264,10.3367},
        {"ezzahra",        36.7381,10.2847},{"mourouj",     36.7603,10.1978},
        {"soukra",         36.8797,10.2125},{"raoued",      36.8994,10.2233},
        {"el aouina",      36.8408,10.2272},{"charguia",    36.8556,10.2061},
        {"omrane",         36.8208,10.1369},{"lac",         36.8358,10.2333},
        {"el manar",       36.8444,10.1833},{"el kram",     36.8444,10.2942},
        {"megrine",        36.7692,10.2253},{"rades",       36.7717,10.2886},
        {"ezzouhour",      36.8150,10.1183},{"fouchana",    36.7350,10.1619},
        {"medina",         36.8128,10.1686},{"montplaisir", 36.8222,10.1797},
        {"bab",            36.8189,10.1753},{"kabaria",     36.7967,10.1556},
        {"sijoumi",        36.8031,10.1219},{"kheireddine", 36.8378,10.2328},
        {"el ghazela",     36.8728,10.1892},{"chotrana",    36.8956,10.2011},
        {"mornag",         36.6731,10.2019},{"hammam chatt",36.7111,10.3072},
        {nullptr,0,0}
    };
    QString key = (z.nom + " " + z.adresse).toLower();
    for (int i = 0; known[i].mot; i++) {
        if (key.contains(known[i].mot)) {
            double dlat = ((z.id_zone * 37 + 11) % 21 - 10) * 0.0005;
            double dlng = ((z.id_zone * 53 +  7) % 21 - 10) * 0.0005;
            return QPointF(known[i].lat + dlat, known[i].lng + dlng);
        }
    }
    double dlat = ((z.id_zone * 73856093LL) & 0xFFFF) / 65535.0 * 0.12 - 0.06;
    double dlng = ((z.id_zone * 19349663LL) & 0xFFFF) / 65535.0 * 0.18 - 0.09;
    return QPointF(36.8190 + dlat, 10.1658 + dlng);
}

// =============================================================================
// COULEURS
// =============================================================================
QColor ZoneMapWidget::colorForType(const QString &type) const
{
    if (type == "Résidentielle")  return QColor("#8e944e");
    if (type == "Commerciale")    return QColor("#F77F00");
    if (type == "Industrielle")   return QColor("#C0392B");
    if (type == "Mixte")          return QColor("#05668D");
    if (type == "Zone Verte")     return QColor("#02C39A");
    if (type == "Administrative") return QColor("#8E44AD");
    return QColor("#95A5A6");
}

// =============================================================================
// HIT TEST
// =============================================================================
int ZoneMapWidget::hitTest(QPointF mouse) const
{
    for (int i = m_points.size() - 1; i >= 0; i--) {
        if (!m_points[i].geocoded) continue;
        QPointF c = gpsToScreen(m_points[i].gps.x(), m_points[i].gps.y());
        // zone cliquable = cercle du pin (au-dessus du point)
        double r = 14.0;
        QPointF pinHead(c.x(), c.y() - r * 1.4);
        if (QLineF(mouse, pinHead).length() <= r + 4) return i;
        if (QLineF(mouse, c).length() <= 10) return i;
    }
    return -1;
}

// =============================================================================
// RECALC CENTER
// =============================================================================
void ZoneMapWidget::recalcCenter()
{
    QList<QPointF> pts;
    for (auto &zp : m_points)
        if (zp.geocoded && (zp.gps.x() != 0.0 || zp.gps.y() != 0.0))
            pts << zp.gps;
    if (pts.isEmpty()) return;

    double latMin=90,latMax=-90,lngMin=180,lngMax=-180;
    for (auto &pt : pts) {
        latMin=qMin(latMin,pt.x()); latMax=qMax(latMax,pt.x());
        lngMin=qMin(lngMin,pt.y()); lngMax=qMax(lngMax,pt.y());
    }
    m_center = QPointF((latMin+latMax)/2.0, (lngMin+lngMax)/2.0);
    double span = qMax(latMax-latMin, (lngMax-lngMin)*0.7);
    if      (span < 0.005) m_zoom = 15.5;
    else if (span < 0.02)  m_zoom = 14.0;
    else if (span < 0.06)  m_zoom = 13.0;
    else if (span < 0.15)  m_zoom = 12.0;
    else if (span < 0.35)  m_zoom = 11.0;
    else                   m_zoom = 10.0;
}

// =============================================================================
// CONSTRUCTEUR
// =============================================================================
ZoneMapWidget::ZoneMapWidget(QWidget *parent) : QWidget(parent)
{
    setMouseTracking(true);
    setMinimumHeight(480);
    setCursor(Qt::ArrowCursor);
    setStyleSheet("background-color:#F2EFE9; border-radius:12px;");

    m_geocoder = new GeocoderNominatim(this);
    connect(m_geocoder, &GeocoderNominatim::resultReady,
            this,       &ZoneMapWidget::onGeoResult);
    connect(m_geocoder, &GeocoderNominatim::allDone,
            this,       &ZoneMapWidget::onGeoAllDone);
}

// =============================================================================
// SET ZONES — lance le géocodage asynchrone
// =============================================================================
void ZoneMapWidget::setZones(const QList<Zone> &zones, const QString &typeFiltre)
{
    m_points.clear();
    m_hovered  = -1;
    m_selected = -1;
    m_animPop  = 1.0;

    QList<Zone> toGeocode;
    for (const Zone &z : zones) {
        if (!typeFiltre.isEmpty() && z.typeZone != typeFiltre) continue;
        toGeocode << z;
    }

    m_loadTotal    = toGeocode.size();
    m_loadProgress = 0;
    m_loading      = (m_loadTotal > 0);

    // Créer les points (sans coordonnées encore)
    for (const Zone &z : toGeocode) {
        ZonePoint zp;
        zp.zone     = z;
        zp.gps      = QPointF(0, 0);
        zp.geocoded = false;

        // Si déjà en cache, remplir directement
        if (m_geocoder->hasResult(z.id_zone)) {
            QPointF cached = m_geocoder->getResult(z.id_zone);
            if (cached.x() != 0.0 || cached.y() != 0.0) {
                zp.gps      = cached;
                zp.geocoded = true;
            } else {
                zp.gps      = fallbackGps(z);
                zp.geocoded = true;
            }
            m_loadProgress++;
        }
        m_points << zp;
    }

    if (m_loadProgress >= m_loadTotal && m_loadTotal > 0) {
        m_loading = false;
        recalcCenter();
        update();
        return;
    }

    update(); // Afficher l'overlay de chargement

    // Lancer le géocodage avec délai entre les requêtes (Nominatim : max 1 req/s)
    int delay = 0;
    for (const Zone &z : toGeocode) {
        if (!m_geocoder->hasResult(z.id_zone)) {
            QTimer::singleShot(delay, this, [this, z](){
                m_geocoder->geocode(z.id_zone,
                                    z.adresse + ", Tunis, Tunisie",
                                    z.nom);
            });
            delay += 1100; // 1.1 secondes entre chaque requête (respecter Nominatim)
        }
    }
}

// =============================================================================
// SLOT — résultat géocodage
// =============================================================================
void ZoneMapWidget::onGeoResult(int zoneId, double lat, double lng)
{
    m_loadProgress++;
    for (auto &zp : m_points) {
        if (zp.zone.id_zone == zoneId) {
            if (lat != 0.0 || lng != 0.0) {
                zp.gps = QPointF(lat, lng);
            } else {
                zp.gps = fallbackGps(zp.zone);
            }
            zp.geocoded = true;
            break;
        }
    }
    recalcCenter();
    update();
}

void ZoneMapWidget::onGeoAllDone()
{
    m_loading = false;
    // Appliquer fallback aux zones toujours non géocodées
    for (auto &zp : m_points) {
        if (!zp.geocoded) {
            zp.gps      = fallbackGps(zp.zone);
            zp.geocoded = true;
        }
    }
    recalcCenter();
    update();
}

// =============================================================================
// DESSIN FOND CARTE
// =============================================================================
void ZoneMapWidget::drawMapBackground(QPainter &p) const
{
    p.fillRect(rect(), QColor("#F2EFE9"));
    p.setPen(QPen(QColor("#E8E4DC"), 1));
    for (int i = 1; i < 20; i++) {
        p.drawLine(i*width()/20, 0, i*width()/20, height());
        p.drawLine(0, i*height()/20, width(), i*height()/20);
    }
}

// =============================================================================
// DESSIN EAU
// =============================================================================
void ZoneMapWidget::drawWater(QPainter &p) const
{
    p.setRenderHint(QPainter::Antialiasing);

    QLinearGradient wg(0,0,0,height());
    wg.setColorAt(0.0, QColor("#AAD3DF"));
    wg.setColorAt(1.0, QColor("#88C0D0"));

    // Lac Nord
    QPointF lnc = gpsToScreen(36.855, 10.255);
    double lnW = gpsToScreen(36.855,10.300).x()-gpsToScreen(36.855,10.210).x();
    double lnH = gpsToScreen(36.820,10.255).y()-gpsToScreen(36.880,10.255).y();
    if (lnW > 0 && lnH > 0) {
        QRectF lacN(lnc.x()-lnW/2, lnc.y()-lnH/2, lnW, lnH);
        p.setBrush(wg); p.setPen(QPen(QColor("#7AB8C8"),1.5));
        p.drawEllipse(lacN);
        p.setPen(QColor("#4A90B8"));
        QFont f("Arial",7,QFont::Bold); f.setItalic(true); p.setFont(f);
        p.drawText(lacN, Qt::AlignCenter, "Lac de Tunis");
    }

    // Lac Sud
    QPointF lsc = gpsToScreen(36.790, 10.245);
    double lsW = lnW * 0.55, lsH = lnH * 0.45;
    if (lsW > 0 && lsH > 0) {
        QRectF lacS(lsc.x()-lsW/2, lsc.y()-lsH/2, lsW, lsH);
        p.setBrush(wg); p.setPen(QPen(QColor("#7AB8C8"),1.0));
        p.drawEllipse(lacS);
    }

    // Golfe de Tunis
    QPainterPath golfe;
    golfe.moveTo(gpsToScreen(36.82,10.38));
    golfe.lineTo(gpsToScreen(36.90,10.42));
    golfe.lineTo(gpsToScreen(36.97,10.50));
    golfe.lineTo(gpsToScreen(36.60,10.50));
    golfe.lineTo(gpsToScreen(36.60,10.38));
    golfe.lineTo(gpsToScreen(36.72,10.36));
    golfe.closeSubpath();
    QLinearGradient gGrad(gpsToScreen(36.80,10.36),gpsToScreen(36.80,10.50));
    gGrad.setColorAt(0,QColor("#B8D8E8")); gGrad.setColorAt(1,QColor("#7AAFC0"));
    p.setBrush(gGrad); p.setPen(QPen(QColor("#7AB8C8"),1.5));
    p.drawPath(golfe);
    QPointF gtp = gpsToScreen(36.76,10.44);
    QFont fi("Arial",8,QFont::Bold); fi.setItalic(true); p.setFont(fi);
    p.setPen(QColor("#4A90B8"));
    p.drawText(QRectF(gtp.x()-55,gtp.y()-10,110,20),Qt::AlignCenter,"Golfe de Tunis");
}

// =============================================================================
// DESSIN ROUTES
// =============================================================================
void ZoneMapWidget::drawRoads(QPainter &p) const
{
    p.setRenderHint(QPainter::Antialiasing);

    // Autoroute A1
    {
        QPainterPath r1;
        r1.moveTo(gpsToScreen(36.88,10.17)); r1.lineTo(gpsToScreen(36.82,10.17));
        r1.lineTo(gpsToScreen(36.75,10.15)); r1.lineTo(gpsToScreen(36.68,10.13));
        p.setPen(QPen(QColor("#C8A000"),5,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin)); p.drawPath(r1);
        p.setPen(QPen(QColor("#FFC107"),3,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin)); p.drawPath(r1);
    }
    // Autoroute A3
    {
        QPainterPath r3;
        r3.moveTo(gpsToScreen(36.82,10.17)); r3.lineTo(gpsToScreen(36.88,10.15));
        r3.lineTo(gpsToScreen(36.94,10.12));
        p.setPen(QPen(QColor("#C8A000"),5,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin)); p.drawPath(r3);
        p.setPen(QPen(QColor("#FFC107"),3,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin)); p.drawPath(r3);
    }
    // GP1 Est-Ouest
    {
        QPainterPath gp1;
        gp1.moveTo(gpsToScreen(36.82,10.04)); gp1.lineTo(gpsToScreen(36.82,10.17));
        gp1.lineTo(gpsToScreen(36.82,10.34));
        p.setPen(QPen(QColor("#E0C060"),3,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin)); p.drawPath(gp1);
    }
    // Routes secondaires
    struct Rd { double la1,lo1,la2,lo2; };
    static const Rd rds[]={
        {36.86,10.19,36.84,10.22},{36.84,10.15,36.83,10.09},{36.81,10.16,36.81,10.24},
        {36.79,10.18,36.75,10.21},{36.77,10.29,36.73,10.30},{36.85,10.24,36.87,10.33},
        {36.81,10.13,36.81,10.08},{36.81,10.17,36.86,10.20},{36.75,10.22,36.76,10.29},
        {0,0,0,0}
    };
    p.setPen(QPen(QColor("#FFFFFF"),2,Qt::SolidLine,Qt::RoundCap));
    for(int i=0;rds[i].la1!=0;i++)
        p.drawLine(gpsToScreen(rds[i].la1,rds[i].lo1),gpsToScreen(rds[i].la2,rds[i].lo2));

    // Parcs
    p.setBrush(QColor("#C8E6C9")); p.setPen(QPen(QColor("#A5D6A7"),1));
    struct Pk { double lat,lng,r; };
    static const Pk pks[]={{36.830,10.163,0.004},{36.852,10.205,0.003},{0,0,0}};
    for(int i=0;pks[i].lat!=0;i++){
        QPointF c=gpsToScreen(pks[i].lat,pks[i].lng);
        double rx=qAbs(gpsToScreen(pks[i].lat,pks[i].lng+pks[i].r).x()-c.x());
        double ry=qAbs(gpsToScreen(pks[i].lat+pks[i].r,pks[i].lng).y()-c.y());
        p.drawEllipse(c,rx,ry);
    }

    // Labels quartiers
    struct Dist { double lat,lng; const char *name; };
    static const Dist dists[]={
        {36.809,10.134,"Bardo"},{36.808,10.098,"Manouba"},
        {36.863,10.196,"Ariana"},{36.753,10.228,"Ben Arous"},
        {36.812,10.168,"Tunis"},{0,0,nullptr}
    };
    QFont fd("Arial",7,QFont::Bold); p.setFont(fd); p.setPen(QColor("#9E9589"));
    for(int i=0;dists[i].name;i++){
        QPointF c=gpsToScreen(dists[i].lat,dists[i].lng);
        p.drawText(QRectF(c.x()-30,c.y()-7,60,14),Qt::AlignCenter,dists[i].name);
    }
}

// =============================================================================
// PIN STYLE GOOGLE MAPS
// =============================================================================
void ZoneMapWidget::drawPin(QPainter &p, QPointF center, QColor col,
                            const QString &letter, bool hovered, bool selected,
                            double scale) const
{
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    double r = (selected?18.0:(hovered?15.0:12.0)) * scale;
    QPointF head(center.x(), center.y()-r*1.4);

    // Ombre
    QRadialGradient sh(center+QPointF(2,3), r*1.3);
    sh.setColorAt(0,QColor(0,0,0,70)); sh.setColorAt(1,QColor(0,0,0,0));
    p.setPen(Qt::NoPen); p.setBrush(sh);
    p.drawEllipse(center+QPointF(2,4), r*0.8, r*0.4);

    // Queue
    QPainterPath q;
    double qw=r*0.55;
    q.moveTo(head.x()-qw, head.y()+r*0.6);
    q.lineTo(center); q.lineTo(head.x()+qw, head.y()+r*0.6);
    q.closeSubpath();
    QLinearGradient qg(head+QPointF(-r,0),head+QPointF(r,0));
    qg.setColorAt(0,col.darker(140)); qg.setColorAt(0.5,col); qg.setColorAt(1,col.darker(140));
    p.setBrush(qg); p.setPen(Qt::NoPen); p.drawPath(q);

    // Cercle principal
    QRadialGradient cg(head+QPointF(-r*0.3,-r*0.3),r*1.2);
    cg.setColorAt(0,col.lighter(140)); cg.setColorAt(0.6,col); cg.setColorAt(1,col.darker(140));
    p.setBrush(cg); p.setPen(QPen(Qt::white,selected?2.5:1.5));
    p.drawEllipse(head,r,r);

    // Reflet
    QRadialGradient shine(head+QPointF(-r*0.25,-r*0.3),r*0.55);
    shine.setColorAt(0,QColor(255,255,255,140)); shine.setColorAt(1,QColor(255,255,255,0));
    p.setBrush(shine); p.setPen(Qt::NoPen); p.drawEllipse(head,r,r);

    // Lettre
    p.setPen(Qt::white);
    QFont f("Arial",qMax(7,int(r*0.75)),QFont::Bold); p.setFont(f);
    p.drawText(QRectF(head.x()-r,head.y()-r,2*r,2*r),Qt::AlignCenter,letter);

    // Anneau sélectionné
    if (selected) {
        p.setPen(QPen(col,3)); p.setBrush(Qt::NoBrush);
        p.drawEllipse(head,r+5,r+5);
    }
    p.restore();
}

// =============================================================================
// POPUP INFO
// =============================================================================
void ZoneMapWidget::drawPopup(QPainter &p, int idx) const
{
    if (idx<0||idx>=m_points.size()) return;
    const ZonePoint &zp = m_points[idx];
    const Zone &z = zp.zone;
    QColor col = colorForType(z.typeZone);
    p.save(); p.setRenderHint(QPainter::Antialiasing);

    double r=14.0;
    QPointF pinHead = gpsToScreen(zp.gps.x(),zp.gps.y())+QPointF(0,-r*1.4);
    int pW=250,pH=120;
    int tx=qBound(4,int(pinHead.x())-pW/2,width()-pW-4);
    int ty=qBound(4,int(pinHead.y())-pH-14,height()-pH-4);

    // Ombre
    p.setPen(Qt::NoPen); p.setBrush(QColor(0,0,0,55));
    p.drawRoundedRect(QRectF(tx+4,ty+6,pW,pH),10,10);
    // Fond
    p.setBrush(Qt::white); p.setPen(QPen(QColor("#E0E0E0"),1));
    p.drawRoundedRect(QRectF(tx,ty,pW,pH),10,10);
    // Header
    QPainterPath hdr;
    hdr.addRoundedRect(QRectF(tx,ty,pW,36),10,10);
    hdr.addRect(tx,ty+20,pW,16);
    p.setBrush(col); p.setPen(Qt::NoPen); p.drawPath(hdr.simplified());
    // Nom
    p.setPen(Qt::white); QFont ft("Arial",9,QFont::Bold); p.setFont(ft);
    p.drawText(QRectF(tx+10,ty+8,pW-20,22),Qt::AlignVCenter,z.nom.left(30));

    QFont fb("Arial",8); p.setFont(fb);
    int iy=ty+45, lh=19;

    // Badge type
    p.setBrush(col); p.setPen(Qt::NoPen);
    p.drawRoundedRect(QRectF(tx+10,iy-2,95,15),7,7);
    p.setPen(Qt::white);
    p.drawText(QRectF(tx+10,iy-2,95,15),Qt::AlignCenter,z.typeZone.left(15));

    iy+=lh;
    p.setPen(QColor("#555"));
    p.drawText(QRectF(tx+10,iy,pW-20,lh-2),Qt::AlignVCenter,
               QString("📍 %1").arg(z.adresse.left(34)));
    iy+=lh;
    p.drawText(QRectF(tx+10,iy,pW-20,lh-2),Qt::AlignVCenter,
               QString("📐 %1 m²  |  ID: %2").arg(z.superficie,0,'f',0).arg(z.id_zone));
    iy+=lh;

    // Bouton Google Maps
    QRectF btn(tx+10,iy-1,pW-20,18);
    p.setBrush(QColor("#4285F4")); p.setPen(Qt::NoPen);
    p.drawRoundedRect(btn,5,5);
    p.setPen(Qt::white); QFont fm("Arial",7,QFont::Bold); p.setFont(fm);
    p.drawText(btn,Qt::AlignCenter,"🗺  Ouvrir dans Google Maps");

    // Flèche
    QPainterPath arr;
    double ax=pinHead.x(), ay=qMin(double(ty+pH),pinHead.y());
    arr.moveTo(ax-8,ay); arr.lineTo(ax,ay+10); arr.lineTo(ax+8,ay);
    p.setBrush(Qt::white); p.setPen(QPen(QColor("#E0E0E0"),1));
    p.drawPath(arr);
    p.restore();
}

// =============================================================================
// LÉGENDE
// =============================================================================
void ZoneMapWidget::drawLegend(QPainter &p) const
{
    p.save(); p.setRenderHint(QPainter::Antialiasing);
    QList<QPair<QString,QColor>> types={
        {"Résidentielle",QColor("#8e944e")},{"Commerciale",QColor("#F77F00")},
        {"Industrielle",QColor("#C0392B")}, {"Mixte",QColor("#05668D")},
        {"Zone Verte",QColor("#02C39A")},   {"Administrative",QColor("#8E44AD")}
    };
    int lW=174,lH=int(types.size())*22+14;
    int lx=10,ly=height()-lH-10;
    p.setBrush(QColor(255,255,255,225)); p.setPen(QPen(QColor("#C0C0C0"),1));
    p.drawRoundedRect(lx,ly,lW,lH,8,8);
    int iy=ly+8;
    for (auto &[lbl,col]:types){
        p.setBrush(col); p.setPen(Qt::NoPen);
        QPainterPath mp;
        mp.addEllipse(QPointF(lx+12,iy+5),5,5);
        mp.moveTo(lx+9,iy+8); mp.lineTo(lx+12,iy+13); mp.lineTo(lx+15,iy+8);
        p.drawPath(mp);
        p.setPen(QColor("#333")); QFont f("Arial",8); p.setFont(f);
        p.drawText(lx+24,iy+11,lbl);
        iy+=22;
    }
    p.restore();
}

// =============================================================================
// BOUSSOLE
// =============================================================================
void ZoneMapWidget::drawCompass(QPainter &p) const
{
    p.save(); p.setRenderHint(QPainter::Antialiasing);
    int cx=width()-38,cy=38,r=24;
    QRadialGradient bg(cx,cy,r);
    bg.setColorAt(0,Qt::white); bg.setColorAt(1,QColor("#F0EDE8"));
    p.setBrush(bg); p.setPen(QPen(QColor("#BBBBBB"),1));
    p.drawEllipse(cx-r,cy-r,2*r,2*r);
    QPainterPath N; N.moveTo(cx,cy-r+4); N.lineTo(cx-6,cy+2); N.lineTo(cx+6,cy+2);
    p.setBrush(QColor("#D32F2F")); p.setPen(Qt::NoPen); p.drawPath(N);
    QPainterPath S; S.moveTo(cx,cy+r-4); S.lineTo(cx-6,cy-2); S.lineTo(cx+6,cy-2);
    p.setBrush(QColor("#BBBBBB")); p.drawPath(S);
    p.setPen(QColor("#D32F2F")); QFont fn("Arial",7,QFont::Bold); p.setFont(fn);
    p.drawText(cx-4,cy-r+3,"N");
    p.restore();
}

// =============================================================================
// ÉCHELLE
// =============================================================================
void ZoneMapWidget::drawScale(QPainter &p) const
{
    p.save();
    double lngPerKm = 1.0/(111.32*qCos(qDegreesToRadians(m_center.x())));
    double km_px = qAbs(mercatorX(10.17+lngPerKm,m_zoom)-mercatorX(10.17,m_zoom));
    int scW=int(km_px*2);
    if (scW<=0||scW>300) { p.restore(); return; }
    int sx=width()-scW-50, sy=height()-22;
    p.setPen(Qt::NoPen); p.setBrush(QColor(255,255,255,200));
    p.drawRoundedRect(sx-6,sy-6,scW+12,20,4,4);
    p.setPen(QPen(QColor("#555"),2));
    p.drawLine(sx,sy+6,sx+scW,sy+6);
    p.drawLine(sx,sy+2,sx,sy+10);
    p.drawLine(sx+scW,sy+2,sx+scW,sy+10);
    p.drawLine(sx+scW/2,sy+4,sx+scW/2,sy+8);
    QFont fs("Arial",7); p.setFont(fs); p.setPen(QColor("#333"));
    p.drawText(sx-4,sy+18,"0");
    p.drawText(sx+scW/2-6,sy+18,"1km");
    p.drawText(sx+scW-6,sy+18,"2km");
    p.restore();
}

// =============================================================================
// OVERLAY DE CHARGEMENT
// =============================================================================
void ZoneMapWidget::drawLoadingOverlay(QPainter &p) const
{
    p.save();
    p.setBrush(QColor(242,239,233,200));
    p.setPen(Qt::NoPen);
    p.drawRect(rect());

    // Barre de progression
    int bW=280,bH=14,bx=(width()-bW)/2,by=height()/2-8;
    p.setBrush(QColor("#E0DACE")); p.setPen(Qt::NoPen);
    p.drawRoundedRect(bx,by,bW,bH,7,7);
    int fill = (m_loadTotal>0) ? int(bW*m_loadProgress/m_loadTotal) : 0;
    if (fill>0) {
        p.setBrush(QColor("#8e944e"));
        p.drawRoundedRect(bx,by,fill,bH,7,7);
    }

    p.setPen(QColor("#555"));
    QFont f("Arial",10,QFont::Bold); p.setFont(f);
    p.drawText(QRectF(0,by-28,width(),22),Qt::AlignCenter,
               QString("Géocodage des adresses... %1/%2").arg(m_loadProgress).arg(m_loadTotal));
    p.drawText(QRectF(0,by+bH+6,width(),18),Qt::AlignCenter,
               "Localisation précise via OpenStreetMap");
    p.restore();
}

// =============================================================================
// PAINT EVENT
// =============================================================================
void ZoneMapWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::TextAntialiasing);

    drawMapBackground(p);
    drawWater(p);
    drawRoads(p);

    // Pins (sauf sélectionné)
    for (int i=0;i<m_points.size();i++) {
        if (!m_points[i].geocoded) continue;
        if (i==m_selected) continue;
        QPointF sc=gpsToScreen(m_points[i].gps.x(),m_points[i].gps.y());
        drawPin(p,sc,colorForType(m_points[i].zone.typeZone),
                m_points[i].zone.typeZone.left(1).toUpper(),i==m_hovered,false,1.0);
    }
    // Pin sélectionné par-dessus
    if (m_selected>=0&&m_selected<m_points.size()&&m_points[m_selected].geocoded) {
        QPointF sc=gpsToScreen(m_points[m_selected].gps.x(),m_points[m_selected].gps.y());
        drawPin(p,sc,colorForType(m_points[m_selected].zone.typeZone),
                m_points[m_selected].zone.typeZone.left(1).toUpper(),false,true,m_animPop);
        drawPopup(p,m_selected);
    }

    drawLegend(p);
    drawCompass(p);
    drawScale(p);

    // Titre
    p.setFont(QFont("Arial",11,QFont::Bold)); p.setPen(QColor("#3C4043"));
    p.drawText(12,22,"Grand Tunis — Carte des Zones (GPS réel)");
    p.setFont(QFont("Arial",8)); p.setPen(QColor("#8e944e"));
    p.drawText(width()-200,height()-6,
               QString("%1 zone(s) affichée(s)").arg(m_points.size()));

    if (m_selected<0&&!m_points.isEmpty()&&!m_loading) {
        p.setPen(QColor("#888")); p.setFont(QFont("Arial",8));
        p.drawText(12,40,"Cliquez sur un marqueur · Molette pour zoomer");
    }

    // Overlay chargement par-dessus tout
    if (m_loading) drawLoadingOverlay(p);
}

// =============================================================================
// INTERACTIONS
// =============================================================================
void ZoneMapWidget::mouseMoveEvent(QMouseEvent *ev)
{
    int prev=m_hovered;
    m_hovered=hitTest(ev->pos());
    setCursor(m_hovered>=0?Qt::PointingHandCursor:Qt::ArrowCursor);
    if (m_hovered!=prev) update();
}

void ZoneMapWidget::mousePressEvent(QMouseEvent *ev)
{
    if (ev->button()!=Qt::LeftButton) return;
    if (m_loading) return;

    // Clic sur bouton Google Maps dans le popup
    if (m_selected>=0&&m_selected<m_points.size()) {
        const ZonePoint &zp=m_points[m_selected];
        double r=14.0;
        QPointF head=gpsToScreen(zp.gps.x(),zp.gps.y())+QPointF(0,-r*1.4);
        int pW=250,pH=120;
        int tx=qBound(4,int(head.x())-pW/2,width()-pW-4);
        int ty=qBound(4,int(head.y())-pH-14,height()-pH-4);
        int iy=ty+45+19+19+19-1;
        QRectF btn(tx+10,iy,pW-20,18);
        if (btn.contains(ev->pos())) {
            QString q=QUrl::toPercentEncoding(
                zp.zone.nom+", "+zp.zone.adresse+", Tunis, Tunisie");
            // Si on a des coords GPS réelles, on les utilise directement
            QString url;
            if (zp.gps.x()!=0||zp.gps.y()!=0)
                url=QString("https://www.google.com/maps?q=%1,%2")
                          .arg(zp.gps.x(),0,'f',6).arg(zp.gps.y(),0,'f',6);
            else
                url="https://www.google.com/maps/search/?api=1&query="+q;
            QDesktopServices::openUrl(QUrl(url));
            return;
        }
    }

    int hit=hitTest(ev->pos());
    if (hit==m_selected) { m_selected=-1; update(); return; }
    m_selected=hit;
    update();
    if (m_selected>=0) {
        auto *anim=new QPropertyAnimation(this,"animPop");
        anim->setDuration(200);
        anim->setStartValue(0.6);
        anim->setEndValue(1.0);
        anim->start(QAbstractAnimation::DeleteWhenStopped);
        emit zoneCliquee(m_points[m_selected].zone);
    }
}

void ZoneMapWidget::leaveEvent(QEvent *) { m_hovered=-1; update(); }

void ZoneMapWidget::wheelEvent(QWheelEvent *ev)
{
    m_zoom=qBound(8.0, m_zoom+ev->angleDelta().y()/120.0*0.5, 17.0);
    update(); ev->accept();
}

// =============================================================================
// PRIORITISATIONWIDGET
// =============================================================================
// =============================================================================
// PRIORISATION INTELLIGENTE — implémentation complète
// =============================================================================

// ── Constructeur ─────────────────────────────────────────────────────────────
PrioritisationWidget::PrioritisationWidget(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *lay = new QVBoxLayout(this);
    lay->setContentsMargins(0,0,0,0);
    lay->setSpacing(8);

    // Barre de résumé (remplie par updateSummary)
    m_summary = new QWidget();
    m_summary->setStyleSheet("background:transparent;");
    m_summary->setLayout(new QHBoxLayout());
    m_summary->layout()->setContentsMargins(0,0,0,0);
    static_cast<QHBoxLayout*>(m_summary->layout())->setSpacing(10);
    lay->addWidget(m_summary);

    // Table
    m_table = new QTableWidget();
    m_table->setColumnCount(7);
    m_table->setHorizontalHeaderLabels({
                                        "Rang", "Zone", "Type", "Superficie (m²)",
                                        "Score /100", "Priorité", "Détail du score"});
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed);
    m_table->setColumnWidth(4, 150);
    m_table->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Fixed);
    m_table->setColumnWidth(5, 130);
    m_table->horizontalHeader()->setSectionResizeMode(6, QHeaderView::Fixed);
    m_table->setColumnWidth(6, 200);
    m_table->verticalHeader()->setVisible(false);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setAlternatingRowColors(false);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setShowGrid(false);
    m_table->setStyleSheet(
        "QTableWidget { background-color:white; border:none;"
        "  font-size:10pt; color:#2C3E50; }"
        "QTableWidget::item { padding:8px 10px;"
        "  border-bottom:1px solid #F0F0F0; }"
        "QTableWidget::item:selected {"
        "  background-color:rgba(142,148,78,0.18); color:#2C3E50; }"
        "QHeaderView::section { background-color:#8e944e; color:white;"
        "  padding:11px 8px; border:none; font-weight:bold; font-size:9.5pt; }"
        "QScrollBar:vertical { width:8px; background:#F5F5F5; }"
        "QScrollBar::handle:vertical { background:#C0C0C0; border-radius:4px; }");
    lay->addWidget(m_table, 1);
}

// ── Algorithme multi-critères ─────────────────────────────────────────────────
//
//  Score total /100 = typeScore (40) + supScore (35) + densScore (25)
//
//  typeScore : potentiel de production de déchets selon la catégorie
//  supScore  : volume absolu estimé (seuils fixes, non relatifs)
//  densScore : interaction type × superficie (zones denses et actives)
//
PrioritisationWidget::ScoreDetail
PrioritisationWidget::calculerScore(const Zone &z) const
{
    ScoreDetail d;

    // ── 1. Type de zone /40 ──────────────────────────────────────────────────
    if      (z.typeZone == "Industrielle")   d.typeScore = 40;
    else if (z.typeZone == "Commerciale")    d.typeScore = 34;
    else if (z.typeZone == "Mixte")          d.typeScore = 27;
    else if (z.typeZone == "Résidentielle")  d.typeScore = 20;
    else if (z.typeZone == "Administrative") d.typeScore = 11;
    else if (z.typeZone == "Zone Verte")     d.typeScore = 5;
    else                                     d.typeScore = 14;

    // ── 2. Superficie absolue /35 ─────────────────────────────────────────────
    double s = z.superficie;
    if      (s > 100000) d.supScore = 35;
    else if (s >  50000) d.supScore = 30;
    else if (s >  20000) d.supScore = 24;
    else if (s >  10000) d.supScore = 18;
    else if (s >   5000) d.supScore = 13;
    else if (s >   2000) d.supScore = 8;
    else if (s >   1000) d.supScore = 5;
    else                 d.supScore = 2;

    // ── 3. Densité de production /25 ─────────────────────────────────────────
    //  Combine le type et la superficie : une grande zone industrielle/commerciale
    //  est exponentiellement plus critique qu'une petite zone verte.
    double typeRatio = d.typeScore / 40.0;
    double supRatio  = d.supScore  / 35.0;
    d.densScore = qRound(typeRatio * supRatio * 25.0);

    d.total = qBound(0, d.typeScore + d.supScore + d.densScore, 100);
    return d;
}

// ── Niveau de priorité ────────────────────────────────────────────────────────
QString PrioritisationWidget::niveauPriorite(int score) const
{
    if (score >= 80) return "🔴  CRITIQUE";
    if (score >= 60) return "🟠  HAUTE";
    if (score >= 40) return "🟡  MOYENNE";
    if (score >= 20) return "🟢  BASSE";
    return                  "⚪  FAIBLE";
}

QColor PrioritisationWidget::couleurPriorite(int score) const
{
    if (score >= 80) return QColor("#C0392B");
    if (score >= 60) return QColor("#E67E22");
    if (score >= 40) return QColor("#D4AC0D");
    if (score >= 20) return QColor("#27AE60");
    return QColor("#95A5A6");
}

// ── Widget barre de score colorée ─────────────────────────────────────────────
QWidget* PrioritisationWidget::makeScoreBar(int score, const QColor &col)
{
    QWidget *w = new QWidget();
    w->setStyleSheet("background:transparent;");
    QHBoxLayout *l = new QHBoxLayout(w);
    l->setContentsMargins(8, 10, 8, 10); l->setSpacing(8);

    // Barre de progression dessinée à la main (QLabel stylé)
    QWidget *track = new QWidget();
    track->setFixedSize(90, 10);
    track->setStyleSheet("background:#E8E8E8; border-radius:5px;");

    QWidget *fill = new QWidget(track);
    int fillW = qRound(score / 100.0 * 90);
    fill->setGeometry(0, 0, fillW, 10);
    fill->setStyleSheet(QString("background:%1; border-radius:5px;").arg(col.name()));

    QLabel *num = new QLabel(QString::number(score));
    num->setStyleSheet(QString("color:%1; font-weight:bold; font-size:10pt;"
                               "background:transparent;").arg(col.name()));
    num->setFixedWidth(28);
    num->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    l->addWidget(num);
    l->addWidget(track);
    return w;
}

// ── Carte de résumé ───────────────────────────────────────────────────────────
QWidget* PrioritisationWidget::makeSummaryCard(const QString &label,
                                               int count, const QColor &col)
{
    QWidget *card = new QWidget();
    QString bg = col.name();
    card->setStyleSheet(QString(
                            "QWidget { background-color:%1; border-radius:10px; }"
                            ).arg(bg));
    card->setFixedHeight(62);
    card->setMinimumWidth(110);

    QVBoxLayout *cl = new QVBoxLayout(card);
    cl->setContentsMargins(14, 8, 14, 8); cl->setSpacing(2);

    QLabel *cnt = new QLabel(QString::number(count));
    cnt->setStyleSheet("color:white; font-size:18pt; font-weight:bold;"
                       "background:transparent;");
    cnt->setAlignment(Qt::AlignCenter);

    QLabel *lbl = new QLabel(label);
    lbl->setStyleSheet("color:rgba(255,255,255,0.88); font-size:8pt;"
                       "background:transparent;");
    lbl->setAlignment(Qt::AlignCenter);

    cl->addWidget(cnt); cl->addWidget(lbl);
    return card;
}

// ── Mise à jour du résumé ─────────────────────────────────────────────────────
void PrioritisationWidget::updateSummary(
    const QList<QPair<Zone,ScoreDetail>> &ranked)
{
    QLayout *lay = m_summary->layout();
    QLayoutItem *item;
    while ((item = lay->takeAt(0))) { delete item->widget(); delete item; }

    auto *hl = static_cast<QHBoxLayout*>(lay);

    int cnt[5] = {0,0,0,0,0};   // CRITIQUE, HAUTE, MOYENNE, BASSE, FAIBLE
    double totalScore = 0;
    for (auto &[z, d] : ranked) {
        totalScore += d.total;
        if      (d.total >= 80) cnt[0]++;
        else if (d.total >= 60) cnt[1]++;
        else if (d.total >= 40) cnt[2]++;
        else if (d.total >= 20) cnt[3]++;
        else                    cnt[4]++;
    }
    int n = ranked.size();
    int avg = n > 0 ? qRound(totalScore / n) : 0;

    struct CardDef { QString lbl; int cnt; QColor col; };
    QList<CardDef> cards = {
                            {"CRITIQUE",  cnt[0], QColor("#C0392B")},
                            {"HAUTE",     cnt[1], QColor("#E67E22")},
                            {"MOYENNE",   cnt[2], QColor("#D4AC0D")},
                            {"BASSE",     cnt[3], QColor("#27AE60")},
                            {"FAIBLE",    cnt[4], QColor("#7F8C8D")},
                            };
    for (auto &c : cards)
        hl->addWidget(makeSummaryCard(c.lbl, c.cnt, c.col));

    hl->addStretch();

    // Score moyen
    QWidget *avgCard = new QWidget();
    avgCard->setStyleSheet("background-color:#34495E; border-radius:10px;");
    avgCard->setFixedHeight(62); avgCard->setMinimumWidth(130);
    QVBoxLayout *al = new QVBoxLayout(avgCard);
    al->setContentsMargins(14,8,14,8); al->setSpacing(2);
    QLabel *av1 = new QLabel(QString::number(avg)+"/100");
    av1->setStyleSheet("color:white;font-size:16pt;font-weight:bold;background:transparent;");
    av1->setAlignment(Qt::AlignCenter);
    QLabel *av2 = new QLabel("Score moyen");
    av2->setStyleSheet("color:rgba(255,255,255,0.80);font-size:8pt;background:transparent;");
    av2->setAlignment(Qt::AlignCenter);
    al->addWidget(av1); al->addWidget(av2);
    hl->addWidget(avgCard);
}

// ── Remplissage de la table ────────────────────────────────────────────────────
void PrioritisationWidget::setZones(const QList<Zone> &zones)
{
    m_table->setRowCount(0);
    if (zones.isEmpty()) { updateSummary({}); return; }

    // Calcul des scores
    QList<QPair<Zone,ScoreDetail>> ranked;
    for (const Zone &z : zones)
        ranked << qMakePair(z, calculerScore(z));

    // Tri décroissant sur le score total
    std::sort(ranked.begin(), ranked.end(),
              [](const QPair<Zone,ScoreDetail> &a, const QPair<Zone,ScoreDetail> &b){
                  return a.second.total > b.second.total;
              });

    updateSummary(ranked);

    // Icônes de rang
    static const QStringList rangIcons = {"🥇","🥈","🥉"};

    int row = 0;
    for (auto &[z, d] : ranked) {
        m_table->insertRow(row);
        m_table->setRowHeight(row, 56);

        auto mkItem = [](const QString &t,
                         int align = Qt::AlignVCenter|Qt::AlignLeft)
        {
            auto *it = new QTableWidgetItem(t);
            it->setTextAlignment(align);
            return it;
        };

        // Rang
        QString rangStr = (row < 3)
                              ? QString("%1  %2").arg(rangIcons[row]).arg(row+1)
                              : QString::number(row+1);
        m_table->setItem(row, 0, mkItem(rangStr, Qt::AlignCenter));

        // Nom
        m_table->setItem(row, 1, mkItem(z.nom));

        // Type (badge coloré)
        QWidget *typeBadge = new QWidget();
        typeBadge->setStyleSheet("background:transparent;");
        QHBoxLayout *tbl = new QHBoxLayout(typeBadge);
        tbl->setContentsMargins(6,8,6,8); tbl->setAlignment(Qt::AlignCenter);
        QLabel *typeLbl = new QLabel(z.typeZone);
        QColor tcol = couleurPriorite(d.total);
        tcol.setAlpha(220);
        typeLbl->setStyleSheet(QString(
                                   "background-color:%1; color:white; border-radius:6px;"
                                   "padding:3px 8px; font-size:8.5pt; font-weight:bold;")
                                   .arg(tcol.name()));
        typeLbl->setAlignment(Qt::AlignCenter);
        tbl->addWidget(typeLbl);
        m_table->setCellWidget(row, 2, typeBadge);

        // Superficie
        m_table->setItem(row, 3,
                         mkItem(QLocale(QLocale::French).toString(z.superficie, 'f', 0) + " m²",
                                Qt::AlignCenter));

        // Barre de score
        m_table->setCellWidget(row, 4,
                               makeScoreBar(d.total, couleurPriorite(d.total)));

        // Badge priorité
        QWidget *prioBadge = new QWidget();
        prioBadge->setStyleSheet("background:transparent;");
        QHBoxLayout *pbl = new QHBoxLayout(prioBadge);
        pbl->setContentsMargins(6,6,6,6); pbl->setAlignment(Qt::AlignCenter);
        QLabel *prioLbl = new QLabel(niveauPriorite(d.total));
        QColor pcol = couleurPriorite(d.total);
        prioLbl->setStyleSheet(QString(
                                   "background-color:%1; color:white; border-radius:8px;"
                                   "padding:5px 10px; font-weight:bold; font-size:8.5pt;")
                                   .arg(pcol.name()));
        prioLbl->setAlignment(Qt::AlignCenter);
        pbl->addWidget(prioLbl);
        m_table->setCellWidget(row, 5, prioBadge);

        // Détail : mini-barres Type / Superficie / Densité
        QWidget *detW = new QWidget();
        detW->setStyleSheet("background:transparent;");
        QVBoxLayout *dvl = new QVBoxLayout(detW);
        dvl->setContentsMargins(8, 4, 8, 4); dvl->setSpacing(3);

        auto mkMiniBar = [&](const QString &lbl, int val, int maxVal, const QColor &c) {
            QWidget *row_w = new QWidget();
            row_w->setStyleSheet("background:transparent;");
            QHBoxLayout *rl = new QHBoxLayout(row_w);
            rl->setContentsMargins(0,0,0,0); rl->setSpacing(4);
            QLabel *lb = new QLabel(lbl);
            lb->setStyleSheet("font-size:7.5pt; color:#7B8794; background:transparent;");
            lb->setFixedWidth(20);
            QWidget *track = new QWidget();
            track->setFixedSize(90, 6);
            track->setStyleSheet("background:#E8E8E8; border-radius:3px;");
            QWidget *fill = new QWidget(track);
            int fw = maxVal > 0 ? qRound((double)val/maxVal * 90) : 0;
            fill->setGeometry(0, 0, fw, 6);
            fill->setStyleSheet(QString("background:%1; border-radius:3px;").arg(c.name()));
            QLabel *num = new QLabel(QString("%1/%2").arg(val).arg(maxVal));
            num->setStyleSheet("font-size:7pt; color:#95A5A6; background:transparent;");
            num->setFixedWidth(36);
            rl->addWidget(lb); rl->addWidget(track); rl->addWidget(num);
            return row_w;
        };

        dvl->addWidget(mkMiniBar("T",  d.typeScore, 40, QColor("#8e944e")));
        dvl->addWidget(mkMiniBar("S",  d.supScore,  35, QColor("#05668D")));
        dvl->addWidget(mkMiniBar("D",  d.densScore, 25, QColor("#E67E22")));
        m_table->setCellWidget(row, 6, detW);

        // Teinte de fond selon priorité
        QColor rowBg = couleurPriorite(d.total);
        rowBg.setAlpha(14);
        for (int c = 0; c < 4; c++)
            if (m_table->item(row,c))
                m_table->item(row,c)->setBackground(rowBg);

        row++;
    }
}

// =============================================================================
// CONSTRUCTEUR ZonePages
// =============================================================================
ZonePages::ZonePages(QWidget *parent)
    : QWidget(parent), currentEditId(-1), sortColumn(0), sortAscending(true)
{
    setObjectName("ZonePages");
    setStyleSheet(
        "QWidget#ZonePages { background-color:#F0F3F5; }"
        "QWidget#topButtonBar,QWidget#searchBar { background-color:transparent; }"
        "QPushButton#btnSearch,QPushButton#btnTriNom,QPushButton#btnTriType,"
        "QPushButton#btnExportPdf,QPushButton#btnExportCsv {"
        "  background-color:#8e944e;color:white;border:none;"
        "  border-radius:8px;padding:10px 20px;font-size:10pt;font-weight:bold;}"
        "QPushButton#btnSearch:hover,QPushButton#btnTriNom:hover,"
        "QPushButton#btnTriType:hover,QPushButton#btnExportPdf:hover,"
        "QPushButton#btnExportCsv:hover{background-color:#6d7339;}"
        "QPushButton#btnConfirmAdd,QPushButton#btnConfirmUpdate{"
        "  background-color:#8e944e;color:white;border:none;"
        "  border-radius:10px;padding:12px 30px;font-size:11pt;font-weight:bold;}"
        "QPushButton#btnConfirmAdd:hover,QPushButton#btnConfirmUpdate:hover{"
        "  background-color:#6d7339;}"
        "QLineEdit,QComboBox,QDoubleSpinBox{"
        "  border:2px solid #E0E0E0;border-radius:8px;"
        "  padding:8px 12px;background-color:white;color:#2C3E50;}"
        "QComboBox QAbstractItemView{background-color:white;color:#2C3E50;"
        "  selection-background-color:rgba(142,148,78,0.25);selection-color:#2C3E50;}"
        "QLabel{color:#2C3E50;font-size:9.5pt;font-weight:600;}"
        "QLabel#formTitle{color:#8e944e;font-size:18pt;font-weight:800;}"
        "QWidget#pageForm QLabel{margin-top:6px;margin-bottom:4px;}"
        "QTableWidget{background-color:white;alternate-background-color:#F7F8FA;"
        "  border:2px solid #E0E0E0;border-radius:10px;"
        "  gridline-color:#E0E0E0;font-size:10pt;color:#2C3E50;}"
        "QTableWidget::viewport{background-color:white;}"
        "QTableWidget::item{padding:10px;border-bottom:1px solid #F0F0F0;}"
        "QTableWidget::item:selected{background-color:rgba(142,148,78,0.22);color:#2C3E50;}"
        "QHeaderView::section{background-color:#8e944e;color:white;padding:12px;"
        "  border:none;font-weight:bold;font-size:10pt;}"
        "QHeaderView::section:hover{background-color:#6d7339;}"
        "QWidget#formFieldsContainer{background-color:white;border:2px solid #8e944e;border-radius:15px;}"
        "QWidget#statsLeftContainer,QWidget#statsRightContainer{"
        "  background-color:white;border:2px solid #E0E0E0;border-radius:15px;}"
        );

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(15,10,15,10);

    // ── Navigation ─────────────────────────────────────────────────────────
    QWidget *topButtonBar = new QWidget(); topButtonBar->setObjectName("topButtonBar");
    QHBoxLayout *navLayout = new QHBoxLayout(topButtonBar);
    navLayout->setSpacing(10); navLayout->setContentsMargins(0,0,0,0);

    btnListZones  = new QPushButton("Liste des Zones");
    btnAddZone    = new QPushButton("Ajouter une Zone");
    btnStatistics = new QPushButton("Statistiques");
    btnMap        = new QPushButton("Carte Interactive");
    btnPriority   = new QPushButton("Priorisation");

    for (QPushButton *b : {btnListZones,btnAddZone,btnStatistics,btnMap,btnPriority})
    { b->setMinimumHeight(45); b->setCursor(Qt::PointingHandCursor); }

    navLayout->addWidget(btnListZones);
    navLayout->addWidget(btnAddZone);
    navLayout->addWidget(btnStatistics);
    navLayout->addWidget(btnMap);
    navLayout->addWidget(btnPriority);
    navLayout->addStretch();
    mainLayout->addWidget(topButtonBar);

    pagesStack = new QStackedWidget();

    // =========================================================================
    // PAGE 1 : LISTE
    // =========================================================================
    pageList = new QWidget();
    QVBoxLayout *listLayout = new QVBoxLayout(pageList);
    listLayout->setSpacing(10);

    QWidget *searchBar = new QWidget(); searchBar->setObjectName("searchBar");
    QHBoxLayout *searchLayout = new QHBoxLayout(searchBar);
    searchLayout->setSpacing(8); searchLayout->setContentsMargins(0,0,0,0);

    searchBox = new QLineEdit();
    searchBox->setObjectName("searchBox");
    searchBox->setPlaceholderText("Rechercher par type, ID, localisation...");
    searchBox->setMinimumHeight(42); searchBox->setMinimumWidth(300);
    searchBox->setClearButtonEnabled(true);
    connect(searchBox,&QLineEdit::textChanged,  this,&ZonePages::rechercherZone);
    connect(searchBox,&QLineEdit::returnPressed,this,&ZonePages::rechercherZone);

    btnSearch = new QPushButton("Rechercher"); btnSearch->setObjectName("btnSearch");
    btnSearch->setMinimumHeight(42); btnSearch->setCursor(Qt::PointingHandCursor);

    sortCombo = new QComboBox(); sortCombo->setObjectName("sortCombo");
    sortCombo->setMinimumHeight(42); sortCombo->setMinimumWidth(145);
    sortCombo->addItem("Tous les types","");
    sortCombo->addItem("Résidentielle","Résidentielle");
    sortCombo->addItem("Commerciale","Commerciale");
    sortCombo->addItem("Industrielle","Industrielle");
    sortCombo->addItem("Mixte","Mixte");
    sortCombo->addItem("Zone Verte","Zone Verte");
    sortCombo->addItem("Administrative","Administrative");
    connect(sortCombo,QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,&ZonePages::filtrerParType);

    btnTriNom = new QPushButton("Tri Nom"); btnTriNom->setObjectName("btnTriNom");
    btnTriNom->setMinimumHeight(42); btnTriNom->setCursor(Qt::PointingHandCursor);
    btnTriType = new QPushButton("Tri Type"); btnTriType->setObjectName("btnTriType");
    btnTriType->setMinimumHeight(42); btnTriType->setCursor(Qt::PointingHandCursor);
    btnExportPdf = new QPushButton("PDF"); btnExportPdf->setObjectName("btnExportPdf");
    btnExportPdf->setMinimumHeight(42); btnExportPdf->setCursor(Qt::PointingHandCursor);
    btnExportCsv = new QPushButton("CSV"); btnExportCsv->setObjectName("btnExportCsv");
    btnExportCsv->setMinimumHeight(42); btnExportCsv->setCursor(Qt::PointingHandCursor);

    searchLayout->addWidget(searchBox);
    searchLayout->addWidget(btnSearch);
    searchLayout->addWidget(sortCombo);
    searchLayout->addWidget(btnTriNom);
    searchLayout->addWidget(btnTriType);
    searchLayout->addStretch();
    searchLayout->addWidget(btnExportPdf);
    searchLayout->addWidget(btnExportCsv);

    lblResultCount = new QLabel("");
    lblResultCount->setStyleSheet("color:#8e944e;font-size:9pt;font-weight:600;background:transparent;");
    zoneTable = new QTableWidget(); zoneTable->setObjectName("zoneTable");
    listLayout->addWidget(searchBar);
    listLayout->addWidget(lblResultCount);
    listLayout->addWidget(zoneTable);

    // =========================================================================
    // PAGE 2 : FORMULAIRE
    // =========================================================================
    pageForm = new QWidget(); pageForm->setObjectName("pageForm");
    QVBoxLayout *formMainLayout = new QVBoxLayout(pageForm);
    formMainLayout->setAlignment(Qt::AlignHCenter);
    formMainLayout->setSpacing(18); formMainLayout->setContentsMargins(0,10,0,0);

    formTitle = new QLabel("Ajouter une Zone");
    formTitle->setObjectName("formTitle"); formTitle->setAlignment(Qt::AlignCenter);
    formMainLayout->addWidget(formTitle);

    QWidget *formFieldsContainer = new QWidget();
    formFieldsContainer->setObjectName("formFieldsContainer");
    formFieldsContainer->setMaximumWidth(900);
    QGridLayout *formGrid = new QGridLayout(formFieldsContainer);
    formGrid->setVerticalSpacing(18); formGrid->setHorizontalSpacing(20);
    formGrid->setContentsMargins(30,25,30,25);

    const QString lblS="color:#2C3E50;font-size:9.5pt;font-weight:600;"
                         "background:transparent;border:none;margin-top:6px;margin-bottom:4px;";
    QLabel *lblNom=new QLabel("Nom de la Zone *"); lblNom->setStyleSheet(lblS);
    QLabel *lblAdr=new QLabel("Adresse *");         lblAdr->setStyleSheet(lblS);
    QLabel *lblSup=new QLabel("Superficie (m²) *"); lblSup->setStyleSheet(lblS);
    QLabel *lblTyp=new QLabel("Type de Zone *");    lblTyp->setStyleSheet(lblS);

    inputNom=new QLineEdit(); inputNom->setPlaceholderText("Ex: Ariana Centre, Menzah 5...");
    inputNom->setMaxLength(100); inputNom->setMinimumHeight(42);
    inputAdresse=new QLineEdit(); inputAdresse->setPlaceholderText("Ex: Avenue Habib Bourguiba...");
    inputAdresse->setMaxLength(255); inputAdresse->setMinimumHeight(42);
    inputSuperficie=new QDoubleSpinBox(); inputSuperficie->setMinimum(0.01);
    inputSuperficie->setMaximum(99999999.99); inputSuperficie->setDecimals(2);
    inputSuperficie->setValue(1000.0); inputSuperficie->setSuffix(" m²");
    inputSuperficie->setMinimumHeight(42); inputSuperficie->setGroupSeparatorShown(true);
    inputTypeZone=new QComboBox(); inputTypeZone->setMinimumHeight(42);
    inputTypeZone->addItem("Résidentielle"); inputTypeZone->addItem("Commerciale");
    inputTypeZone->addItem("Industrielle");  inputTypeZone->addItem("Mixte");
    inputTypeZone->addItem("Zone Verte");    inputTypeZone->addItem("Administrative");

    formGrid->addWidget(lblNom,0,0); formGrid->addWidget(inputNom,1,0);
    formGrid->addWidget(lblAdr,0,1); formGrid->addWidget(inputAdresse,1,1);
    formGrid->addWidget(lblSup,2,0); formGrid->addWidget(inputSuperficie,3,0);
    formGrid->addWidget(lblTyp,2,1); formGrid->addWidget(inputTypeZone,3,1);
    formMainLayout->addWidget(formFieldsContainer,0,Qt::AlignHCenter);

    QLabel *noteNonNull=new QLabel("  Tous les champs sont obligatoires (NOT NULL — table ZONE)");
    noteNonNull->setStyleSheet("background-color:rgba(142,148,78,0.1);border:1px solid #8e944e;"
                               "border-radius:8px;padding:8px 14px;color:#2C3E50;font-size:9pt;");
    noteNonNull->setMaximumWidth(880);
    formMainLayout->addWidget(noteNonNull,0,Qt::AlignHCenter);

    QHBoxLayout *btnFormLayout=new QHBoxLayout(); btnFormLayout->setSpacing(15);
    btnFormLayout->addStretch();
    btnConfirmAdd=new QPushButton("Enregistrer la Zone"); btnConfirmAdd->setObjectName("btnConfirmAdd");
    btnConfirmAdd->setMinimumWidth(200); btnConfirmAdd->setMinimumHeight(44);
    btnConfirmAdd->setCursor(Qt::PointingHandCursor);
    btnConfirmUpdate=new QPushButton("Mettre a Jour"); btnConfirmUpdate->setObjectName("btnConfirmUpdate");
    btnConfirmUpdate->setMinimumWidth(200); btnConfirmUpdate->setMinimumHeight(44);
    btnConfirmUpdate->setVisible(false); btnConfirmUpdate->setCursor(Qt::PointingHandCursor);
    btnFormLayout->addWidget(btnConfirmAdd); btnFormLayout->addWidget(btnConfirmUpdate);
    btnFormLayout->addStretch();
    formMainLayout->addLayout(btnFormLayout); formMainLayout->addStretch();

    // =========================================================================
    // PAGE 3 : STATISTIQUES
    // =========================================================================
    pageStats = new QWidget();
    QHBoxLayout *statsLayout = new QHBoxLayout(pageStats); statsLayout->setSpacing(20);
    statsLeftContainer=new QWidget(); statsLeftContainer->setObjectName("statsLeftContainer");
    statsRightContainer=new QWidget(); statsRightContainer->setObjectName("statsRightContainer");
    statsLayout->addWidget(statsLeftContainer); statsLayout->addWidget(statsRightContainer);

    // =========================================================================
    // PAGE 4 : CARTE INTERACTIVE
    // =========================================================================
    pageMap = new QWidget();
    QVBoxLayout *mapLayout = new QVBoxLayout(pageMap);
    mapLayout->setSpacing(8); mapLayout->setContentsMargins(0,0,0,0);

    // Toolbar carte
    QWidget *mapToolBar = new QWidget();
    QHBoxLayout *mapTL = new QHBoxLayout(mapToolBar);
    mapTL->setContentsMargins(0,4,0,4); mapTL->setSpacing(10);

    QLabel *mapTitleLbl = new QLabel("Carte Interactive des Zones — Grand Tunis");
    mapTitleLbl->setStyleSheet("font-size:14pt;font-weight:bold;color:#8e944e;background:transparent;");

    mapFilterCombo = new QComboBox(); mapFilterCombo->setMinimumHeight(38);
    mapFilterCombo->setMinimumWidth(170);
    mapFilterCombo->addItem("Tous les types","");
    mapFilterCombo->addItem("Résidentielle","Résidentielle");
    mapFilterCombo->addItem("Commerciale","Commerciale");
    mapFilterCombo->addItem("Industrielle","Industrielle");
    mapFilterCombo->addItem("Mixte","Mixte");
    mapFilterCombo->addItem("Zone Verte","Zone Verte");
    mapFilterCombo->addItem("Administrative","Administrative");

    QPushButton *btnRefreshMap = new QPushButton("Actualiser");
    btnRefreshMap->setObjectName("btnSearch");
    btnRefreshMap->setMinimumHeight(38); btnRefreshMap->setCursor(Qt::PointingHandCursor);

    mapInfoLabel = new QLabel("Cliquez sur un marqueur pour voir les détails.");
    mapInfoLabel->setStyleSheet("color:#7B8794;font-size:8.5pt;background:transparent;");

    mapTL->addWidget(mapTitleLbl); mapTL->addStretch();
    mapTL->addWidget(mapInfoLabel);
    mapTL->addWidget(mapFilterCombo);
    mapTL->addWidget(btnRefreshMap);

    // Widget carte
    mapWidget = new ZoneMapWidget();

    // Panneau détail zone sélectionnée
    mapZoneDetail = new QLabel("Sélectionnez une zone sur la carte pour afficher ses détails.");
    mapZoneDetail->setStyleSheet(
        "background-color:white;border:2px solid #8e944e;border-radius:10px;"
        "padding:12px 18px;color:#2C3E50;font-size:10pt;");
    mapZoneDetail->setWordWrap(true);
    mapZoneDetail->setFixedHeight(80);

    mapLayout->addWidget(mapToolBar);
    mapLayout->addWidget(mapWidget, 1);
    mapLayout->addWidget(mapZoneDetail);

    connect(mapFilterCombo,QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,&ZonePages::rafraichirCarte);
    connect(btnRefreshMap,&QPushButton::clicked,this,&ZonePages::rafraichirCarte);
    connect(mapWidget,&ZoneMapWidget::zoneCliquee,this,&ZonePages::onZoneCliquee);

    // =========================================================================
    // PAGE 5 : PRIORISATION INTELLIGENTE
    // =========================================================================
    pagePriority = new QWidget();
    QVBoxLayout *prioLayout = new QVBoxLayout(pagePriority);
    prioLayout->setSpacing(10); prioLayout->setContentsMargins(0,0,0,0);

    QWidget *prioHeader = new QWidget();
    prioHeader->setStyleSheet("background-color:white;border:2px solid #8e944e;"
                              "border-radius:12px;padding:4px;");
    QHBoxLayout *prioHdrL = new QHBoxLayout(prioHeader);
    prioHdrL->setContentsMargins(16,10,16,10);
    QLabel *prioTitle = new QLabel("Priorisation Intelligente des Zones");
    prioTitle->setStyleSheet("font-size:16pt;font-weight:bold;color:#8e944e;"
                             "background:transparent;border:none;");
    prioInfoLabel = new QLabel();
    prioInfoLabel->setStyleSheet("font-size:9pt;color:#7B8794;background:transparent;border:none;");
    prioInfoLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);
    QPushButton *btnRefreshPrio = new QPushButton("Recalculer");
    btnRefreshPrio->setObjectName("btnSearch");
    btnRefreshPrio->setMinimumHeight(36); btnRefreshPrio->setCursor(Qt::PointingHandCursor);
    prioHdrL->addWidget(prioTitle); prioHdrL->addStretch();
    prioHdrL->addWidget(prioInfoLabel); prioHdrL->addWidget(btnRefreshPrio);

    QWidget *prioLegend = new QWidget();
    prioLegend->setStyleSheet("background-color:white;border:1px solid #E0E0E0;border-radius:8px;");
    QHBoxLayout *legL = new QHBoxLayout(prioLegend);
    legL->setContentsMargins(12,6,12,6); legL->setSpacing(16);
    for (auto &[lbl,col] : QList<QPair<QString,QString>>{
                                                           {"CRITIQUE (80-100)","#C0392B"},{"HAUTE (60-79)","#E67E22"},
                                                           {"MOYENNE (40-59)","#F1C40F"},{"BASSE (20-39)","#27AE60"},{"FAIBLE (0-19)","#95A5A6"}})
    {
        QLabel *dot=new QLabel("●");
        dot->setStyleSheet(QString("color:%1;font-size:13pt;background:transparent;border:none;").arg(col));
        QLabel *txt=new QLabel(lbl);
        txt->setStyleSheet("font-size:8.5pt;color:#2C3E50;background:transparent;border:none;");
        legL->addWidget(dot); legL->addWidget(txt);
    }
    legL->addStretch();

    QLabel *prioNote = new QLabel(
        "  Score = Type (40%) + Superficie relative (40%) + Densité d'usage (20%)  "
        "— Intervenir en priorité sur les scores les plus élevés.");
    prioNote->setStyleSheet("background-color:rgba(142,148,78,0.08);border:1px solid #8e944e;"
                            "border-radius:8px;padding:6px 12px;color:#2C3E50;font-size:8.5pt;");
    prioNote->setWordWrap(true);

    prioWidget = new PrioritisationWidget();
    prioLayout->addWidget(prioHeader);
    prioLayout->addWidget(prioLegend);
    prioLayout->addWidget(prioNote);
    prioLayout->addWidget(prioWidget,1);
    connect(btnRefreshPrio,&QPushButton::clicked,this,&ZonePages::rafraichirPriorisation);

    // ── Assemblage ────────────────────────────────────────────────────────
    pagesStack->addWidget(pageList);
    pagesStack->addWidget(pageForm);
    pagesStack->addWidget(pageStats);
    pagesStack->addWidget(pageMap);
    pagesStack->addWidget(pagePriority);
    mainLayout->addWidget(pagesStack);

    // ── Connexions ────────────────────────────────────────────────────────
    connect(btnListZones, &QPushButton::clicked,this,&ZonePages::showListPage);
    connect(btnAddZone,   &QPushButton::clicked,this,&ZonePages::showFormPage);
    connect(btnStatistics,&QPushButton::clicked,this,&ZonePages::showStatsPage);
    connect(btnMap,       &QPushButton::clicked,this,&ZonePages::showMapPage);
    connect(btnPriority,  &QPushButton::clicked,this,&ZonePages::showPriorityPage);
    connect(btnConfirmAdd,   &QPushButton::clicked,this,&ZonePages::ajouterZone);
    connect(btnConfirmUpdate,&QPushButton::clicked,this,&ZonePages::modifierZone);
    connect(btnSearch,   &QPushButton::clicked,this,&ZonePages::rechercherZone);
    connect(btnTriNom,   &QPushButton::clicked,this,&ZonePages::trierParNom);
    connect(btnTriType,  &QPushButton::clicked,this,&ZonePages::trierParType);
    connect(btnExportPdf,&QPushButton::clicked,this,&ZonePages::exporterPDF);
    connect(btnExportCsv,&QPushButton::clicked,this,&ZonePages::exporterCSV);
    connect(inputNom,     &QLineEdit::textChanged,[this](){inputNom->setStyleSheet("");});
    connect(inputAdresse, &QLineEdit::textChanged,[this](){inputAdresse->setStyleSheet("");});
    connect(inputSuperficie,QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            [this](double){inputSuperficie->setStyleSheet("");});
    connect(zoneTable->horizontalHeader(),&QHeaderView::sectionClicked,
            this,&ZonePages::trierColonne);

    setupZoneTable();
    setupCharts();
    rafraichirTable();
    showListPage();
}

ZonePages::~ZonePages() {}

// =============================================================================
// NAVIGATION
// =============================================================================
void ZonePages::showListPage()
{
    rafraichirTable();
    pagesStack->setCurrentWidget(pageList);
    setAllNav(btnListZones,btnAddZone,btnStatistics,btnMap,btnPriority,btnListZones);
}
void ZonePages::showFormPage()
{
    viderFormulaire(); formTitle->setText("Ajouter une Zone");
    btnConfirmAdd->setVisible(true); btnConfirmUpdate->setVisible(false);
    currentEditId=-1; pagesStack->setCurrentWidget(pageForm);
    setAllNav(btnListZones,btnAddZone,btnStatistics,btnMap,btnPriority,btnAddZone);
}
void ZonePages::showStatsPage()
{
    setupCharts(); pagesStack->setCurrentWidget(pageStats);
    setAllNav(btnListZones,btnAddZone,btnStatistics,btnMap,btnPriority,btnStatistics);
}
void ZonePages::showMapPage()
{
    rafraichirCarte(); pagesStack->setCurrentWidget(pageMap);
    setAllNav(btnListZones,btnAddZone,btnStatistics,btnMap,btnPriority,btnMap);
}
void ZonePages::showPriorityPage()
{
    rafraichirPriorisation(); pagesStack->setCurrentWidget(pagePriority);
    setAllNav(btnListZones,btnAddZone,btnStatistics,btnMap,btnPriority,btnPriority);
}

// =============================================================================
// CARTE — rafraichissement
// =============================================================================
void ZonePages::rafraichirCarte()
{
    QString typeFiltre = mapFilterCombo->currentData().toString();
    QList<Zone> zones = runQuery(
        "SELECT ID_ZONE,NOM,ADRESSE,SUPERFICIE,TYPEZONE FROM ZONE ORDER BY ID_ZONE");
    mapWidget->setZones(zones, typeFiltre);
    int nb=0;
    for (const Zone &z:zones) if(typeFiltre.isEmpty()||z.typeZone==typeFiltre) nb++;
    mapInfoLabel->setText(QString("%1 zone(s) — Cliquez sur un marqueur pour les détails").arg(nb));
    mapZoneDetail->setText("Sélectionnez une zone sur la carte pour afficher ses détails.");
}

// =============================================================================
// CARTE — clic zone → panneau détail + lien Google Maps
// =============================================================================
void ZonePages::onZoneCliquee(const Zone &z)
{
    // Coordonnées approximatives pour le lien Google Maps
    // On construit l'URL de recherche avec le nom + Tunis
    QString query  = QUrl::toPercentEncoding(z.nom + ", " + z.adresse + ", Tunis, Tunisie");
    QString mapsUrl = "https://www.google.com/maps/search/?api=1&query=" + query;

    mapZoneDetail->setText(
        QString("<b style='color:#8e944e'>%1</b> &nbsp;|&nbsp; "
                "%2 &nbsp;|&nbsp; Superficie : <b>%3 m²</b> &nbsp;|&nbsp; "
                "Type : <b>%4</b> &nbsp;&nbsp; "
                "<a href='%5' style='color:#05668D'>Voir sur Google Maps ↗</a>")
            .arg(z.nom.toHtmlEscaped(), z.adresse.toHtmlEscaped())
            .arg(z.superficie,0,'f',0)
            .arg(z.typeZone.toHtmlEscaped(), mapsUrl));
    mapZoneDetail->setTextFormat(Qt::RichText);
    mapZoneDetail->setOpenExternalLinks(true);

    mapInfoLabel->setText(QString("Zone sélectionnée : %1").arg(z.nom));
}

// =============================================================================
// PRIORISATION — rafraichissement
// =============================================================================
void ZonePages::rafraichirPriorisation()
{
    QList<Zone> zones = runQuery(
        "SELECT ID_ZONE,NOM,ADRESSE,SUPERFICIE,TYPEZONE FROM ZONE ORDER BY ID_ZONE");
    prioWidget->setZones(zones);
    prioInfoLabel->setText(
        QString("%1 zone(s) analysée(s) | %2")
            .arg(zones.size())
            .arg(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm")));
}

// =============================================================================
// CONFIGURATION TABLEAU
// =============================================================================
void ZonePages::setupZoneTable()
{
    zoneTable->setColumnCount(6);
    zoneTable->setHorizontalHeaderLabels({"ID","Nom","Adresse","Superficie (m2)","Type","Operations"});
    zoneTable->horizontalHeader()->setStretchLastSection(false);
    zoneTable->horizontalHeader()->setSectionResizeMode(0,QHeaderView::ResizeToContents);
    zoneTable->horizontalHeader()->setSectionResizeMode(1,QHeaderView::Stretch);
    zoneTable->horizontalHeader()->setSectionResizeMode(2,QHeaderView::Stretch);
    zoneTable->horizontalHeader()->setSectionResizeMode(3,QHeaderView::ResizeToContents);
    zoneTable->horizontalHeader()->setSectionResizeMode(4,QHeaderView::ResizeToContents);
    zoneTable->horizontalHeader()->setSectionResizeMode(5,QHeaderView::Fixed);
    zoneTable->setColumnWidth(5,110);
    zoneTable->verticalHeader()->setVisible(false);
    zoneTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    zoneTable->setSelectionMode(QAbstractItemView::SingleSelection);
    zoneTable->setAlternatingRowColors(true);
    zoneTable->setShowGrid(true);
    zoneTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    zoneTable->setFocusPolicy(Qt::NoFocus);
    zoneTable->setSortingEnabled(false);
}

// =============================================================================
// ORACLE helper
// =============================================================================
static QList<Zone> runQuery(const QString &sql, const QMap<QString,QVariant> &params)
{
    QList<Zone> liste;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return liste;
    QSqlQuery q(db);
    q.prepare(sql);
    for (auto it=params.begin();it!=params.end();++it)
        q.bindValue(it.key(),it.value());
    if (!q.exec()) { qWarning()<<"SQL error:"<<q.lastError().text(); return liste; }
    while (q.next()) {
        Zone z;
        z.id_zone    = q.value("ID_ZONE").toInt();
        z.nom        = q.value("NOM").toString();
        z.adresse    = q.value("ADRESSE").toString();
        z.superficie = q.value("SUPERFICIE").toDouble();
        z.typeZone   = q.value("TYPEZONE").toString();
        liste << z;
    }
    return liste;
}

// =============================================================================
// CHARGER / RAFRAÎCHIR
// =============================================================================
void ZonePages::chargerTable(const QList<Zone> &liste)
{
    zoneTable->setRowCount(0);
    int row=0;
    for (const Zone &z:liste) ajouterLigneTable(z,row++);
    lblResultCount->setText(QString("  %1 zone(s) trouvee(s)").arg(liste.size()));
}

void ZonePages::rafraichirTable()
{
    searchBox->blockSignals(true); searchBox->clear(); searchBox->blockSignals(false);
    sortCombo->blockSignals(true); sortCombo->setCurrentIndex(0); sortCombo->blockSignals(false);
    sortColumn=0; sortAscending=true;
    zoneTable->setHorizontalHeaderLabels({"ID","Nom","Adresse","Superficie (m2)","Type","Operations"});
    chargerTable(runQuery("SELECT ID_ZONE,NOM,ADRESSE,SUPERFICIE,TYPEZONE FROM ZONE ORDER BY ID_ZONE"));
    setupCharts();
}

// =============================================================================
// RECHERCHE / FILTRE / TRI
// =============================================================================
void ZonePages::rechercherZone()
{
    QString terme=searchBox->text().trimmed();
    QString typeFiltre=sortCombo->currentData().toString();
    QString sql="SELECT ID_ZONE,NOM,ADRESSE,SUPERFICIE,TYPEZONE FROM ZONE WHERE 1=1 ";
    QMap<QString,QVariant> params;
    if (!terme.isEmpty()) {
        sql+="AND (UPPER(NOM) LIKE UPPER(:t) OR UPPER(ADRESSE) LIKE UPPER(:t) "
               "OR UPPER(TYPEZONE) LIKE UPPER(:t) OR TO_CHAR(ID_ZONE) LIKE :t) ";
        params[":t"]="%"+terme+"%";
    }
    if (!typeFiltre.isEmpty()) { sql+="AND TYPEZONE=:typ "; params[":typ"]=typeFiltre; }
    QStringList cols={"ID_ZONE","NOM","ADRESSE","SUPERFICIE","TYPEZONE"};
    if (sortColumn>=0&&sortColumn<5)
        sql+="ORDER BY "+cols[sortColumn]+(sortAscending?" ASC":" DESC");
    else sql+="ORDER BY ID_ZONE";
    chargerTable(runQuery(sql,params));
}
void ZonePages::filtrerParType(){ rechercherZone(); }

static void majEntetes(QTableWidget *t,int col,bool asc){
    QStringList h={"ID","Nom","Adresse","Superficie (m2)","Type","Operations"};
    for (int i=0;i<5;i++){
        QString lbl=h[i]; if(i==col) lbl+=(asc?" A":" D");
        t->horizontalHeaderItem(i)->setText(lbl);
    }
}
void ZonePages::trierColonne(int col){
    if(col==5) return;
    if(col==sortColumn) sortAscending=!sortAscending;
    else{sortColumn=col;sortAscending=true;}
    majEntetes(zoneTable,sortColumn,sortAscending); rechercherZone();
}
void ZonePages::trierParNom(){
    if(sortColumn==1) sortAscending=!sortAscending; else{sortColumn=1;sortAscending=true;}
    majEntetes(zoneTable,sortColumn,sortAscending); rechercherZone();
}
void ZonePages::trierParType(){
    if(sortColumn==4) sortAscending=!sortAscending; else{sortColumn=4;sortAscending=true;}
    majEntetes(zoneTable,sortColumn,sortAscending); rechercherZone();
}

// =============================================================================
// LIGNE TABLEAU
// =============================================================================
void ZonePages::ajouterLigneTable(const Zone &z,int row)
{
    zoneTable->insertRow(row); zoneTable->setRowHeight(row,60);
    auto mkItem=[](const QString &t,int a=Qt::AlignVCenter|Qt::AlignLeft){
        auto *it=new QTableWidgetItem(t); it->setTextAlignment(a); return it;
    };
    zoneTable->setItem(row,0,mkItem(QString::number(z.id_zone),Qt::AlignCenter));
    zoneTable->setItem(row,1,mkItem(z.nom));
    zoneTable->setItem(row,2,mkItem(z.adresse));
    zoneTable->setItem(row,3,mkItem(QString::number(z.superficie,'f',2)+" m2",Qt::AlignCenter));
    zoneTable->setItem(row,4,mkItem(z.typeZone,Qt::AlignCenter));

    QWidget *btnWidget=new QWidget(); btnWidget->setStyleSheet("background-color:transparent;");
    QHBoxLayout *bl=new QHBoxLayout(btnWidget);
    bl->setContentsMargins(0,0,0,0); bl->setSpacing(10); bl->setAlignment(Qt::AlignCenter);
    QSize iconSize(35,35);

    QPushButton *btnUpdate=new QPushButton();
    QPixmap upPx(":/images/update.png");
    btnUpdate->setIcon(QIcon(upPx.scaled(iconSize,Qt::KeepAspectRatio,Qt::SmoothTransformation)));
    btnUpdate->setIconSize(iconSize); btnUpdate->setFixedSize(iconSize); btnUpdate->setFlat(true);
    btnUpdate->setStyleSheet("QPushButton{background:transparent;border:none;}");
    btnUpdate->setCursor(Qt::PointingHandCursor); btnUpdate->setToolTip("Modifier");

    QPushButton *btnDelete=new QPushButton();
    QPixmap delPx(":/images/delete.png");
    btnDelete->setIcon(QIcon(delPx.scaled(iconSize,Qt::KeepAspectRatio,Qt::SmoothTransformation)));
    btnDelete->setIconSize(iconSize); btnDelete->setFixedSize(iconSize); btnDelete->setFlat(true);
    btnDelete->setStyleSheet("QPushButton{background:transparent;border:none;}");
    btnDelete->setCursor(Qt::PointingHandCursor); btnDelete->setToolTip("Supprimer");

    connect(btnUpdate,&QPushButton::clicked,[this,z](){
        remplirFormulaire(z); currentEditId=z.id_zone;
        formTitle->setText("Modifier la Zone");
        btnConfirmAdd->setVisible(false); btnConfirmUpdate->setVisible(true);
        pagesStack->setCurrentWidget(pageForm);
        setAllNav(btnListZones,btnAddZone,btnStatistics,btnMap,btnPriority,btnAddZone);
    });
    connect(btnDelete,&QPushButton::clicked,[this,z](){
        if(QMessageBox::question(this,"Confirmation",
                                  QString("Supprimer la zone \"%1\" (ID:%2) ?").arg(z.nom).arg(z.id_zone),
                                  QMessageBox::Yes|QMessageBox::No)!=QMessageBox::Yes) return;
        QSqlQuery q(QSqlDatabase::database());
        q.prepare("DELETE FROM ZONE WHERE ID_ZONE=:id"); q.bindValue(":id",z.id_zone);
        if(q.exec()){QMessageBox::information(this,"Succes","Zone supprimee !"); rafraichirTable();}
        else QMessageBox::critical(this,"Erreur BD","Suppression impossible :\n"+q.lastError().text());
    });
    bl->addWidget(btnUpdate); bl->addWidget(btnDelete);
    zoneTable->setCellWidget(row,5,btnWidget);
}

// =============================================================================
// CRUD Oracle
// =============================================================================
int ZonePages::prochainIdZone(){
    QSqlQuery q(QSqlDatabase::database());
    q.prepare("SELECT NVL(MAX(ID_ZONE),0)+1 FROM ZONE");
    if(q.exec()&&q.next()) return q.value(0).toInt(); return 1;
}

bool ZonePages::validerFormulaire()
{
    const QString styleOk="border:2px solid #E0E0E0;border-radius:8px;"
                            "padding:8px 12px;background-color:white;color:#2C3E50;";
    const QString styleErr="border:2px solid #E53935;border-radius:8px;"
                             "padding:8px 12px;background-color:#FFF5F5;color:#2C3E50;";
    inputNom->setStyleSheet(styleOk); inputAdresse->setStyleSheet(styleOk);
    inputSuperficie->setStyleSheet(styleOk);
    bool ok=true; QStringList erreurs;

    QString nom=inputNom->text().trimmed();
    if(nom.isEmpty()){erreurs<<"• Le nom est obligatoire.";inputNom->setStyleSheet(styleErr);ok=false;}
    else if(nom.length()<2){erreurs<<"• Le nom doit contenir ≥ 2 caractères.";inputNom->setStyleSheet(styleErr);ok=false;}
    else if(QRegularExpression("\\d").match(nom).hasMatch()){erreurs<<"• Le nom ne doit pas contenir de chiffres.";inputNom->setStyleSheet(styleErr);ok=false;}

    QString adr=inputAdresse->text().trimmed();
    if(adr.isEmpty()){erreurs<<"• L'adresse est obligatoire.";inputAdresse->setStyleSheet(styleErr);ok=false;}
    else if(adr.length()<5){erreurs<<"• L'adresse doit contenir ≥ 5 caractères.";inputAdresse->setStyleSheet(styleErr);ok=false;}

    if(inputSuperficie->value()<=0.0){erreurs<<"• La superficie doit être > 0.";inputSuperficie->setStyleSheet(styleErr);ok=false;}

    if(!ok) QMessageBox::warning(this,"Erreurs de saisie","Veuillez corriger :\n\n"+erreurs.join("\n"));
    return ok;
}

void ZonePages::ajouterZone()
{
    if(!validerFormulaire()) return;
    if(!validerReglesMetier()) return;
    QString nom=inputNom->text().trimmed();
    QString adr=inputAdresse->text().trimmed();
    double  sup=inputSuperficie->value();
    QString typ=inputTypeZone->currentText();
    QSqlQuery q(QSqlDatabase::database());
    q.prepare("INSERT INTO ZONE(ID_ZONE,NOM,ADRESSE,SUPERFICIE,TYPEZONE) VALUES(:id,:nom,:adr,:sup,:typ)");
    q.bindValue(":id",prochainIdZone()); q.bindValue(":nom",nom);
    q.bindValue(":adr",adr); q.bindValue(":sup",sup); q.bindValue(":typ",typ);
    if(q.exec()){
        QMessageBox::information(this,"Zone ajoutée",
                                 QString("Zone \"%1\" enregistrée.\nType: %2 | Superficie: %3 m²\nClassement: %4")
                                     .arg(nom,typ).arg(sup,0,'f',2).arg(getClassificationZone(sup)));
        showListPage();
    } else QMessageBox::critical(this,"Erreur BD","Insertion impossible :\n"+q.lastError().text());
}

void ZonePages::modifierZone()
{
    if(!validerFormulaire()||currentEditId<0) return;
    if(!validerReglesMetier(currentEditId)) return;
    QString nom=inputNom->text().trimmed();
    QString adr=inputAdresse->text().trimmed();
    double  sup=inputSuperficie->value();
    QString typ=inputTypeZone->currentText();
    QSqlQuery q(QSqlDatabase::database());
    q.prepare("UPDATE ZONE SET NOM=:nom,ADRESSE=:adr,SUPERFICIE=:sup,TYPEZONE=:typ WHERE ID_ZONE=:id");
    q.bindValue(":nom",nom); q.bindValue(":adr",adr);
    q.bindValue(":sup",sup); q.bindValue(":typ",typ); q.bindValue(":id",currentEditId);
    if(q.exec()){
        QMessageBox::information(this,"Zone modifiée",
                                 QString("Zone \"%1\" mise à jour.\nType: %2 | Superficie: %3 m²")
                                     .arg(nom,typ).arg(sup,0,'f',2));
        showListPage();
    } else QMessageBox::critical(this,"Erreur BD","Modification impossible :\n"+q.lastError().text());
}

void ZonePages::supprimerZone()
{
    int row=zoneTable->currentRow();
    if(row<0){QMessageBox::warning(this,"Erreur","Selectionnez une zone."); return;}
    int id=zoneTable->item(row,0)->text().toInt();
    if(QMessageBox::question(this,"Confirmation","Supprimer cette zone ?",
                              QMessageBox::Yes|QMessageBox::No)!=QMessageBox::Yes) return;
    QSqlQuery q(QSqlDatabase::database());
    q.prepare("DELETE FROM ZONE WHERE ID_ZONE=:id"); q.bindValue(":id",id);
    if(q.exec()){QMessageBox::information(this,"Succes","Zone supprimee !"); rafraichirTable();}
    else QMessageBox::critical(this,"Erreur BD","Suppression impossible :\n"+q.lastError().text());
}

// =============================================================================
// RÈGLES MÉTIER
// =============================================================================
double ZonePages::getSuperficieMin(const QString &type){
    if(type=="Résidentielle") return 100.0; if(type=="Commerciale") return 50.0;
    if(type=="Industrielle")  return 500.0; if(type=="Zone Verte")  return 50.0;
    if(type=="Administrative")return 100.0; if(type=="Mixte")       return 100.0;
    return 1.0;
}
double ZonePages::getSuperficieMax(const QString &type){
    if(type=="Résidentielle") return 500000.0; if(type=="Commerciale") return 200000.0;
    if(type=="Industrielle")  return 5000000.0;if(type=="Zone Verte")  return 1000000.0;
    if(type=="Administrative")return 500000.0; if(type=="Mixte")       return 1000000.0;
    return 99999999.0;
}
QString ZonePages::getClassificationZone(double s){
    if(s<1000.0)  return "Petite Zone (< 1 000 m²)";
    if(s<50000.0) return "Zone Moyenne (1 000 – 50 000 m²)";
    return               "Grande Zone (> 50 000 m²)";
}
bool ZonePages::nomExisteDeja(const QString &nom,int excludeId){
    QSqlDatabase db=QSqlDatabase::database(); if(!db.isOpen()) return false;
    QSqlQuery q(db);
    if(excludeId<0) q.prepare("SELECT COUNT(*) FROM ZONE WHERE UPPER(NOM)=UPPER(:nom)");
    else{ q.prepare("SELECT COUNT(*) FROM ZONE WHERE UPPER(NOM)=UPPER(:nom) AND ID_ZONE<>:id");
        q.bindValue(":id",excludeId); }
    q.bindValue(":nom",nom);
    return(q.exec()&&q.next()&&q.value(0).toInt()>0);
}
bool ZonePages::adresseTypeExiste(const QString &adr,const QString &type,int excludeId){
    QSqlDatabase db=QSqlDatabase::database(); if(!db.isOpen()) return false;
    QSqlQuery q(db);
    if(excludeId<0) q.prepare("SELECT COUNT(*) FROM ZONE WHERE UPPER(ADRESSE)=UPPER(:adr) AND TYPEZONE=:typ");
    else{ q.prepare("SELECT COUNT(*) FROM ZONE WHERE UPPER(ADRESSE)=UPPER(:adr) AND TYPEZONE=:typ AND ID_ZONE<>:id");
        q.bindValue(":id",excludeId); }
    q.bindValue(":adr",adr); q.bindValue(":typ",type);
    return(q.exec()&&q.next()&&q.value(0).toInt()>0);
}
bool ZonePages::validerReglesMetier(int excludeId)
{
    QString nom=inputNom->text().trimmed();
    QString adr=inputAdresse->text().trimmed();
    double  sup=inputSuperficie->value();
    QString typ=inputTypeZone->currentText();
    const QString styleErr="border:2px solid #E53935;border-radius:8px;"
                             "padding:8px 12px;background-color:#FFF5F5;color:#2C3E50;";
    double supMin=getSuperficieMin(typ), supMax=getSuperficieMax(typ);
    if(sup<supMin||sup>supMax){
        inputSuperficie->setStyleSheet(styleErr);
        QMessageBox::warning(this,"Règle métier — Superficie",
                             QString("Superficie pour « %1 » : entre %2 m² et %3 m².\nValeur : %4 m²")
                                 .arg(typ).arg(supMin,0,'f',0).arg(supMax,0,'f',0).arg(sup,0,'f',2));
        return false;
    }
    if(nomExisteDeja(nom,excludeId)){
        inputNom->setStyleSheet(styleErr);
        QMessageBox::warning(this,"Nom dupliqué",QString("« %1 » existe déjà.").arg(nom));
        return false;
    }
    if(adresseTypeExiste(adr,typ,excludeId)){
        if(QMessageBox::warning(this,"Adresse existante",
                                 QString("Une zone « %1 » existe à « %2 ».\nContinuer ?").arg(typ,adr),
                                 QMessageBox::Yes|QMessageBox::No)!=QMessageBox::Yes) return false;
    }
    return true;
}

void ZonePages::viderFormulaire(){
    inputNom->clear(); inputAdresse->clear();
    inputSuperficie->setValue(1000.0); inputTypeZone->setCurrentIndex(0);
}
void ZonePages::remplirFormulaire(const Zone &z){
    inputNom->setText(z.nom); inputAdresse->setText(z.adresse);
    inputSuperficie->setValue(z.superficie); inputTypeZone->setCurrentText(z.typeZone);
}

// =============================================================================
// PDF
// =============================================================================
void ZonePages::dessinerEntetePDF(QPainter &p, int &y, double sX, double sY)
{
    QColor colorPrimary(142, 148, 78);   // vert olive du projet
    QColor colorHeaderBg(221, 224, 173); // vert clair

    // Bande titre
    p.setBrush(QBrush(colorPrimary)); p.setPen(Qt::NoPen);
    p.drawRect(QRectF(20*sX, 15*sY, 802*sX, 48*sY));
    p.setPen(Qt::white);
    p.setFont(QFont("Arial", int(15*sY), QFont::Bold));
    p.drawText(QRectF(30*sX, 15*sY, 480*sX, 48*sY),
               Qt::AlignVCenter, "Liste des Zones — Gestion de Zone");
    p.setFont(QFont("Arial", int(7.5*sY)));
    p.drawText(QRectF(510*sX, 15*sY, 308*sX, 24*sY),
               Qt::AlignVCenter | Qt::AlignRight,
               "Exporte le " + QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    y = int(73*sY);

    // En-têtes colonnes
    struct Col { int x; int w; QString lbl; };
    QList<Col> cols = {
        {20,  55,  "ID"},
        {77,  160, "Nom de la zone"},
        {239, 220, "Adresse"},
        {461, 130, "Superficie (m2)"},
        {593, 229, "Type de zone"}
    };
    p.setFont(QFont("Arial", int(8*sY), QFont::Bold));
    for (auto &c : cols) {
        p.setBrush(QBrush(colorHeaderBg));
        p.setPen(QPen(colorPrimary, 0.6));
        p.drawRect(QRectF(c.x*sX, y, c.w*sX, 22*sY));
        p.setPen(colorPrimary);
        p.drawText(QRectF((c.x+4)*sX, y, (c.w-8)*sX, 22*sY), Qt::AlignVCenter, c.lbl);
    }
    y += int(25*sY);
}

void ZonePages::dessinerLignePDF(QPainter &p, int &y, const Zone &z, double sX, double sY, bool grise)
{
    QColor bg = grise ? QColor(245, 246, 230) : Qt::white;
    QColor colorBorder(200, 200, 200);
    QColor colorText(33, 33, 33);

    struct Col { int x; int w; QString val; };
    QList<Col> cols = {
        {20,  55,  QString::number(z.id_zone)},
        {77,  160, z.nom},
        {239, 220, z.adresse},
        {461, 130, QString::number(z.superficie, 'f', 2) + " m2"},
        {593, 229, z.typeZone}
    };

    int rowH = int(18*sY);
    p.setBrush(QBrush(bg)); p.setPen(QPen(colorBorder, 0.3));
    p.drawRect(QRectF(20*sX, y, 802*sX, rowH));

    p.setPen(colorText);
    p.setFont(QFont("Arial", int(7*sY)));
    for (auto &c : cols) {
        // Tronquer proprement selon la largeur
        int maxChars = c.w / 6;
        QString txt = c.val.left(maxChars);
        p.drawText(QRectF((c.x+4)*sX, y, (c.w-8)*sX, rowH), Qt::AlignVCenter, txt);
    }
    y += rowH;
}

void ZonePages::exporterPDF()
{
    QList<Zone> liste;
    for (int row = 0; row < zoneTable->rowCount(); ++row) {
        Zone z;
        z.id_zone    = zoneTable->item(row, 0) ? zoneTable->item(row, 0)->text().toInt() : 0;
        z.nom        = zoneTable->item(row, 1) ? zoneTable->item(row, 1)->text() : "";
        z.adresse    = zoneTable->item(row, 2) ? zoneTable->item(row, 2)->text() : "";
        z.superficie = zoneTable->item(row, 3)
                           ? zoneTable->item(row, 3)->text().remove(" m2").toDouble() : 0.0;
        z.typeZone   = zoneTable->item(row, 4) ? zoneTable->item(row, 4)->text() : "";
        liste << z;
    }
    if (liste.isEmpty()) {
        QMessageBox::information(this, "Info", "Aucune zone a exporter.");
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(
        this, "Exporter en PDF",
        "zones_" + QDateTime::currentDateTime().toString("yyyyMMdd_HHmm"),
        "PDF Files (*.pdf)");
    if (fileName.isEmpty()) return;
    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) fileName += ".pdf";

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    printer.setPageOrientation(QPageLayout::Landscape);
    printer.setPageSize(QPageSize::A4);
    printer.setPageMargins(QMarginsF(10,10,10,10), QPageLayout::Millimeter);

    QPainter p;
    if (!p.begin(&printer)) {
        QMessageBox::warning(this, "Erreur", "Impossible de creer le PDF.");
        return;
    }

    QRectF pageRect = printer.pageRect(QPrinter::DevicePixel);
    double sX = pageRect.width()  / 842.0;
    double sY = pageRect.height() / 595.0;

    int y = 0;
    dessinerEntetePDF(p, y, sX, sY);

    bool grise = false;
    for (const Zone &z : liste) {
        if (y > pageRect.height() - 35*sY) {
            printer.newPage();
            y = 0;
            dessinerEntetePDF(p, y, sX, sY);
            grise = false;
        }
        dessinerLignePDF(p, y, z, sX, sY, grise);
        grise = !grise;
    }

    // Pied de page
    y += int(10*sY);
    QColor colorPrimary(142, 148, 78);
    p.setPen(QPen(colorPrimary, 0.8));
    p.drawLine(QLineF(20*sX, y, 822*sX, y));
    y += int(8*sY);
    p.setFont(QFont("Arial", int(6.5*sY)));
    p.setPen(QColor(33, 33, 33));
    p.drawText(QRectF(20*sX, y, 400*sX, 14*sY), Qt::AlignVCenter,
               QString("Total : %1 zone(s) exportee(s)").arg(liste.size()));
    p.drawText(QRectF(420*sX, y, 402*sX, 14*sY),
               Qt::AlignVCenter | Qt::AlignRight,
               "Systeme de Gestion des Zones — " +
               QDateTime::currentDateTime().toString("dd/MM/yyyy"));
    p.end();
    QMessageBox::information(this, "Succes",
        QString("PDF exporte ! %1 zone(s).").arg(liste.size()));
}
void ZonePages::exporterCSV(){
    if(zoneTable->rowCount()==0){QMessageBox::information(this,"Info","Aucune zone a exporter."); return;}
    QString fileName=QFileDialog::getSaveFileName(this,"Exporter en CSV",
                                                    "zones_"+QDateTime::currentDateTime().toString("yyyyMMdd_HHmm"),"CSV Files (*.csv)");
    if(fileName.isEmpty()) return;
    QFile file(fileName);
    if(!file.open(QIODevice::WriteOnly|QIODevice::Text)){
        QMessageBox::warning(this,"Erreur","Impossible de creer le CSV."); return;}
    QTextStream out(&file);
    out<<"\xEF\xBB\xBF";
    out<<"ID_ZONE,NOM,ADRESSE,SUPERFICIE,TYPEZONE\n";
    for(int row=0;row<zoneTable->rowCount();row++){
        auto esc=[](const QString &s){return QString("\"%1\"").arg(QString(s).replace("\"","\"\""));};
        out<<zoneTable->item(row,0)->text()<<","
            <<esc(zoneTable->item(row,1)->text())<<","
            <<esc(zoneTable->item(row,2)->text())<<","
            <<zoneTable->item(row,3)->text().remove(" m2")<<","
            <<esc(zoneTable->item(row,4)->text())<<"\n";
    }
    file.close();
    QMessageBox::information(this,"Succes",QString("CSV exporte ! %1 ligne(s).").arg(zoneTable->rowCount()));
}

// =============================================================================
// GRAPHIQUES
// =============================================================================
void ZonePages::setupCharts()
{
    if(!statsLeftContainer||!statsRightContainer) return;
    for(QWidget *c:{statsLeftContainer,statsRightContainer}){
        QLayout *l=c->layout();
        if(l){QLayoutItem *item; while((item=l->takeAt(0))){delete item->widget();delete item;} delete l;}
    }
    QMap<QString,int> compteur; QMap<QString,double> totalSup;
    QSqlDatabase db=QSqlDatabase::database();
    if(db.isOpen()){
        QSqlQuery q(db);
        q.prepare("SELECT TYPEZONE,COUNT(*) NB,SUM(SUPERFICIE) TOTAL FROM ZONE GROUP BY TYPEZONE ORDER BY TYPEZONE");
        if(q.exec()) while(q.next()){
                QString t=q.value("TYPEZONE").toString();
                compteur[t]=q.value("NB").toInt();
                totalSup[t]=q.value("TOTAL").toDouble();
            }
    }

    // Camembert
    QVBoxLayout *leftL=new QVBoxLayout(statsLeftContainer); leftL->setContentsMargins(20,20,20,20);
    QLabel *pieTitle=new QLabel("Distribution des Zones par Type");
    pieTitle->setStyleSheet("font-size:13pt;font-weight:bold;color:#2C3E50;background:transparent;");
    pieTitle->setAlignment(Qt::AlignCenter); leftL->addWidget(pieTitle);
    QPieSeries *ps=new QPieSeries();
    for(auto it=compteur.begin();it!=compteur.end();++it) ps->append(it.key(),it.value());
    QList<QColor> colors={QColor("#8e944e"),QColor("#6d7339"),QColor("#05668D"),
                            QColor("#02C39A"),QColor("#F77F00"),QColor("#06AED5")};
    for(int i=0;i<ps->slices().count();i++){
        QPieSlice *sl=ps->slices().at(i);
        sl->setColor(colors[i%colors.size()]); sl->setLabelVisible(true);
        sl->setLabel(sl->label()+QString(" (%1%)").arg(100*sl->percentage(),0,'f',1));
        if(sl->percentage()>0.20){sl->setExploded(true);sl->setExplodeDistanceFactor(0.1);}
    }
    QChart *pieC=new QChart(); pieC->addSeries(ps);
    pieC->legend()->setAlignment(Qt::AlignBottom);
    pieC->setAnimationOptions(QChart::SeriesAnimations);
    QChartView *pieV=new QChartView(pieC);
    pieV->setRenderHint(QPainter::Antialiasing); pieV->setMinimumHeight(400);
    leftL->addWidget(pieV);

    // Barres
    QVBoxLayout *rightL=new QVBoxLayout(statsRightContainer); rightL->setContentsMargins(20,20,20,20);
    QLabel *barTitle=new QLabel("Superficie totale par Type (x100 m2)");
    barTitle->setStyleSheet("font-size:13pt;font-weight:bold;color:#2C3E50;background:transparent;");
    barTitle->setAlignment(Qt::AlignCenter); rightL->addWidget(barTitle);
    QBarSet *supSet=new QBarSet("Superficie (x100 m2)"); supSet->setColor(QColor("#8e944e"));
    QStringList cats;
    for(auto it=totalSup.begin();it!=totalSup.end();++it){cats<<it.key();*supSet<<(it.value()/100.0);}
    QBarSeries *barS=new QBarSeries(); barS->append(supSet);
    QChart *barC=new QChart(); barC->addSeries(barS);
    barC->setAnimationOptions(QChart::SeriesAnimations);
    QBarCategoryAxis *axX=new QBarCategoryAxis(); axX->append(cats);
    barC->addAxis(axX,Qt::AlignBottom); barS->attachAxis(axX);
    QValueAxis *axY=new QValueAxis(); axY->setTitleText("x100 m2");
    barC->addAxis(axY,Qt::AlignLeft); barS->attachAxis(axY);
    barC->legend()->setAlignment(Qt::AlignTop);
    QChartView *barV=new QChartView(barC);
    barV->setRenderHint(QPainter::Antialiasing); barV->setMinimumHeight(400);
    rightL->addWidget(barV);
}
