#include "tabbar.h"

TabBar::TabBar(QWidget *parent)
    : QTabBar(parent)
{
    setTabsClosable(true);
    setMovable(true);
    setExpanding(false);
    setUsesScrollButtons(true);
    setMouseTracking(true);
}

QRect TabBar::plusRectForWidth(int w) const
{
    int side = 28;
    int x = w - side - 4;
    int y = (height() - side) / 2;
    return QRect(x, y, side, side);
}

void TabBar::paintEvent(QPaintEvent *event)
{
    QTabBar::paintEvent(event);

    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    m_plusRect = plusRectForWidth(width());

    QColor iconColor = palette().windowText().color();
    if (m_plusHovered) {
        QColor bg = iconColor;
        bg.setAlpha(10);
        p.setPen(Qt::NoPen);
        p.setBrush(bg);
        p.drawRoundedRect(m_plusRect.adjusted(1, 1, -1, -1), 4, 4);
    }

    QPen pen(iconColor, 2);
    pen.setCapStyle(Qt::RoundCap);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);
    int cx = m_plusRect.center().x();
    int cy = m_plusRect.center().y();
    int len = 12;
    p.drawLine(cx - len / 2, cy, cx + len / 2, cy);
    p.drawLine(cx, cy - len / 2, cx, cy + len / 2);
}

void TabBar::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && m_plusRect.contains(event->position().toPoint())) {
        emit newTabRequested();
        return;
    }
    QTabBar::mousePressEvent(event);
}

void TabBar::mouseMoveEvent(QMouseEvent *event)
{
    bool was = m_plusHovered;
    m_plusHovered = m_plusRect.contains(event->position().toPoint());
    if (was != m_plusHovered)
        update(m_plusRect);
    QTabBar::mouseMoveEvent(event);
}

void TabBar::leaveEvent(QEvent *event)
{
    m_plusHovered = false;
    update(m_plusRect);
    QTabBar::leaveEvent(event);
}

QSize TabBar::sizeHint() const
{
    QSize s = QTabBar::sizeHint();
    s.setWidth(s.width() + 36);
    return s;
}
