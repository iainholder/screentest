#include "surface.h"

#include <LayerShellQt/Window>
#include <QGuiApplication>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QScreen>

Surface::Surface(QScreen *screen) {
    setScreen(screen);
    setGeometry(screen->geometry());

    // A layer surface rather than a fullscreen window, so it also covers the
    // bar and stays put across workspace switches.
    if (QGuiApplication::platformName().startsWith("wayland")) {
        auto *layer = LayerShellQt::Window::get(this);
        layer->setScope("screentest");
        layer->setLayer(LayerShellQt::Window::LayerOverlay);
        layer->setAnchors(LayerShellQt::Window::Anchors(
            LayerShellQt::Window::AnchorTop | LayerShellQt::Window::AnchorBottom |
            LayerShellQt::Window::AnchorLeft | LayerShellQt::Window::AnchorRight));
        // -1 ignores other surfaces' reserved space, otherwise the bar's strip
        // would stay uncovered.
        layer->setExclusiveZone(-1);
        layer->setKeyboardInteractivity(LayerShellQt::Window::KeyboardInteractivityExclusive);
        layer->setScreen(screen);
    }

    // The cursor would hide the very pixel under it, so it goes away when idle.
    m_cursorTimer.setSingleShot(true);
    m_cursorTimer.setInterval(2000);
    connect(&m_cursorTimer, &QTimer::timeout, this, [this] { setCursor(Qt::BlankCursor); });
}

void Surface::setColor(const QColor &color) {
    m_color = color;
    update();
}

void Surface::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.fillRect(event->rect(), m_color);
}

void Surface::mouseMoveEvent(QMouseEvent *) {
    unsetCursor();
    m_cursorTimer.start();
}

void Surface::mousePressEvent(QMouseEvent *event) {
    unsetCursor();
    m_cursorTimer.start();
    if (event->button() == Qt::RightButton)
        emit contextMenuRequested(event->globalPosition().toPoint());
}

void Surface::keyPressEvent(QKeyEvent *event) {
    emit keyPressed(event->key());
}

void Surface::showEvent(QShowEvent *event) {
    QRasterWindow::showEvent(event);
    m_cursorTimer.start();
}
