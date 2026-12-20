#include <QApplication>
#include <QSignalSpy>
#include <QtTest>

#include "controller.h"
#include "surface.h"

class ScreentestTests : public QObject {
    Q_OBJECT

private slots:
    void init() { QApplication::setQuitOnLastWindowClosed(false); }

    void startsRedOnEveryScreen() {
        Controller controller;
        QCOMPARE(controller.color(), QColor(255, 0, 0));
        QVERIFY(controller.isShowing());
        QCOMPARE(controller.surfaces().size(), QGuiApplication::screens().size());
        for (Surface *surface : controller.surfaces()) {
            QVERIFY(surface->isVisible());
            QCOMPARE(surface->color(), QColor(255, 0, 0));
        }
    }

    void keysPickColors_data() {
        QTest::addColumn<int>("key");
        QTest::addColumn<QColor>("color");
        QTest::newRow("red") << int(Qt::Key_R) << QColor(255, 0, 0);
        QTest::newRow("blue") << int(Qt::Key_B) << QColor(0, 0, 255);
        QTest::newRow("green") << int(Qt::Key_G) << QColor(0, 255, 0);
        QTest::newRow("white") << int(Qt::Key_W) << QColor(255, 255, 255);
    }

    void keysPickColors() {
        QFETCH(int, key);
        QFETCH(QColor, color);
        Controller controller;
        controller.setColor(QColor(1, 2, 3));
        emit controller.surfaces().first()->keyPressed(key);
        QCOMPARE(controller.color(), color);
        QCOMPARE(controller.surfaces().first()->color(), color);
    }

    void escapeHidesAndColorShowsAgain() {
        Controller controller;
        Surface *surface = controller.surfaces().first();
        emit surface->keyPressed(Qt::Key_Escape);
        QVERIFY(!controller.isShowing());
        QVERIFY(!surface->isVisible());
        emit surface->keyPressed(Qt::Key_G);
        QVERIFY(controller.isShowing());
        QVERIFY(surface->isVisible());
        QCOMPARE(surface->color(), QColor(0, 255, 0));
    }

    void launchTurnsHiddenScreenRed() {
        Controller controller;
        controller.setColor(QColor(0, 0, 255));
        controller.setShowing(false);
        controller.Launch();
        QVERIFY(controller.isShowing());
        QCOMPARE(controller.color(), QColor(255, 0, 0));
    }
};

QTEST_MAIN(ScreentestTests)
#include "screentest_tests.moc"
