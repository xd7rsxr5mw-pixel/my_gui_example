#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QProcess>
#include <QSettings>
#include <QTemporaryDir>
#include <QtTest>

class ShowcaseSettingsTest : public QObject {
  Q_OBJECT
private slots:
  void existingProjectSurvivesGuiRefactoring() {
    QTemporaryDir root(QDir::current().filePath("showcase-XXXXXX"));
    QVERIFY(root.isValid());
    const auto file = root.filePath("app.ini");
    {
      QSettings previous(file, QSettings::IniFormat);
      previous.setValue("Values/name", "Saved project");
      previous.setValue("Values/choice", "Detailed");
      previous.setValue("Values/notes", "First line\nSecond line");
      previous.setValue("Values/first", 7.5);
      previous.setValue("Values/details", false);
      previous.setValue("Models/chosen", QByteArray(R"([{"id":"prior","title":"Saved card","copies":4}])"));
      previous.sync();
      QCOMPARE(previous.status(), QSettings::NoError);
    }

    QProcess app;
    app.start(MYGUI_SHOWCASE_EXECUTABLE, {"--data-root", root.path(), "--quit-after", "500"});
    QVERIFY2(app.waitForFinished(15000), qPrintable(app.errorString()));
    QCOMPARE(app.exitStatus(), QProcess::NormalExit);
    QVERIFY2(app.exitCode() == 0, app.readAllStandardError().constData());

    // Both the previous values and the missing defaults must have been saved on exit.
    const QSettings saved(file, QSettings::IniFormat);
    QCOMPARE(saved.value("Values/name").toString(), "Saved project");
    QCOMPARE(saved.value("Values/choice").toString(), "Detailed");
    QCOMPARE(saved.value("Values/notes").toString(), "First line\nSecond line");
    QCOMPARE(saved.value("Values/first").toDouble(), 7.5);
    QCOMPARE(saved.value("Values/second").toDouble(), 3.0);
    QCOMPARE(saved.value("Values/details", true).toBool(), false);
    QVERIFY(!saved.contains("Values/sum"));
    const auto chosen = QJsonDocument::fromJson(saved.value("Models/chosen").toByteArray()).array();
    QCOMPARE(chosen.size(), 1);
    QCOMPARE(chosen.at(0)["id"].toString(), "prior");
    QCOMPARE(chosen.at(0)["copies"].toInt(), 4);
    const auto catalogue = QJsonDocument::fromJson(saved.value("Models/catalogue").toByteArray()).array();
    QCOMPARE(catalogue.size(), 3);
  }
};

QTEST_GUILESS_MAIN(ShowcaseSettingsTest)
#include "tst_Settings.moc"
