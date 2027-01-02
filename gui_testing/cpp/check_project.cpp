#include <QGuiApplication>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTimer>

namespace {
QQuickItem *findItem(QQuickItem *root, const char *property, const QString &value) {
  if (root->property(property).toString() == value)
    return root;
  for (auto *child : root->childItems())
    if (auto *found = findItem(child, property, value))
      return found;
  return nullptr;
}

// Linked only into the startup test. Check the rendered project before the
// settings test inspects the INI file, which can retain unused layout keys.
void checkProject() {
  for (auto *window : QGuiApplication::allWindows()) {
    auto *view = qobject_cast<QQuickWindow *>(window);
    if (!view || view->objectName() != "engineWindow")
      continue;
    auto *root = view->contentItem();
    for (const auto path : {"charts/@static", "workspace/@layoutRow/@split"}) {
      auto *panel = findItem(root, "layoutPath", path);
      if (!panel || !panel->property("collapsed").toBool()) {
        qCritical() << "Panel did not restore its collapsed state:" << path;
        return QCoreApplication::exit(1);
      }
    }

    auto *start = findItem(root, "text", "Start stream");
    auto *stop = findItem(root, "text", "Stop stream");
    auto *clear = findItem(root, "text", "Clear plot");
    auto *plot = findItem(root, "title", "Live generated signal");
    if (!plot || !start || !stop || !clear || !QMetaObject::invokeMethod(start, "click")) {
      qCritical() << "Missing live plot or stream controls";
      return QCoreApplication::exit(1);
    }
    auto *poll = new QTimer(plot);
    QObject::connect(poll, &QTimer::timeout, plot, [plot, stop, clear, clearing = false]() mutable {
      const auto count = plot->property("sampleCount").toInt();
      const bool running = plot->property("active").toBool();
      if (clearing) {
        if (!running && count == 0)
          QCoreApplication::quit();
      } else if (running && count >= 2) {
        clearing = true;
        if (!QMetaObject::invokeMethod(stop, "click") || !QMetaObject::invokeMethod(clear, "click"))
          QCoreApplication::exit(1);
      }
    });
    poll->start(30);
    QTimer::singleShot(5000, plot, [plot] {
      qCritical() << "Live plot did not start, stop and clear. Active:" << plot->property("active")
                  << "Samples:" << plot->property("sampleCount");
      QCoreApplication::exit(1);
    });
    return;
  }
  qCritical() << "Missing showcase window";
  QCoreApplication::exit(1);
}

void scheduleCheck() {
  if (QCoreApplication::arguments().contains("--verify-restored-project"))
    QTimer::singleShot(0, qApp, checkProject);
}
} // namespace

Q_COREAPP_STARTUP_FUNCTION(scheduleCheck)
