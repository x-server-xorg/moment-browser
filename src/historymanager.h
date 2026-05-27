#pragma once
#include <QObject>
#include <QVector>
#include <QUrl>
#include <QString>
#include <QDateTime>

struct HistoryEntry {
    QUrl url;
    QString title;
    QDateTime timestamp;
    int visitCount = 1;
};

class HistoryManager : public QObject
{
    Q_OBJECT
public:
    explicit HistoryManager(QObject *parent = nullptr);
    ~HistoryManager();

    void addEntry(const QUrl &url, const QString &title);
    QVector<HistoryEntry> getEntries() const;
    QVector<HistoryEntry> search(const QString &query) const;
    void clear();
    void load();
    void save();

signals:
    void historyChanged();

private:
    QString storagePath() const;
    QVector<HistoryEntry> m_entries;
};
