#include "browserwindow.h"
#include "webview.h"
#include "thememanager.h"
#include "downloadmanager.h"
#include "historymanager.h"
#include "bookmarkmanager.h"
#include "acrylicwidget.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QWebEnginePage>
#include <QWebEngineProfile>
#include <QWebEngineDownloadRequest>
#include <QWebEngineHistory>
#include <QProgressBar>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QListWidget>
#include <QLabel>
#include <QShortcut>
#include <QKeySequence>
#include <QApplication>
#include <QFileInfo>
#include <QDesktopServices>
#include <QDir>
#include <QStandardPaths>
#include <QStatusBar>
#include <QPixmap>
#include <QPainter>
#include <QTemporaryFile>

BrowserWindow::BrowserWindow(QWidget *parent)
    : QMainWindow(parent)
{
    m_themeManager = new ThemeManager(this);
    m_downloadManager = new DownloadManager(this);
    m_historyManager = new HistoryManager(this);
    m_bookmarkManager = new BookmarkManager(this);

    setupUI();
    setupConnections();

    onNewTab();
}

BrowserWindow::~BrowserWindow() {}

void BrowserWindow::setupUI()
{
    setWindowTitle("Moment");
    setMinimumSize(800, 600);

    auto *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    auto *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Acrylic nav bar
    m_navBacking = new AcrylicWidget;
    m_navBacking->setBlurRadius(20);

    auto *navLayout = new QHBoxLayout(m_navBacking);
    navLayout->setContentsMargins(10, 0, 10, 0);
    navLayout->setSpacing(4);
    m_navBacking->setFixedHeight(44);

    m_backBtn = new QPushButton;
    m_forwardBtn = new QPushButton;
    m_refreshBtn = new QPushButton;
    m_homeBtn = new QPushButton;
    m_bookmarkBtn = new QPushButton;
    m_themeBtn = new QPushButton("\u263E");
    m_menuBtn = new QPushButton("\u2630");

    m_backBtn->setToolTip("Back");
    m_forwardBtn->setToolTip("Forward");
    m_refreshBtn->setToolTip("Refresh");
    m_homeBtn->setToolTip("Home");
    m_bookmarkBtn->setToolTip("Bookmark (Ctrl+D)");
    m_themeBtn->setToolTip("Toggle theme");
    m_menuBtn->setToolTip("Menu");

    m_urlBar = new QLineEdit;
    m_urlBar->setPlaceholderText("Search or enter URL");
    m_urlBar->setClearButtonEnabled(true);

    for (auto *btn : {m_backBtn, m_forwardBtn, m_refreshBtn, m_homeBtn, m_bookmarkBtn, m_themeBtn, m_menuBtn}) {
        btn->setFixedSize(30, 30);
        btn->setCursor(Qt::PointingHandCursor);
    }

    navLayout->addWidget(m_backBtn);
    navLayout->addWidget(m_forwardBtn);
    navLayout->addWidget(m_refreshBtn);
    navLayout->addWidget(m_homeBtn);
    navLayout->addWidget(m_urlBar, 1);
    navLayout->addWidget(m_bookmarkBtn);
    navLayout->addWidget(m_themeBtn);
    navLayout->addWidget(m_menuBtn);

    // Progress bar — inside nav backing at bottom
    m_progressBar = new QProgressBar(m_navBacking);
    m_progressBar->setMaximumHeight(2);
    m_progressBar->setTextVisible(false);
    m_progressBar->hide();

    // Tab widget fills the rest
    m_tabWidget = new TabWidget;
    connect(static_cast<TabWidget*>(m_tabWidget), &TabWidget::newTabRequested, this, &BrowserWindow::onNewTab);

    mainLayout->addWidget(m_navBacking);
    mainLayout->addWidget(m_tabWidget, 1);

    m_navBacking->installEventFilter(this);

    statusBar()->showMessage("Ready");

    m_themeManager->applyLightTheme();
    if (m_navBacking) {
        m_navBacking->setTintColor(QColor(0xF5, 0xF5, 0xF5));
        m_navBacking->setTintOpacity(0.55);
    }
    updateIcons();
}

