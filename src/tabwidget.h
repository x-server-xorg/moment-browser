#pragma once
#include <QTabWidget>
#include "tabbar.h"

class TabWidget : public QTabWidget
{
    Q_OBJECT
public:
    explicit TabWidget(QWidget *parent = nullptr)
        : QTabWidget(parent)
    {
        auto *bar = new TabBar;
        setTabBar(bar);
        setDocumentMode(true);
        connect(bar, &TabBar::newTabRequested, this, &TabWidget::newTabRequested);
    }

signals:
    void newTabRequested();
};
