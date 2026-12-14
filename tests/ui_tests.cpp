#include "game_window.h"
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QtTest>

class TravelUiTests : public QObject {
    Q_OBJECT
private slots:
    void travelAndBacktrack() {
        GameWindow window;
        window.show();
        auto* destination = window.findChild<QComboBox*>("destinations");
        auto* travel = window.findChild<QPushButton*>("travel");
        auto* back = window.findChild<QPushButton*>("backtrack");
        auto* current = window.findChild<QLabel*>("currentTown");
        auto* path = window.findChild<QLabel*>("plannedRoute");
        auto* history = window.findChild<QLabel*>("travelHistory");
        QVERIFY(destination && travel && back && current && path && history);
        QCOMPARE(current->text(), QString("Spokane"));
        QVERIFY(!back->isEnabled());
        destination->setCurrentIndex(11);
        QCOMPARE(path->text(), QString::fromUtf8("Spokane → Oakesdale → Pullman"));
        QTest::mouseClick(travel, Qt::LeftButton);
        QCOMPARE(current->text(), QString("Pullman"));
        QCOMPARE(history->text(), QString("Oakesdale\nSpokane"));
        QVERIFY(!travel->isEnabled());
        QVERIFY(back->isEnabled());
        QTest::mouseClick(back, Qt::LeftButton);
        QCOMPARE(current->text(), QString("Oakesdale"));
        QCOMPARE(destination->currentIndex(), 11);
        QTest::mouseClick(back, Qt::LeftButton);
        QCOMPARE(current->text(), QString("Spokane"));
        QVERIFY(!back->isEnabled());
        destination->setCurrentIndex(0);
        QVERIFY(!travel->isEnabled());
    }

    void clickingMapAndResizing() {
        GameWindow window;
        window.resize(900, 600);
        window.show();
        QCoreApplication::processEvents();
        auto* map = window.findChild<RoadMap*>("roadMap");
        auto* destination = window.findChild<QComboBox*>("destinations");
        QVERIFY(map && destination);
        QPoint pullman(qRound(22 + .81*(map->width()-44)), qRound(10 + .81*(map->height()-30)));
        QTest::mouseClick(map, Qt::LeftButton, Qt::NoModifier, pullman);
        QCOMPARE(destination->currentIndex(), 11);
        // Background clicks must preserve the selected town.
        QTest::mouseClick(map, Qt::LeftButton, Qt::NoModifier, QPoint(1,1));
        QCOMPARE(destination->currentIndex(), 11);
        QVERIFY(!window.grab().isNull());
        QVERIFY(window.findChild<QPushButton*>("travel")->isVisible());
    }

    void everyDestination_data() {
        QTest::addColumn<int>("town");
        for (int town = 0; town < PreviewModel::townCount; ++town)
            QTest::newRow(locToString(town).c_str()) << town;
    }

    void everyDestination() {
        QFETCH(int, town);
        GameWindow window;
        window.show();
        auto* destination = window.findChild<QComboBox*>("destinations");
        auto* travel = window.findChild<QPushButton*>("travel");
        auto* back = window.findChild<QPushButton*>("backtrack");
        auto* current = window.findChild<QLabel*>("currentTown");
        destination->setCurrentIndex(town);
        if (town != 0) QTest::mouseClick(travel, Qt::LeftButton);
        QCOMPARE(current->text(), QString::fromStdString(locToString(town)).replace('-', ' '));
        int steps = 0;
        while (back->isEnabled() && steps++ < PreviewModel::townCount)
            QTest::mouseClick(back, Qt::LeftButton);
        QCOMPARE(current->text(), QString("Spokane"));
        QVERIFY(!back->isEnabled());
    }
};

QTEST_MAIN(TravelUiTests)
#include "ui_tests.moc"
