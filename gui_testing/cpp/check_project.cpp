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
    auto *trace = findItem(root, "objectName", "liveValueStroke");
    if (!trace || !start || !QMetaObject::invokeMethod(start, "click")) {
      qCritical() << "Missing live plot or Start stream button";
      return QCoreApplication::exit(1);
    }
    auto *poll = new QTimer(trace);
    QObject::connect(poll, &QTimer::timeout, trace, [trace] {
      if (trace->property("sampleCount").toInt() >= 2)
        QCoreApplication::quit();
    });
    poll->start(30);
    QTimer::singleShot(5000, view, [] {
      qCritical() << "The live plot received no usable samples";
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
