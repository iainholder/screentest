#include "controller.h"

#include <QApplication>
#include <QCursor>
#include <QPainter>
#include <QScreen>
#include <QWindow>
#include <algorithm>

#include "surface.h"

// The four test colors at full intensity, painted in the icon's quadrants.
static QIcon makeIcon() {
    QPixmap pixmap(64, 64);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.fillRect(0, 0, 32, 32, QColor(255, 0, 0));
    painter.fillRect(32, 0, 32, 32, QColor(0, 255, 0));
    painter.fillRect(0, 32, 32, 32, QColor(0, 0, 255));
    painter.fillRect(32, 32, 32, 32, QColor(255, 255, 255));
    return QIcon(pixmap);
}

Controller::Controller(QObject *parent) : QObject(parent), m_colors(this) {
    addColor(tr("Red"), QColor(255, 0, 0), Qt::Key_R);
    addColor(tr("Blue"), QColor(0, 0, 255), Qt::Key_B);
    addColor(tr("Green"), QColor(0, 255, 0), Qt::Key_G);
    addColor(tr("White"), QColor(255, 255, 255), Qt::Key_W);

    m_toggle = new QAction(this);
    connect(m_toggle, &QAction::triggered, this, [this] { setShowing(!m_showing); });
    m_quit = new QAction(tr("Quit"), this);
    m_quit->setShortcut(Qt::Key_Q);
    m_quit->setShortcutContext(Qt::WidgetShortcut);
    connect(m_quit, &QAction::triggered, qApp, &QApplication::quit);

    for (QMenu *menu : {&m_trayMenu, &m_surfaceMenu}) {
        menu->addActions(m_colors.actions());
        menu->addSeparator();
        menu->addAction(m_toggle);
        menu->addAction(m_quit);
    }

    const QIcon icon = makeIcon();
    qApp->setWindowIcon(icon);
    m_tray.setIcon(icon);
    m_tray.setToolTip(tr("Screentest"));
    m_tray.setContextMenu(&m_trayMenu);
    connect(&m_tray, &QSystemTrayIcon::activated, this, [this](QSystemTrayIcon::ActivationReason reason) {
        if (reason == QSystemTrayIcon::Trigger)
            setShowing(!m_showing);
    });
    if (!QSystemTrayIcon::isSystemTrayAvailable())
        qWarning("screentest: no system tray found; right-click the color for the menu");
    m_tray.show();

    for (QScreen *screen : QGuiApplication::screens())
        addScreen(screen);
    connect(qApp, &QGuiApplication::screenAdded, this, &Controller::addScreen);
    connect(qApp, &QGuiApplication::screenRemoved, this, &Controller::removeScreen);

    Launch();
}

Controller::~Controller() {
    qDeleteAll(m_surfaces);
}

void Controller::addColor(const QString &text, const QColor &color, int key) {
    auto *action = new QAction(text, this);
    action->setCheckable(true);
    action->setData(color);
    // Shown in the menu only; the surface handles the key itself, so the
    // shortcut must not also fire application-wide.
    action->setShortcut(key);
    action->setShortcutContext(Qt::WidgetShortcut);
    m_colors.addAction(action);
    connect(action, &QAction::triggered, this, [this, color] { setColor(color); });
}

void Controller::addScreen(QScreen *screen) {
    auto *surface = new Surface(screen);
    surface->setColor(m_color);
    connect(surface, &Surface::keyPressed, this, &Controller::handleKey);
    connect(surface, &Surface::contextMenuRequested, this,
            [this, surface](const QPoint &position) { showMenu(surface, position); });
    m_surfaces.append(surface);
    if (m_showing)
        surface->show();
}

void Controller::removeScreen(QScreen *screen) {
    for (Surface *surface : m_surfaces) {
        if (surface->screen() == screen) {
            m_surfaces.removeOne(surface);
            delete surface;
            return;
        }
    }
}

void Controller::Launch() {
    setColor(QColor(255, 0, 0));
}

void Controller::setColor(const QColor &color) {
    m_color = color;
    for (Surface *surface : m_surfaces)
        surface->setColor(color);
    for (QAction *action : m_colors.actions())
        action->setChecked(action->data().value<QColor>() == color);
    setShowing(true);
}

void Controller::setShowing(bool showing) {
    m_showing = showing;
    m_toggle->setText(showing ? tr("Hide") : tr("Show"));
    m_toggle->setShortcut(showing ? Qt::Key_Escape : QKeySequence());
    m_toggle->setShortcutContext(Qt::WidgetShortcut);
    for (Surface *surface : m_surfaces)
        surface->setVisible(showing);
}

void Controller::showMenu(Surface *surface, const QPoint &position) {
    // Wayland popups need a parent surface, and a widget menu has none of its
    // own; without this the compositor has nothing to anchor it to.
    m_surfaceMenu.winId();
    m_surfaceMenu.windowHandle()->setTransientParent(surface);
    m_surfaceMenu.popup(position);
}

void Controller::handleKey(int key) {
    if (key == Qt::Key_Escape) {
        setShowing(false);
    } else if (key == Qt::Key_Q) {
        qApp->quit();
    } else if (key == Qt::Key_Menu) {
        for (Surface *surface : m_surfaces)
            if (surface->isActive())
                showMenu(surface, QCursor::pos());
    } else {
        const auto actions = m_colors.actions();
        const auto match = std::find_if(actions.begin(), actions.end(),
                                        [key](QAction *action) { return action->shortcut() == QKeySequence(key); });
        if (match != actions.end())
            (*match)->trigger();
    }
}
