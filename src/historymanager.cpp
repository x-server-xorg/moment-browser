#include "historymanager.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QStandardPaths>
#include <QDir>
#include <QFileInfo>
#include <algorithm>

HistoryManager::HistoryManager(QObject *parent)
    : QObject(parent)
{
    load();
}

HistoryManager::~HistoryManager()
{
    save();
}

void HistoryManager::addEntry(const QUrl &url, const QString &title)
{
    if (url.scheme() == "about")
        return;

    for (auto &e : m_entries) {
        if (e.url == url) {
            e.title = title;
            e.timestamp = QDateTime::currentDateTime();
            e.visitCount++;
            emit historyChanged();
            return;
        }
    }

    HistoryEntry entry;
    entry.url = url;
    entry.title = title;
    entry.timestamp = QDateTime::currentDateTime();
    m_entries.prepend(entry);

    if (m_entries.size() > 5000)
        m_entries.resize(5000);

    emit historyChanged();
}

QVector<HistoryEntry> HistoryManager::getEntries() const
{
    return m_entries;
}

QVector<HistoryEntry> HistoryManager::search(const QString &query) const
{
    if (query.isEmpty())
        return m_entries;

    QVector<HistoryEntry> results;
    QString q = query.toLower();
    for (const auto &e : m_entries) {
        if (e.title.toLower().contains(q) || e.url.toString().toLower().contains(q))
            results.append(e);
    }
    return results;
}

void HistoryManager::clear()
{
    m_entries.clear();
    emit historyChanged();
}

void HistoryManager::load()
{
    QFile file(storagePath());
    if (!file.open(QIODevice::ReadOnly))
        return;

    QJsonArray arr = QJsonDocument::fromJson(file.readAll()).array();
    for (const auto &val : arr) {
        QJsonObject obj = val.toObject();
        HistoryEntry e;
        e.url = QUrl(obj["url"].toString());
        e.title = obj["title"].toString();
        e.timestamp = QDateTime::fromSecsSinceEpoch(obj["timestamp"].toInteger());
        e.visitCount = obj["visitCount"].toInt(1);
        m_entries.append(e);
    }
    file.close();
}

void HistoryManager::save()
{
    QDir().mkpath(QFileInfo(storagePath()).absolutePath());
    QFile file(storagePath());
    if (!file.open(QIODevice::WriteOnly))
        return;

    QJsonArray arr;
    for (const auto &e : m_entries) {
        QJsonObject obj;
        obj["url"] = e.url.toString();
        obj["title"] = e.title;
        obj["timestamp"] = e.timestamp.toSecsSinceEpoch();
        obj["visitCount"] = e.visitCount;
        arr.append(obj);
    }
    file.write(QJsonDocument(arr).toJson());
    file.close();
}

QString HistoryManager::storagePath() const
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
        + "/history.json";
}
