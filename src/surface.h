#pragma once

#include <QColor>
#include <QPoint>
#include <QRasterWindow>
#include <QTimer>

// One solid-color surface covering a whole monitor, above the bar and
// notifications, with no window decoration or gaps.
class Surface : public QRasterWindow {
    Q_OBJECT

public:
    explicit Surface(QScreen *screen);

    QColor color() const { return m_color; }
    void setColor(const QColor &color);

signals:
    void contextMenuRequested(const QPoint &globalPosition);
    void keyPressed(int key);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void showEvent(QShowEvent *event) override;

private:
    QColor m_color = Qt::black;
    QTimer m_cursorTimer;
};
