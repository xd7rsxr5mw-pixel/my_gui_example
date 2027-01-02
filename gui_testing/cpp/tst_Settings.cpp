#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QSettings>
#include <QTemporaryDir>
#include <QtTest>

class ShowcaseSettingsTest : public QObject {
  Q_OBJECT

  static QStringList keysInGroup(QSettings &settings, const QString &group) {
    settings.beginGroup(group);
    auto keys = settings.allKeys();
    settings.endGroup();
    keys.sort();
    return keys;
  }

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
      previous.setValue("Models/chosen", QByteArray(R"([{
        "id":"prior","title":"Saved card","copies":4,"descriptorValue":"High",
        "fields":[{"id":"duration","kind":"number","value":17.5},{"id":"label","kind":"text","value":"Legacy"}]
      }])"));
      previous.setValue("Layout/data", QByteArray(R"({
        "explorer/categoryRatios":[0.2,0.3,0.5],
        "panel/charts/@static/collapsed":true,
        "panel/workspace/@layoutRow/@split/collapsed":true
      })"));
      previous.sync();
      QCOMPARE(previous.status(), QSettings::NoError);
    }

    QProcess app;
    app.setProcessChannelMode(QProcess::ForwardedChannels);
    app.start(MYGUI_SHOWCASE_EXECUTABLE, {"--data-root", root.path(), "--verify-restored-project"});
    QVERIFY2(app.waitForFinished(15000), qPrintable(app.errorString()));
    QCOMPARE(app.exitStatus(), QProcess::NormalExit);
    QCOMPARE(app.exitCode(), 0);

    // Both the previous values and the missing defaults must have been saved on exit.
    QSettings saved(file, QSettings::IniFormat);
    QCOMPARE(keysInGroup(saved, "Values"), QStringList({"choice", "details", "first", "name", "notes", "second"}));
    QCOMPARE(keysInGroup(saved, "Models"), QStringList({"catalogue", "chosen"}));
    QCOMPARE(saved.value("Values/name").toString(), "Saved project");
    QCOMPARE(saved.value("Values/choice").toString(), "Detailed");
    QCOMPARE(saved.value("Values/notes").toString(), "First line\nSecond line");
    QCOMPARE(saved.value("Values/first").toDouble(), 7.5);
    QCOMPARE(saved.value("Values/second").toDouble(), 3.0);
    QCOMPARE(saved.value("Values/details", true).toBool(), false);
    const auto chosen = QJsonDocument::fromJson(saved.value("Models/chosen").toByteArray()).array();
    QCOMPARE(chosen.size(), 1);
    QCOMPARE(chosen.at(0)["id"].toString(), "prior");
    QCOMPARE(chosen.at(0)["title"].toString(), "Saved card");
    QCOMPARE(chosen.at(0)["copies"].toInt(), 4);
    QCOMPARE(chosen.at(0)["descriptorValue"].toString(), "High");
    const auto fields = chosen.at(0)["fields"].toArray();
    QCOMPARE(fields.size(), 2);
    QCOMPARE(fields.at(0)["value"].toDouble(), 17.5);
    QCOMPARE(fields.at(1)["value"].toString(), "Legacy");
    const auto catalogue = QJsonDocument::fromJson(saved.value("Models/catalogue").toByteArray()).array();
    QCOMPARE(catalogue.size(), 3);
    const auto layout = QJsonDocument::fromJson(saved.value("Layout/data").toByteArray()).object();
    QVERIFY(layout.value("panel/charts/@static/collapsed").toBool());
    QVERIFY(layout.value("panel/workspace/@layoutRow/@split/collapsed").toBool());
    const auto ratios = layout.value("explorer/categoryRatios").toArray();
    QCOMPARE(ratios.size(), 3);
    QCOMPARE(ratios.at(0)["id"].toString(), "projects");
    QCOMPARE(ratios.at(1)["id"].toString(), "datasets");
    QCOMPARE(ratios.at(2)["id"].toString(), "items");
    QCOMPARE(ratios.at(0)["ratio"].toDouble(), 0.2);
    QCOMPARE(ratios.at(1)["ratio"].toDouble(), 0.3);
    QCOMPARE(ratios.at(2)["ratio"].toDouble(), 0.5);
  }
};

QTEST_GUILESS_MAIN(ShowcaseSettingsTest)
#include "tst_Settings.moc"
