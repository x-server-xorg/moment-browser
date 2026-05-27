#include "acrylicwidget.h"
#include <QPainter>
#include <QResizeEvent>
#include <QTimer>

AcrylicWidget::AcrylicWidget(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_TranslucentBackground);
}

void AcrylicWidget::setTintColor(const QColor &color)
{
    m_tintColor = color;
    update();
}

void AcrylicWidget::setTintOpacity(qreal opacity)
{
    m_tintOpacity = opacity;
    update();
}

void AcrylicWidget::setBlurRadius(int radius)
{
    m_blurRadius = qMax(2, radius);
}

void AcrylicWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    QTimer::singleShot(50, this, &AcrylicWidget::refresh);
}

static QImage fastBlur(const QImage &source, int radius)
{
    if (source.isNull()) return {};
    int s = qMax(1, radius / 6);
    return source.scaled(source.width() / s, source.height() / s, Qt::KeepAspectRatio, Qt::SmoothTransformation)
                .scaled(source.width(), source.height(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

void AcrylicWidget::refresh()
{
    if (m_updating || width() < 1 || height() < 1) return;
    m_updating = true;

    QWidget *pw = parentWidget();
    if (!pw) { m_updating = false; return; }

    QPixmap cap = pw->grab(QRect(pos(), size()));
    if (!cap.isNull()) {
        QImage img = fastBlur(cap.toImage(), m_blurRadius);
        m_blurred = QPixmap::fromImage(img);
    }

    m_updating = false;
    update();
}

void AcrylicWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform);

    if (!m_blurred.isNull())
        p.drawPixmap(0, 0, m_blurred);

    QColor tint = m_tintColor;
    tint.setAlphaF(m_tintOpacity);
    p.fillRect(rect(), tint);

    QColor hl = m_tintColor.lighter(170);
    hl.setAlphaF(0.15);
    p.fillRect(QRect(0, 0, width(), 1), hl);

    QColor sh = m_tintColor.darker(130);
    sh.setAlphaF(0.25);
    p.fillRect(QRect(0, height() - 1, width(), 1), sh);
}
