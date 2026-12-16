#include <LayerShellQt/Window>
#include <QElapsedTimer>
#include <QGuiApplication>
#include <QHash>
#include <QLockFile>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QRasterWindow>
#include <QScreen>
#include <QTimer>
#include <cmath>
#include <random>
#include <utility>

struct Scene {
  QPainterPath mark;
  struct Shard {
    QPolygonF shape;
    double x, y, k;
  };
  QVector<Shard> shards;
  struct Star {
    double x, y, k, p;
  };
  QVector<Star> stars;
  Scene() {
    mark.addPolygon({{-50, -50}, {50, -50}, {50, 50},  {10, 50},  {10, 44},
                     {44, 44},   {44, -44}, {3, -44},  {3, -30},  {-30, -30},
                     {-30, -3},  {-44, -3}, {-44, 44}, {-3, 44},  {-3, 36},
                     {-36, 36},  {-36, 5},  {-30, 5},  {-30, 30}, {30, 30},
                     {30, -30},  {22, -30}, {22, -36}, {36, -36}, {36, 36},
                     {3, 36},    {3, 50},   {-50, 50}});
    mark.closeSubpath();
    mark.addPolygon(
        {{-44, -44}, {-44, -9}, {-36, -9}, {-36, -36}, {-3, -36}, {-3, -44}});
    mark.closeSubpath();
    std::minstd_rand0 rng(485);
    auto r = [&] { return double(rng()) / 2147483647; };
    for (int i = 0; i < 650; i++)
      stars.append({r(), r(), r(), r() * 6.28});
    for (int y = -50; y < 50; y += 10)
      for (int x = -50; x < 50; x += 10) {
        QPointF mid(x + r() * 10, y + r() * 10);
        QPolygonF box(QRectF(x, y, 10, 10));
        for (int j = 0; j < 4; j++)
          shards.append({{box[j], box[j + 1], mid}, mid.x(), mid.y(), r()});
      }
  }
  void draw(QImage &frame, double t) {
    QPainter p(&frame);
    p.setRenderHint(QPainter::Antialiasing);
    double w = frame.width(), h = frame.height(), s = std::min(w, h);
    double X = w / 2 + (w * .5 - s * .22) * .43 * sin(.093 * t),
           Y = h * .49 + .08 * s * sin(.141 * t);
    p.fillRect(frame.rect(), QColor("#020503"));
    auto glow = [&](double x, double y, double radius, QColor color) {
      QRadialGradient g(x, y, radius);
      g.setColorAt(0, color);
      color.setAlpha(0);
      g.setColorAt(1, color);
      p.fillRect(QRectF(x - radius, y - radius, 2 * radius, 2 * radius), g);
    };
    p.setCompositionMode(QPainter::CompositionMode_Plus);
    glow(X, Y, s * .56, QColor("#073315"));
    double cycle = fmod(t + 13, 19);
    double pulse = cycle < 1.6 ? pow(sin(cycle * 1.9634954), 2) : 0;
    for (auto a : stars) {
      double x = w * fmod(a.x + .003 * t * a.k, 1.),
             y = h * a.y + s * .023 * sin(t * .3 + a.p);
      double d = hypot(x - X, y - Y) / s;
      double size = s * .002 * a.k + .45;
      p.setOpacity((.36 + .3 * sin(a.p + t * a.k)) * a.k +
                   .32 * pulse * exp(-80 * pow(d - .2, 2)));
      p.fillRect(QRectF(x, y, size, size), QColor("#87ff98"));
    }
    QLinearGradient fade(0, 0, w, 0);
    fade.setColorAt(0, QColor("#226932"));
    fade.setColorAt(.5, QColor("#53ff68"));
    fade.setColorAt(1, QColor("#226932"));
    p.setPen(QPen(fade, std::max(.65, s / 1300)));
    for (int side : {-1, 1})
      for (int i = 0; i < 62; i++) {
        double f = i / 61.;
        p.setOpacity(.025 + .12 * pow(1 - f, 4));
        QPolygonF line;
        for (int j = 0; j <= 240; j++) {
          double x = w * j / 240, u = (x - X) / s;
          line << QPointF(
              x, Y + s * (.125 +
                          side * (.155 * sin(4 * u + t * .23 + side + f * 1.5) +
                                  .08 * cos(6 * u - t * .17 + f) + f * .24)));
        }
        p.drawPolyline(line);
      }
    p.setOpacity(1);
    p.setCompositionMode(QPainter::CompositionMode_SourceOver);
    glow(X, Y, s * .32, QColor("#010603"));
    p.translate(X, Y);
    p.scale(s * .0025, s * .0025);
    p.setCompositionMode(QPainter::CompositionMode_Plus);
    for (int j = 16; j > 0; j--) {
      p.setPen(QPen(QColor(43, 238, 69, 3 + (16 - j) / 3), j * 1.9,
                    Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
      p.drawPath(mark);
    }
    p.setCompositionMode(QPainter::CompositionMode_SourceOver);
    p.fillPath(mark, QColor("#0e642e"));
    p.save();
    p.setClipPath(mark);
    p.setPen(Qt::NoPen);
    for (const auto &a : shards) {
      double light =
          .5 + .5 * cos(.068 * a.x + .041 * a.y - t * .68 + a.k * .91);
      p.setBrush(QColor::fromHslF((142 - light * 22) / 360, .69,
                                  .10 + .22 * a.k + pow(light, 3) * .44));
      p.drawPolygon(a.shape);
    }
    p.restore();
    p.setPen(QPen(QColor("#a7ff9a"), .34));
    p.drawPath(mark);
    p.setCompositionMode(QPainter::CompositionMode_Plus);
    for (auto pt : QPolygonF{{-47, -47}, {33, 33}, {47, -47}, {-33, 33}}) {
      p.save();
      p.translate(pt);
      p.setOpacity(
          pow(.5 + .5 * cos(t * .86 + pt.x() * .08 + pt.y() * .033), 5));
      glow(0, 0, 22, QColor("#39ff53"));
      glow(0, 0, 5, QColor("#edffcf"));
      p.scale(1, .038);
      glow(0, 0, 47, QColor("#caffb0"));
      p.restore();
    }
    // A brief discharge travels from the open corner into the dust.
    if (pulse > 0) {
      if (int((t + 13) / 19) % 2)
        p.rotate(180);
      p.translate(10, 47);
      QPolygonF arc{{0, 0}};
      for (int j = 1; j <= 48; j++) {
        double f = j / 48.;
        arc << QPointF(68 * f, 26 * f + 4 * sin(12 * f) +
                                   2 * sin(j * 23.1 + t * 6) +
                                   sin(j * 4.1 + t * 9));
      }
      p.setOpacity(pulse);
      glow(0, 0, 28, QColor("#52ed75"));
      for (int j : {6, 3, 1}) {
        p.setPen(QPen(j == 1 ? QColor("#bcffbe") : QColor(46, 255, 75, 95 / j),
                      .46 * j));
        p.drawPolyline(arc);
      }
    }
  }
};
class Saver : public QRasterWindow {
  Scene &scene;
  QImage frame;
  const qint64 &elapsed;

public:
  Saver(QScreen *output, Scene &scene, const qint64 &elapsed)
      : scene(scene), elapsed(elapsed) {
    setScreen(output);
    setCursor(Qt::BlankCursor);
    using Layer = LayerShellQt::Window;
    auto layer = Layer::get(this);
    layer->setScreen(output);
    layer->setScope("resonance");
    layer->setLayer(Layer::LayerOverlay);
    layer->setAnchors(Layer::Anchors(Layer::AnchorTop) | Layer::AnchorBottom |
                      Layer::AnchorLeft | Layer::AnchorRight);
    layer->setDesiredSize(QSize(0, 0));
    layer->setExclusiveZone(-1);
    layer->setKeyboardInteractivity(Layer::KeyboardInteractivityExclusive);
    resize(output->size());
  }
  void paintEvent(QPaintEvent *) override {
    if (size().isEmpty())
      return;
    QSize target = size() * devicePixelRatio();
    if (target.width() > 1920 || target.height() > 1920)
      target.scale(1920, 1920, Qt::KeepAspectRatio);
    if (frame.size() != target)
      frame = QImage(target, QImage::Format_RGB32);
    scene.draw(frame, elapsed / 1000.);
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.drawImage(QRect(QPoint(), size()), frame);
  }
  bool event(QEvent *e) override {
    switch (e->type()) {
    case QEvent::KeyPress:
    case QEvent::MouseButtonPress:
    case QEvent::Wheel:
    case QEvent::TouchBegin:
      QCoreApplication::quit();
      return true;
    case QEvent::MouseMove:
      if (elapsed > 350)
        QCoreApplication::quit();
      break;
    default:
      break;
    }
    return QRasterWindow::event(e);
  }
};
int main(int argc, char **argv) {
  QGuiApplication app(argc, argv);
  if (argc == 3 && QString(argv[1]) == "--test") {
    Scene scene;
    QImage img(1280, 720, QImage::Format_RGB32);
    scene.draw(img, QString(argv[2]).toDouble());
    return img.save("frame.png") ? 0 : 1;
  }
  if (app.platformName() != "wayland" || app.screens().isEmpty())
    return 2;
  QLockFile lock(qEnvironmentVariable("XDG_RUNTIME_DIR") + "/resonance.lock");
  if (!lock.tryLock())
    return 0;
  app.setQuitOnLastWindowClosed(false);
  Scene scene;
  QElapsedTimer clock;
  clock.start();
  qint64 elapsed = 0;
  QHash<QScreen *, Saver *> windows;
  QObject session;
  auto add = [&](QScreen *output) {
    if (windows.contains(output))
      return;
    auto *window = new Saver(output, scene, elapsed);
    windows.insert(output, window);
    window->show();
  };
  QObject::connect(&app, &QGuiApplication::screenAdded, &session, add);
  QObject::connect(&app, &QGuiApplication::screenRemoved, &session,
                   [&](QScreen *output) {
                     // Destroy before Qt moves the surface to another screen.
                     delete windows.take(output);
                     if (windows.isEmpty())
                       app.quit();
                   });
  // Compositors can transfer keyboard focus between our own layers.
  QTimer lostFocus;
  lostFocus.setSingleShot(true);
  QObject::connect(&lostFocus, &QTimer::timeout, &app, [&] {
    if (!app.focusWindow())
      app.quit();
  });
  QObject::connect(&app, &QGuiApplication::focusWindowChanged, &lostFocus,
                   [&](QWindow *focused) {
                     if (focused)
                       lostFocus.stop();
                     else
                       lostFocus.start(250);
                   });
  for (auto *output : app.screens())
    add(output);

  QTimer tick;
  QObject::connect(&tick, &QTimer::timeout, &app, [&] {
    elapsed = clock.elapsed();
    for (auto *window : std::as_const(windows))
      if (window->isExposed())
        window->update();
  });
  tick.start(42);
  int result = app.exec();
  qDeleteAll(windows);
  return result;
}
