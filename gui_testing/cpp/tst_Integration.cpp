#include "backend/backend.hpp"
#include <QTest>
#include <cmath>
#include <limits>
#include <mygui/integration/application_services.hpp>
#include <stdexcept>

namespace {
// Use the same registration as app.run without opening a window or loading user data.
struct Session {
  gui::Application app;
  QObject owner;
  showcase::Backend *backend = nullptr;

  Session() {
    gui::qt::start(app, owner, [this](gui::Application &screen) { backend = &screen.backend<showcase::Backend>(); });
  }
};
} // namespace

class IntegrationTest : public QObject {
  Q_OBJECT

private slots:
  void calculatorSamplesInputsOnClick() {
    Session session;
    auto &saved = session.backend->saved;
    const auto &sum = session.backend->calculator.sum;
    QCOMPARE(sum.get(), 0.0);
    sum();
    QCOMPARE(sum.get(), 5.0);

    saved.first.set(-2.5);
    saved.second.set(4.0);
    QCOMPARE(sum.get(), 5.0);
    sum();
    QCOMPARE(sum.get(), 1.5);

    saved.first.set(std::numeric_limits<double>::max());
    saved.second.set(std::numeric_limits<double>::max());
    QVERIFY_THROWS_EXCEPTION(std::overflow_error, sum());
    QCOMPARE(sum.get(), 1.5);
  }

  void callbacksStopWhenTheirSessionCloses() {
    Session session;
    const auto create = session.backend->project.createItem;
    const auto items = session.backend->saved.catalogue;
    create();
    QCOMPARE(items.size(), 4u);
    // Releasing the owner disconnects the handles even if a caller kept a copy.
    const auto retained = [] {
      Session temporary;
      return temporary.backend->project.createItem;
    }();
    QVERIFY(!retained.enabled());
    retained();
    QVERIFY(create.enabled());
  }

  void projectValuesStayLocalToTheApplication() {
    Session session, other;
    auto &backend = *session.backend;
    backend.saved.name.set("Alex");
    backend.saved.choice.set("Compact");
    QCOMPARE(backend.project.message.get(), std::string("Ready to explore"));
    backend.project.updateMessage();
    QCOMPARE(backend.project.message.get(), std::string("Hello, Alex · Compact"));
    QCOMPARE(other.backend->saved.name.get(), std::string("My project"));
    QCOMPARE(other.backend->project.message.get(), std::string("Ready to explore"));
  }

  void catalogueAndGroupedCards() {
    Session session;
    auto &backend = *session.backend;
    QCOMPARE(backend.saved.catalogue.size(), 3u);
    backend.project.createItem();
    const auto records = backend.saved.catalogue.records();
    QCOMPARE(records.size(), 4u);
    const auto &created = records.back();
    QVERIFY(!created.id.empty());
    QCOMPARE(created.display.descriptorValue, std::string("Normal"));
    QCOMPARE(created.fields.size(), 1u);
    QCOMPARE(created.fields.front().id, std::string("duration"));
    QCOMPARE(std::get<double>(created.fields.front().value), 7.0);
    const auto chosen = backend.saved.chosen.records();
    QVERIFY(chosen.front().fixed);
    QCOMPARE(chosen.back().copies, 3);
    QCOMPARE(chosen.back().fields.back().id, std::string("label"));
  }

  void chartsPublishSamplesAndBackgroundResults() {
    Session session;
    auto &charts = session.backend->charts;
    QVERIFY(charts.reference.size() > 0);
    QCOMPARE(charts.reference.size(), charts.comparison.size());

    int batches = 0, resets = 0;
    auto unsubscribe = charts.samples.subscribe([&](const std::vector<showcase::backend::Sample> &batch) {
      if (!batch.empty())
        ++batches;
    });
    auto disconnectReset = charts.cleared.subscribe([&] { ++resets; });
    QVERIFY(charts.start.enabled() && !charts.stop.enabled());
    charts.start();
    QTRY_VERIFY(batches > 0);
    QVERIFY(charts.running.get() && !charts.start.enabled() && charts.stop.enabled());
    charts.stop();
    QVERIFY(!charts.running.get());
    charts.clear();
    QCOMPARE(resets, 2);
    unsubscribe();
    disconnectReset();

    QCOMPARE(charts.meanSquare.get(), 0.0);
    charts.meanSquare();
    QVERIFY(!charts.meanSquare.enabled());
    QTRY_VERIFY_WITH_TIMEOUT(charts.meanSquare.enabled(), 5000);
    QVERIFY(std::abs(charts.meanSquare.get() - 0.5) < 1e-8);
  }
};

QTEST_GUILESS_MAIN(IntegrationTest)
#include "tst_Integration.moc"
