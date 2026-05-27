#pragma once
#include <QObject>
#include <QVector>
#include <QUrl>
#include <QString>
#include <QDateTime>

struct BookmarkEntry {
    QUrl url;
    QString title;
    QDateTime dateAdded;
};

class BookmarkManager : public QObject
{
    Q_OBJECT
public:
    explicit BookmarkManager(QObject *parent = nullptr);
    ~BookmarkManager();

    void addBookmark(const QUrl &url, const QString &title);
    void removeBookmark(const QUrl &url);
    bool isBookmarked(const QUrl &url) const;
    QVector<BookmarkEntry> getBookmarks() const;
    void clear();
    void load();
    void save();

signals:
    void bookmarksChanged();

private:
    QString storagePath() const;
    QVector<BookmarkEntry> m_bookmarks;
};
