#include "bindings/bindings.hpp"
#include <QtTest>
#include <cmath>
#include <limits>
#include <stdexcept>

class BindingTest : public QObject {
  Q_OBJECT

private slots:
  void calculatorReadsCurrentInputsWhenClicked() {
    gui::Application app;
    const showcase::Bindings bind(app);
    const auto add = bind.add();
    QCOMPARE(bind.sum.get(), 0.0);
    add.execute();
    QCOMPARE(bind.sum.get(), 5.0);

    bind.first.set(-2.5);
    bind.second.set(4.0);
    QCOMPARE(bind.sum.get(), 5.0);
    add.execute();
    QCOMPARE(bind.sum.get(), 1.5);

    bind.first.set(std::numeric_limits<double>::max());
    bind.second.set(std::numeric_limits<double>::max());
    QVERIFY_EXCEPTION_THROWN(add.execute(), std::overflow_error);
    QCOMPARE(bind.sum.get(), 1.5);
  }

  void callbackRetainsHandlesAfterBindingsGoOutOfScope() {
    gui::Application app;
    gui::Action add;
    gui::Value<double> first, sum;
    {
      const showcase::Bindings bind(app);
      first = bind.first;
      sum = bind.sum;
      add = bind.add();
    }
    first.set(10.0);
    add.execute();
    QCOMPARE(sum.get(), 13.0);
  }

  void sharedProjectValuesStayLocalToTheApplication() {
    gui::Application first;
    gui::Application second;
    const showcase::Bindings project(first);
    const showcase::Bindings other(second);
    const auto update = project.updateMessage();
    auto editorName = project.name;
    editorName.set("Alex");
    project.choice.set("Compact");
    QCOMPARE(project.message.get(), std::string("Ready to explore"));
    update.execute();
    QCOMPARE(project.message.get(), std::string("Hello, Alex · Compact"));
    QCOMPARE(other.name.get(), std::string("My project"));
    QCOMPARE(other.message.get(), std::string("Ready to explore"));
  }

  void createdItemsUseTheSameFieldsAsTheCatalogue() {
    gui::Application app;
    const showcase::Bindings bind(app);
    const auto create = bind.createItem();
    QCOMPARE(bind.catalogue.size(), 3u);
    create.execute();
    const auto records = bind.catalogue.records();
    QCOMPARE(records.size(), 4u);
    const auto &created = records.back();
    QVERIFY(!created.id.empty());
    QVERIFY(created.descriptorLabel.empty());
    QCOMPARE(created.descriptorValue, std::string("Normal"));
    QCOMPARE(created.fields.size(), 1u);
    QVERIFY(created.fields.front().label.empty());
    QCOMPARE(created.fields.front().id, std::string("duration"));
    QCOMPARE(std::get<double>(created.fields.front().value), 7.0);
    QVERIFY(bind.chosen.records().front().fixed);
    QCOMPARE(bind.chosen.records().back().copies, 3);
  }

  void chartsPublishSamplesAndBackgroundResults() {
    gui::Application app;
    const showcase::Bindings bind(app);
    QVERIFY(bind.reference.size() > 0);
    QCOMPARE(bind.reference.size(), bind.comparison.size());
    QCOMPARE(bind.live.size(), 0u);
    const auto start = bind.startStream();
    const auto stop = bind.stopStream();
    start.execute();
    QTRY_VERIFY(bind.live.size() > 0);
    stop.execute();
    const auto clear = bind.clearPlot();
    QVERIFY(bind.live.size() > 0);
    clear.execute();
    QCOMPARE(bind.live.size(), 0u);
    const auto calculate = bind.calculateMeanSquare();
    QCOMPARE(bind.meanSquare.get(), 0.0);
    calculate.execute();
    QTRY_VERIFY_WITH_TIMEOUT(std::abs(bind.meanSquare.get() - 0.5) < 1e-8, 5000);
    QCOMPARE(bind.live.size(), 0u);
  }
};

QTEST_GUILESS_MAIN(BindingTest)
#include "tst_Bindings.moc"
