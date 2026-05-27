#include "downloadmanager.h"

DownloadManager::DownloadManager(QObject *parent)
    : QObject(parent)
{
}

void DownloadManager::addDownload(const QUrl &url, const QString &path)
{
    DownloadItem item;
    item.url = url;
    item.filename = url.fileName();
    if (item.filename.isEmpty())
        item.filename = path.section('/', -1);
    item.path = path;
    m_downloads.append(item);
    emit downloadAdded(item);
}

void DownloadManager::updateProgress(const QString &path, qint64 received, qint64 total)
{
    for (auto &d : m_downloads) {
        if (d.path == path) {
            d.receivedBytes = received;
            d.totalBytes = total;
            emit downloadProgress(path, received, total);
            break;
        }
    }
}

void DownloadManager::finishDownload(const QString &path, bool success)
{
    for (auto &d : m_downloads) {
        if (d.path == path) {
            d.finished = success;
            d.cancelled = !success;
            emit downloadFinished(path, success);
            break;
        }
    }
}

const QVector<DownloadItem>& DownloadManager::downloads() const
{
    return m_downloads;
}
