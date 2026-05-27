#pragma once
#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QIcon>
#include <QColor>
#include "tabwidget.h"
#include "acrylicwidget.h"

class WebView;
class ThemeManager;
class DownloadManager;
class HistoryManager;
class BookmarkManager;
class QProgressBar;
class QListWidget;

class BrowserWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit BrowserWindow(QWidget *parent = nullptr);
    ~BrowserWindow();

private slots:
    void onNewTab();
    void onCloseTab(int index);
    void onTabChanged(int index);
    void onUrlChanged(const QUrl &url);
    void onTitleChanged(const QString &title);
    void onLoadProgress(int progress);
    void onNavigate();
    void onToggleTheme();
    void onShowHistory();
    void onToggleBookmark();
    void onShowBookmarks();
    void onMenu();

private:
    void setupUI();
    void setupConnections();
    WebView* currentWebView();
    WebView* createWebView();
    void updateUrlBar(const QUrl &url);
    void updateBookmarkButton();
    void updateIcons();
    QIcon coloredIcon(const QString &path, const QColor &color);
    void positionProgressBar();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

    TabWidget *m_tabWidget;
    QLineEdit *m_urlBar;
    QPushButton *m_backBtn;
    QPushButton *m_forwardBtn;
    QPushButton *m_refreshBtn;
    QPushButton *m_homeBtn;
    QPushButton *m_bookmarkBtn;
    QPushButton *m_themeBtn;
    QPushButton *m_menuBtn;
    QProgressBar *m_progressBar;

    ThemeManager *m_themeManager;
    DownloadManager *m_downloadManager;
    HistoryManager *m_historyManager;
    BookmarkManager *m_bookmarkManager;
    AcrylicWidget *m_navBacking = nullptr;

    bool m_isDarkTheme = false;
    bool m_downloadConnected = false;
};
