// rinse — fills the screen with a solid color, for spotting dead pixels and
// seeing the smudges while cleaning. Lives in the system tray.

#include <QApplication>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusReply>

#include "controller.h"

static const char *kService = "dev.rinse.Rinse";

int main(int argc, char *argv[]) {
    // QSystemTrayIcon and its menu are widgets, so this is a QApplication.
    QApplication app(argc, argv);
    app.setApplicationName("rinse");
    app.setApplicationVersion("0.1.0");
    app.setDesktopFileName("rinse");
    // Hiding the color closes the only windows; the app stays in the tray.
    app.setQuitOnLastWindowClosed(false);

    QDBusConnection bus = QDBusConnection::sessionBus();
    if (bus.isConnected() && !bus.registerService(kService)) {
        QDBusInterface running(kService, "/", kService, bus);
        const QDBusMessage reply = running.call("Launch");
        if (reply.type() == QDBusMessage::ErrorMessage) {
            qCritical("rinse: already running, but it did not respond: %s", qPrintable(reply.errorMessage()));
            return 1;
        }
        return 0;
    }

    Controller controller;
    bus.registerObject("/", &controller, QDBusConnection::ExportScriptableSlots);

    return app.exec();
}
