#include "calculator.hpp"
#include "project.hpp"
#include "signal.hpp"
#include <QtTest>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace backend = showcase::backend;

class BackendTest : public QObject {
  Q_OBJECT
private slots:
  void additionRejectsInvalidNumbers() {
    const backend::Calculator calculator;
    QCOMPARE(calculator.add(2, 3), 5.0);
    QCOMPARE(calculator.add(-2.5, 0.5), -2.0);
    QVERIFY_EXCEPTION_THROWN(calculator.add(std::numeric_limits<double>::infinity(), 1), std::invalid_argument);
    QVERIFY_EXCEPTION_THROWN(calculator.add(std::numeric_limits<double>::max(), std::numeric_limits<double>::max()),
                             std::overflow_error);
  }

  void greetingIncludesNameAndMode() {
    QCOMPARE(backend::greeting("Alex", "Compact"), std::string("Hello, Alex · Compact"));
  }

  void chartPresets() {
    const auto reference = backend::referenceCurve();
    const auto comparison = backend::comparisonCurve();
    QCOMPARE(reference.size(), std::size_t(500));
    QCOMPARE(comparison.size(), reference.size());
    for (std::size_t index = 0; index < reference.size(); ++index) {
      const double time = 10.0 * index / (reference.size() - 1);
      QCOMPARE(reference[index].x, time);
      QCOMPARE(comparison[index].x, time);
      QCOMPARE(reference[index].y, backend::sample(time, 1.0, 0.5).y);
      QCOMPARE(comparison[index].y, backend::sample(time, 0.65, 0.75).y);
    }
  }

  void reproducibleSignalAndWorkerCalculation() {
    const auto points = backend::curve(1, 0.5, 1001);
    QCOMPARE(points.size(), std::size_t(1001));
    QCOMPARE(points.front().x, 0.0);
    QCOMPARE(points.back().x, 10.0);
    QVERIFY(std::abs(backend::sample(0.5).y - 1) < 1e-12);
    QVERIFY(std::abs(backend::meanSquare({}, 10000) - 0.5) < 1e-9);
    std::stop_source stopped;
    stopped.request_stop();
    QCOMPARE(backend::meanSquare(stopped.get_token()), 0.0);
    QVERIFY_EXCEPTION_THROWN(backend::meanSquare({}, 0), std::invalid_argument);
  }
};
QTEST_APPLESS_MAIN(BackendTest)
#include "tst_Backend.moc"
