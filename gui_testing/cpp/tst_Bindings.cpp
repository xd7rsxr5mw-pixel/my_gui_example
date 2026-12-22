#include "bindings/bindings.hpp"
#include <QtTest>
#include <cmath>
#include <limits>
#include <stdexcept>

class BindingTest : public QObject {
  Q_OBJECT
private slots:
  void calculatorReadsCurrentInputsWhenClicked() {
    gui::Application app("showcase-test", "Test");
    const auto calculator = showcase::bindings(app).calculator;
    calculator.add();
    QCOMPARE(calculator.sum.get(), 5.0);

    calculator.first.set(-2.5);
    calculator.second.set(4.0);
    QCOMPARE(calculator.sum.get(), 5.0);
    calculator.add();
    QCOMPARE(calculator.sum.get(), 1.5);

    calculator.first.set(std::numeric_limits<double>::max());
    calculator.second.set(std::numeric_limits<double>::max());
    QVERIFY_EXCEPTION_THROWN(calculator.add(), std::overflow_error);
    QCOMPARE(calculator.sum.get(), 1.5);
  }

  void sharedProjectValuesStayLocalToTheApplication() {
    gui::Application first("first-test", "First");
    gui::Application second("second-test", "Second");
    const auto project = showcase::bindings(first).project;
    const auto other = showcase::bindings(second).project;
    auto editorName = project.name;
    editorName.set("Alex");
    project.mode.set("Compact");
    project.greet();
    QCOMPARE(project.message.get(), std::string("Hello, Alex · Compact"));
    QCOMPARE(other.name.get(), std::string("My project"));
    QCOMPARE(other.message.get(), std::string("Ready to explore"));
  }

  void catalogueActionsUseTheCurrentSelection() {
    gui::Application app("list-test", "Test");
    const auto lists = showcase::bindings(app).lists;
    const auto initial = lists.chosen.size();
    lists.create();
    QCOMPARE(lists.catalogue.size(), 4u);
    lists.catalogue.select("beta");
    lists.transfer();
    QCOMPARE(lists.chosen.size(), initial + 1);
    const auto added = lists.chosen.records().back();
    QCOMPARE(added.title, std::string("Beta item"));
    QVERIFY(added.id != "beta");
    lists.chosen.select(added.id);
    lists.duplicate();
    QCOMPARE(lists.chosen.size(), initial + 2);
    const auto copy = lists.chosen.records().back();
    QVERIFY(copy.id != added.id);
    QCOMPARE(lists.chosen.selectedIds(), std::vector<std::string>{added.id});
    lists.remove();
    QCOMPARE(lists.chosen.size(), initial + 1);
    QCOMPARE(lists.chosen.records().back().id, copy.id);
    QCOMPARE(lists.catalogue.size(), 4u);
    QVERIFY(lists.chosen.records().front().fixed);
  }

  void chartsPublishSamplesAndBackgroundResults() {
    gui::Application app("chart-test", "Test");
    auto reference = app.series("reference");
    auto comparison = app.series("comparison");
    auto live = app.series("live");
    const auto charts = showcase::bindCharts(app, reference, comparison, live);
    QVERIFY(reference.size() > 0);
    QCOMPARE(reference.size(), comparison.size());
    live.append({0.0, 1.0});
    charts.clear();
    QCOMPARE(live.size(), 0u);
    charts.calculate();
    QTRY_VERIFY_WITH_TIMEOUT(std::abs(charts.meanSquare.get() - 0.5) < 1e-8, 5000);
  }
};

QTEST_GUILESS_MAIN(BindingTest)
#include "tst_Bindings.moc"
