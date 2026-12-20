#pragma once

#include <QAction>
#include <QActionGroup>
#include <QColor>
#include <QList>
#include <QMenu>
#include <QObject>
#include <QSystemTrayIcon>

class QScreen;
class Surface;

// Owns the current color, one surface per monitor, and the tray icon.
class Controller : public QObject {
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "dev.screentest.Screentest")

public:
    explicit Controller(QObject *parent = nullptr);
    ~Controller() override;

    QColor color() const { return m_color; }
    bool isShowing() const { return m_showing; }
    const QList<Surface *> &surfaces() const { return m_surfaces; }

    void setColor(const QColor &color);
    void setShowing(bool showing);

public slots:
    // A second launch calls this on the running instance, so launching always
    // does what it promises: the whole screen turns red.
    Q_SCRIPTABLE void Launch();

private:
    void addColor(const QString &text, const QColor &color, int key);
    void addScreen(QScreen *screen);
    void removeScreen(QScreen *screen);
    void showMenu(Surface *surface, const QPoint &position);
    void handleKey(int key);

    QColor m_color;
    bool m_showing = false;
    QList<Surface *> m_surfaces;
    QActionGroup m_colors;
    QAction *m_toggle;
    QAction *m_quit;
    // Separate menus over the same actions: the tray's is exported over D-Bus
    // and drawn by the bar, which leaves it unable to pop up on a surface.
    QMenu m_trayMenu;
    QMenu m_surfaceMenu;
    QSystemTrayIcon m_tray;
};
