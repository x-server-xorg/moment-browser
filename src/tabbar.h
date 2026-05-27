#pragma once
#include <QTabBar>
#include <QPainter>
#include <QMouseEvent>

class TabBar : public QTabBar
{
    Q_OBJECT
public:
    explicit TabBar(QWidget *parent = nullptr);

signals:
    void newTabRequested();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;
    QSize sizeHint() const override;

private:
    QRect plusRectForWidth(int w) const;
    QRect m_plusRect;
    bool m_plusHovered = false;
};
