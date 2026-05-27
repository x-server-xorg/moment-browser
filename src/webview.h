#pragma once
#include <QWebEngineView>

class WebView : public QWebEngineView
{
    Q_OBJECT
public:
    explicit WebView(QWidget *parent = nullptr);

signals:
    void urlChanged(const QUrl &url);
    void titleChanged(const QString &title);
    void loadProgress(int progress);
    void newWindowRequested(WebView *view);

protected:
    QWebEngineView *createWindow(QWebEnginePage::WebWindowType type) override;
};
