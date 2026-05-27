#pragma once
#include <QObject>
#include <QString>

class QApplication;

class ThemeManager : public QObject
{
    Q_OBJECT
public:
    explicit ThemeManager(QObject *parent = nullptr);

    void applyLightTheme();
    void applyDarkTheme();
    bool isDarkTheme() const;

signals:
    void themeChanged(bool isDark);

private:
    QString loadStyleSheet(const QString &path);
    bool m_isDark = false;
};
