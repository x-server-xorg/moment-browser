#include "bookmarkmanager.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QStandardPaths>
#include <QDir>
#include <QFileInfo>
#include <algorithm>

BookmarkManager::BookmarkManager(QObject *parent)
    : QObject(parent)
{
    load();
}

BookmarkManager::~BookmarkManager()
{
    save();
}

void BookmarkManager::addBookmark(const QUrl &url, const QString &title)
{
    if (isBookmarked(url))
        return;

    BookmarkEntry entry;
    entry.url = url;
    entry.title = title.isEmpty() ? url.toString() : title;
    entry.dateAdded = QDateTime::currentDateTime();
    m_bookmarks.prepend(entry);
    emit bookmarksChanged();
}

void BookmarkManager::removeBookmark(const QUrl &url)
{
    m_bookmarks.erase(
        std::remove_if(m_bookmarks.begin(), m_bookmarks.end(),
            [&](const BookmarkEntry &e) { return e.url == url; }),
        m_bookmarks.end());
    emit bookmarksChanged();
}

bool BookmarkManager::isBookmarked(const QUrl &url) const
{
    return std::any_of(m_bookmarks.begin(), m_bookmarks.end(),
        [&](const BookmarkEntry &e) { return e.url == url; });
}

QVector<BookmarkEntry> BookmarkManager::getBookmarks() const
{
    return m_bookmarks;
}

void BookmarkManager::clear()
{
    m_bookmarks.clear();
    emit bookmarksChanged();
}

void BookmarkManager::load()
{
    QFile file(storagePath());
    if (!file.open(QIODevice::ReadOnly))
        return;

    QJsonArray arr = QJsonDocument::fromJson(file.readAll()).array();
    for (const auto &val : arr) {
        QJsonObject obj = val.toObject();
        BookmarkEntry e;
        e.url = QUrl(obj["url"].toString());
        e.title = obj["title"].toString();
        e.dateAdded = QDateTime::fromSecsSinceEpoch(obj["dateAdded"].toInteger());
        m_bookmarks.append(e);
    }
    file.close();
}

void BookmarkManager::save()
{
    QDir().mkpath(QFileInfo(storagePath()).absolutePath());
    QFile file(storagePath());
    if (!file.open(QIODevice::WriteOnly))
        return;

    QJsonArray arr;
    for (const auto &b : m_bookmarks) {
        QJsonObject obj;
        obj["url"] = b.url.toString();
        obj["title"] = b.title;
        obj["dateAdded"] = b.dateAdded.toSecsSinceEpoch();
        arr.append(obj);
    }
    file.write(QJsonDocument(arr).toJson());
    file.close();
}

QString BookmarkManager::storagePath() const
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
        + "/bookmarks.json";
}
