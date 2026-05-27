#pragma once
#include <QObject>
#include <QVector>
#include <QUrl>
#include <QString>

struct DownloadItem {
    QUrl url;
    QString filename;
    QString path;
    qint64 receivedBytes = 0;
    qint64 totalBytes = 0;
    bool finished = false;
    bool cancelled = false;
};

class DownloadManager : public QObject
{
    Q_OBJECT
public:
    explicit DownloadManager(QObject *parent = nullptr);

    void addDownload(const QUrl &url, const QString &path);
    void updateProgress(const QString &path, qint64 received, qint64 total);
    void finishDownload(const QString &path, bool success);
    const QVector<DownloadItem>& downloads() const;

signals:
    void downloadAdded(const DownloadItem &item);
    void downloadProgress(const QString &path, qint64 received, qint64 total);
    void downloadFinished(const QString &path, bool success);

private:
    QVector<DownloadItem> m_downloads;
};