void BrowserWindow::positionProgressBar()
{
    auto *ac = findChild<AcrylicWidget*>();
    if (ac && m_progressBar) {
        m_progressBar->setGeometry(0, ac->height() - 2, ac->width(), 2);
    }
}

bool BrowserWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::Resize) {
        if (qobject_cast<AcrylicWidget*>(obj)) {
            positionProgressBar();
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

void BrowserWindow::setupConnections()
{
    connect(m_backBtn, &QPushButton::clicked, this, [this]() {
        if (auto *wv = currentWebView()) wv->back();
    });
    connect(m_forwardBtn, &QPushButton::clicked, this, [this]() {
        if (auto *wv = currentWebView()) wv->forward();
    });
    connect(m_refreshBtn, &QPushButton::clicked, this, [this]() {
        if (auto *wv = currentWebView()) wv->reload();
    });
    connect(m_homeBtn, &QPushButton::clicked, this, [this]() {
        if (auto *wv = currentWebView()) wv->setUrl(QUrl("https://www.google.com"));
    });
    connect(m_urlBar, &QLineEdit::returnPressed, this, &BrowserWindow::onNavigate);
    connect(m_themeBtn, &QPushButton::clicked, this, &BrowserWindow::onToggleTheme);
    connect(m_bookmarkBtn, &QPushButton::clicked, this, &BrowserWindow::onToggleBookmark);
    connect(m_menuBtn, &QPushButton::clicked, this, &BrowserWindow::onMenu);
    connect(m_tabWidget, &QTabWidget::currentChanged, this, &BrowserWindow::onTabChanged);
    connect(m_tabWidget, &QTabWidget::tabCloseRequested, this, &BrowserWindow::onCloseTab);

    connect(m_bookmarkManager, &BookmarkManager::bookmarksChanged, this, [this]() {
        updateBookmarkButton();
    });

    new QShortcut(QKeySequence("Ctrl+T"), this, SLOT(onNewTab()));
    new QShortcut(QKeySequence("Ctrl+W"), this, [this]() {
        onCloseTab(m_tabWidget->currentIndex());
    });
    new QShortcut(QKeySequence("Ctrl+L"), this, [this]() {
        m_urlBar->selectAll();
        m_urlBar->setFocus();
    });
    new QShortcut(QKeySequence("Ctrl+H"), this, SLOT(onShowHistory()));
    new QShortcut(QKeySequence("Ctrl+D"), this, SLOT(onToggleBookmark()));
    new QShortcut(QKeySequence("Ctrl+Shift+O"), this, SLOT(onShowBookmarks()));
    new QShortcut(QKeySequence("F5"), this, [this]() {
        if (auto *wv = currentWebView()) wv->reload();
    });
}

WebView* BrowserWindow::currentWebView()
{
    return qobject_cast<WebView*>(m_tabWidget->currentWidget());
}

WebView* BrowserWindow::createWebView()
{
    auto *wv = new WebView;
    connect(wv, &WebView::urlChanged, this, &BrowserWindow::onUrlChanged);
    connect(wv, &WebView::titleChanged, this, &BrowserWindow::onTitleChanged);
    connect(wv, &WebView::loadProgress, this, &BrowserWindow::onLoadProgress);
    connect(wv, &WebView::newWindowRequested, this, [this](WebView *newView) {
        int idx = m_tabWidget->addTab(newView, "New Tab");
        m_tabWidget->setCurrentIndex(idx);
    });
    if (!m_downloadConnected) {
        m_downloadConnected = true;
        connect(QWebEngineProfile::defaultProfile(), &QWebEngineProfile::downloadRequested, this,
            [this](QWebEngineDownloadRequest *download) {
                QString dir = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
                QString fileName = download->downloadFileName();
                if (fileName.isEmpty())
                    fileName = "download";
                download->setDownloadDirectory(dir);
                download->setDownloadFileName(fileName);
                download->accept();
                QString path = dir + "/" + fileName;
                m_downloadManager->addDownload(download->url(), path);
                statusBar()->showMessage("Downloading: " + fileName, 5000);

                connect(download, &QWebEngineDownloadRequest::receivedBytesChanged, this,
                    [this, path, download]() {
                        m_downloadManager->updateProgress(path, download->receivedBytes(), download->totalBytes());
                    });
                connect(download, &QWebEngineDownloadRequest::isFinishedChanged, this,
                    [this, path, download]() {
                        if (download->isFinished()) {
                            m_downloadManager->finishDownload(path, download->state() == QWebEngineDownloadRequest::DownloadCompleted);
                            statusBar()->showMessage("Download finished: " + QFileInfo(path).fileName(), 5000);
                        }
                    });
            });
    }
    return wv;
}

void BrowserWindow::onNewTab()
{
    auto *wv = createWebView();
    int idx = m_tabWidget->addTab(wv, "New Tab");
    m_tabWidget->setCurrentIndex(idx);
    wv->setUrl(QUrl("about:blank"));
    m_urlBar->clear();
    m_urlBar->setFocus();
}

void BrowserWindow::onCloseTab(int index)
{
    if (m_tabWidget->count() <= 1) {
        close();
        return;
    }
    auto *wv = qobject_cast<WebView*>(m_tabWidget->widget(index));
    m_tabWidget->removeTab(index);
    if (wv) {
        wv->deleteLater();
    }
}

void BrowserWindow::onTabChanged(int index)
{
    if (index < 0) return;
    auto *wv = currentWebView();
    if (!wv) return;
    updateUrlBar(wv->url());
    setWindowTitle(wv->title().isEmpty() ? "Moment" : wv->title() + " - Moment");
    m_tabWidget->setTabText(index, wv->title().isEmpty() ? "New Tab" : wv->title());
    updateBookmarkButton();

    m_backBtn->setEnabled(wv->history()->canGoBack());
    m_forwardBtn->setEnabled(wv->history()->canGoForward());
}

void BrowserWindow::onUrlChanged(const QUrl &url)
{
    if (sender() != currentWebView()) return;
    updateUrlBar(url);
    updateBookmarkButton();
}

void BrowserWindow::onTitleChanged(const QString &title)
{
    if (sender() != currentWebView()) return;
    int idx = m_tabWidget->currentIndex();
    if (idx >= 0) {
        QString tabTitle = title.isEmpty() ? "New Tab" : title;
        m_tabWidget->setTabText(idx, tabTitle);
        setWindowTitle(tabTitle + " - Moment");
    }
}

void BrowserWindow::onLoadProgress(int progress)
{
    if (sender() != currentWebView()) return;
    if (progress > 0 && progress < 100) {
        m_progressBar->setValue(progress);
        m_progressBar->show();
    } else {
        m_progressBar->hide();
    }
}

void BrowserWindow::onNavigate()
{
    QString text = m_urlBar->text().trimmed();
    if (text.isEmpty()) return;

    QUrl url;
    if (text.contains(".") && !text.contains(" "))
        url = QUrl::fromUserInput(text);
    else
        url = QUrl("https://www.google.com/search?q=" + text);

    if (auto *wv = currentWebView()) {
        wv->setUrl(url);
        m_historyManager->addEntry(url, text);
    }
}

void BrowserWindow::updateUrlBar(const QUrl &url)
{
    m_urlBar->setText(url.toString());
    m_urlBar->setCursorPosition(0);
}

void BrowserWindow::updateBookmarkButton()
{
    auto *wv = currentWebView();
    if (!wv) return;
    bool marked = m_bookmarkManager->isBookmarked(wv->url());
    QColor c = marked ? QColor(0x00, 0x78, 0xD4) : (m_isDarkTheme ? QColor(0x99, 0x99, 0x99) : QColor(0x61, 0x61, 0x61));
    m_bookmarkBtn->setIcon(coloredIcon(":/icons/bookmark", c));
}

void BrowserWindow::updateIcons()
{
    QColor c = m_isDarkTheme ? QColor(0xCC, 0xCC, 0xCC) : QColor(0x61, 0x61, 0x61);
    m_backBtn->setIcon(coloredIcon(":/icons/back", c));
    m_forwardBtn->setIcon(coloredIcon(":/icons/forward", c));
    m_refreshBtn->setIcon(coloredIcon(":/icons/refresh", c));
    m_homeBtn->setIcon(coloredIcon(":/icons/home", c));
    updateBookmarkButton();

    QPixmap closeSrc(":/icons/close");
    if (!closeSrc.isNull()) {
        QPixmap closeResult(closeSrc.size());
        closeResult.fill(Qt::transparent);
        QPainter p(&closeResult);
        p.setCompositionMode(QPainter::CompositionMode_Source);
        p.drawPixmap(0, 0, closeSrc);
        p.setCompositionMode(QPainter::CompositionMode_SourceIn);
        p.fillRect(closeResult.rect(), c);
        p.end();

        QString closePath = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/moment_close.png";
        closeResult.save(closePath);
        QString hoverBg = m_isDarkTheme ? "rgba(255,255,255,0.08)" : "rgba(0,0,0,0.08)";
        m_tabWidget->tabBar()->setStyleSheet(QString(
            "QTabBar::close-button { image: url(%1); subcontrol-position: right; padding: 0 4px; } "
            "QTabBar::close-button:hover { background: %2; border-radius: 3px; }"
        ).arg(closePath, hoverBg));
    }
}

QIcon BrowserWindow::coloredIcon(const QString &path, const QColor &color)
{
    QPixmap source(path);
    if (source.isNull()) return QIcon();
    QPixmap result(source.size());
    result.fill(Qt::transparent);
    QPainter p(&result);
    p.setCompositionMode(QPainter::CompositionMode_Source);
    p.drawPixmap(0, 0, source);
    p.setCompositionMode(QPainter::CompositionMode_SourceIn);
    p.fillRect(result.rect(), color);
    p.end();
    return QIcon(result);
}

void BrowserWindow::onToggleTheme()
{
    if (m_isDarkTheme) {
        m_themeManager->applyLightTheme();
        m_themeBtn->setText("\u263E");
        if (m_navBacking) {
            m_navBacking->setTintColor(QColor(0xF5, 0xF5, 0xF5));
            m_navBacking->setTintOpacity(0.55);
        }
    } else {
        m_themeManager->applyDarkTheme();
        m_themeBtn->setText("\u2600");
        if (m_navBacking) {
            m_navBacking->setTintColor(QColor(0x1F, 0x1F, 0x1F));
            m_navBacking->setTintOpacity(0.65);
        }
    }
    m_isDarkTheme = !m_isDarkTheme;
    updateIcons();
}

void BrowserWindow::onToggleBookmark()
{
    auto *wv = currentWebView();
    if (!wv) return;

    QUrl url = wv->url();
    if (url.scheme() == "about") return;

    if (m_bookmarkManager->isBookmarked(url))
        m_bookmarkManager->removeBookmark(url);
    else
        m_bookmarkManager->addBookmark(url, wv->title());
}

void BrowserWindow::onShowHistory()
{
    auto *dialog = new QDialog(this);
    dialog->setWindowTitle("History");
    dialog->resize(600, 400);

    auto *layout = new QVBoxLayout(dialog);
    auto *searchBar = new QLineEdit;
    searchBar->setPlaceholderText("Search history...");
    auto *list = new QListWidget;
    layout->addWidget(searchBar);
    layout->addWidget(list);

    auto populateList = [this, list](const QString &filter = "") {
        list->clear();
        auto entries = filter.isEmpty() ? m_historyManager->getEntries() : m_historyManager->search(filter);
        for (const auto &e : entries) {
            auto *item = new QListWidgetItem(e.title + "\n" + e.url.toString());
            item->setData(Qt::UserRole, e.url.toString());
            item->setToolTip(e.url.toString());
            list->addItem(item);
        }
    };

    populateList();
    connect(searchBar, &QLineEdit::textChanged, populateList);

    connect(list, &QListWidget::itemDoubleClicked, this, [this, dialog](QListWidgetItem *item) {
        QUrl url(item->data(Qt::UserRole).toString());
        if (auto *wv = currentWebView()) wv->setUrl(url);
        dialog->close();
    });

    auto *btnLayout = new QHBoxLayout;
    auto *clearBtn = new QPushButton("Clear History");
    auto *closeBtn = new QPushButton("Close");
    btnLayout->addWidget(clearBtn);
    btnLayout->addStretch();
    btnLayout->addWidget(closeBtn);
    layout->addLayout(btnLayout);

    connect(clearBtn, &QPushButton::clicked, this, [this, list, populateList]() {
        m_historyManager->clear();
        populateList();
    });
    connect(closeBtn, &QPushButton::clicked, dialog, &QDialog::close);

    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->show();
}

void BrowserWindow::onShowBookmarks()
{
    auto *dialog = new QDialog(this);
    dialog->setWindowTitle("Bookmarks");
    dialog->resize(600, 400);

    auto *layout = new QVBoxLayout(dialog);
    auto *list = new QListWidget;
    layout->addWidget(list);

    auto populateList = [this, list]() {
        list->clear();
        for (const auto &b : m_bookmarkManager->getBookmarks()) {
            auto *item = new QListWidgetItem(b.title + "\n" + b.url.toString());
            item->setData(Qt::UserRole, b.url.toString());
            item->setToolTip(b.url.toString());
            item->setFlags(item->flags() | Qt::ItemIsSelectable);
            list->addItem(item);
        }
    };

    populateList();
    connect(m_bookmarkManager, &BookmarkManager::bookmarksChanged, populateList);

    connect(list, &QListWidget::itemDoubleClicked, this, [this, dialog](QListWidgetItem *item) {
        QUrl url(item->data(Qt::UserRole).toString());
        if (auto *wv = currentWebView()) wv->setUrl(url);
        dialog->close();
    });

    auto *btnLayout = new QHBoxLayout;
    auto *removeBtn = new QPushButton("Remove Selected");
    auto *closeBtn = new QPushButton("Close");
    btnLayout->addWidget(removeBtn);
    btnLayout->addStretch();
    btnLayout->addWidget(closeBtn);
    layout->addLayout(btnLayout);

    connect(removeBtn, &QPushButton::clicked, this, [this, list, populateList]() {
        auto *item = list->currentItem();
        if (!item) return;
        QUrl url(item->data(Qt::UserRole).toString());
        m_bookmarkManager->removeBookmark(url);
    });
    connect(closeBtn, &QPushButton::clicked, dialog, &QDialog::close);

    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->show();
}

void BrowserWindow::onMenu()
{
    QMenu menu(this);
    menu.setTitle("Menu");

    menu.addAction("New Tab", QKeySequence("Ctrl+T"), this, SLOT(onNewTab()));
    menu.addSeparator();
    menu.addAction("History", QKeySequence("Ctrl+H"), this, SLOT(onShowHistory()));
    menu.addAction("Bookmarks", QKeySequence("Ctrl+Shift+O"), this, SLOT(onShowBookmarks()));
    menu.addSeparator();
    QString themeText = m_isDarkTheme ? "Light Theme" : "Dark Theme";
    menu.addAction(themeText, this, SLOT(onToggleTheme()));
    menu.addSeparator();
    menu.addAction("About Qt", qApp, SLOT(aboutQt()));
    menu.addAction("Exit", QKeySequence("Ctrl+Q"), this, SLOT(close()));

    menu.exec(m_menuBtn->mapToGlobal(QPoint(0, m_menuBtn->height())));
}
