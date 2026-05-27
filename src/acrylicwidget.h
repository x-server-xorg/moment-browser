#pragma once
#include <QWidget>
#include <QColor>
#include <QPixmap>

class AcrylicWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AcrylicWidget(QWidget *parent = nullptr);

    void setTintColor(const QColor &color);
    void setTintOpacity(qreal opacity);
    void setBlurRadius(int radius);
    void refresh();

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    QPixmap m_blurred;
    QColor m_tintColor{255, 255, 255};
    qreal m_tintOpacity = 0.55;
    int m_blurRadius = 24;
    bool m_updating = false;
};
