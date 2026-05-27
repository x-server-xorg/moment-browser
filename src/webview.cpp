#include "webview.h"
#include <QWebEnginePage>

WebView::WebView(QWidget *parent)
    : QWebEngineView(parent)
{
    connect(this, &QWebEngineView::urlChanged, this, &WebView::urlChanged);
    connect(this, &QWebEngineView::titleChanged, this, &WebView::titleChanged);
    connect(this, &QWebEngineView::loadProgress, this, &WebView::loadProgress);
}

QWebEngineView* WebView::createWindow(QWebEnginePage::WebWindowType type)
{
    Q_UNUSED(type)
    auto *view = new WebView;
    emit view->urlChanged(QUrl("about:blank"));
    emit newWindowRequested(view);
    return view;
}
