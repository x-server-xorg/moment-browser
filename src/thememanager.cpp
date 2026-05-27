#include "thememanager.h"
#include <QApplication>
#include <QPalette>

ThemeManager::ThemeManager(QObject *parent)
    : QObject(parent)
{
}

void ThemeManager::applyLightTheme()
{
    m_isDark = false;

    QPalette pal;
    pal.setColor(QPalette::Window, QColor(0xF5, 0xF5, 0xF5));
    pal.setColor(QPalette::WindowText, QColor(0x1A, 0x1A, 0x1A));
    pal.setColor(QPalette::Base, QColor(0xFF, 0xFF, 0xFF));
    pal.setColor(QPalette::AlternateBase, QColor(0xF0, 0xF0, 0xF0));
    pal.setColor(QPalette::ToolTipBase, QColor(0xFF, 0xFF, 0xFF));
    pal.setColor(QPalette::ToolTipText, QColor(0x1A, 0x1A, 0x1A));
    pal.setColor(QPalette::Text, QColor(0x1A, 0x1A, 0x1A));
    pal.setColor(QPalette::Button, QColor(0xE0, 0xE0, 0xE0));
    pal.setColor(QPalette::ButtonText, QColor(0x1A, 0x1A, 0x1A));
    pal.setColor(QPalette::BrightText, QColor(0xFF, 0xFF, 0xFF));
    pal.setColor(QPalette::Link, QColor(0x00, 0x78, 0xD4));
    pal.setColor(QPalette::Highlight, QColor(0x00, 0x78, 0xD4));
    pal.setColor(QPalette::HighlightedText, QColor(0xFF, 0xFF, 0xFF));
    qApp->setPalette(pal);

    const QString qss = R"(
        * { font-family: "Segoe UI", "Ubuntu", "Noto Sans", sans-serif; }

        QMainWindow, QWidget {
            background-color: #F5F5F5;
        }

        QTabWidget::pane {
            border: none;
            background: #FFFFFF;
            border-top: 1px solid #E5E5E5;
        }

        QTabBar {
            background: #F5F5F5;
        }
        QTabBar::tab {
            background: transparent;
            color: #616161;
            padding: 7px 18px 7px 18px;
            border: none;
            font-size: 13px;
            min-width: 90px;
        }
        QTabBar::tab:selected {
            color: #0078D4;
            background: #FFFFFF;
            border-top-left-radius: 6px;
            border-top-right-radius: 6px;
        }
        QTabBar::tab:hover:!selected {
            background: rgba(0,0,0,0.04);
            border-top-left-radius: 6px;
            border-top-right-radius: 6px;
        }
        QTabBar::tab:!selected {
            border-right: 1px solid transparent;
            border-left: 1px solid transparent;
        }
        QTabBar::close-button {
            subcontrol-position: right;
            padding: 0 4px;
        }
        QTabBar::close-button:hover {
            background: rgba(0,0,0,0.08);
            border-radius: 3px;
        }

        QLineEdit {
            border: 1px solid #D0D0D0;
            border-radius: 6px;
            padding: 6px 12px;
            background: #FFFFFF;
            color: #1A1A1A;
            font-size: 13px;
            selection-background-color: rgba(0,120,212,0.2);
            selection-color: #1A1A1A;
        }
        QLineEdit:hover {
            border-color: #B0B0B0;
        }
        QLineEdit:focus {
            border-color: #0078D4;
            background: #FFFFFF;
        }

        QPushButton {
            border: none;
            border-radius: 5px;
            padding: 5px;
            background: transparent;
            color: #616161;
            font-size: 14px;
        }
        QPushButton:hover {
            background: rgba(0,0,0,0.05);
            border: 1px solid rgba(0,0,0,0.04);
        }
        QPushButton:pressed {
            background: rgba(0,0,0,0.08);
        }
        QPushButton:disabled {
            color: #C0C0C0;
        }
        QPushButton:checked {
            background: rgba(0,120,212,0.08);
            color: #0078D4;
        }

        QProgressBar {
            border: none;
            background: transparent;
            text-align: center;
            height: 3px;
        }
        QProgressBar::chunk {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                stop:0 #0078D4, stop:1 #60CDFF);
            border-radius: 1.5px;
        }

        QStatusBar {
            background: #F0F0F0;
            color: #666666;
            border-top: 1px solid #E0E0E0;
            font-size: 12px;
            padding: 2px 12px;
        }
        QStatusBar::item { border: none; }

        QMenuBar {
            background: transparent;
            spacing: 2px;
            padding: 2px 0;
        }
        QMenuBar::item {
            padding: 4px 10px;
            border-radius: 4px;
            color: #616161;
            font-size: 13px;
        }
        QMenuBar::item:selected { background: rgba(0,0,0,0.05); }
        QMenuBar::item:pressed { background: rgba(0,0,0,0.08); }

        QMenu {
            background: #FFFFFF;
            border: 1px solid #E5E5E5;
            border-radius: 8px;
            padding: 4px;
            margin: 2px;
        }
        QMenu::item {
            padding: 6px 28px 6px 16px;
            border-radius: 4px;
            color: #1A1A1A;
            font-size: 13px;
        }
        QMenu::item:selected {
            background: rgba(0,0,0,0.05);
        }
        QMenu::separator {
            height: 1px;
            background: #E5E5E5;
            margin: 4px 8px;
        }
        QMenu::indicator {
            width: 16px;
            height: 16px;
        }

        QScrollBar:vertical {
            background: transparent;
            width: 7px;
            margin: 0;
        }
        QScrollBar::handle:vertical {
            background: rgba(0,0,0,0.12);
            border-radius: 3.5px;
            min-height: 20px;
            margin: 2px 0;
        }
        QScrollBar::handle:vertical:hover {
            background: rgba(0,0,0,0.2);
        }
        QScrollBar::handle:vertical:pressed {
            background: rgba(0,0,0,0.3);
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: none; }

        QScrollBar:horizontal {
            background: transparent;
            height: 7px;
            margin: 0;
        }
        QScrollBar::handle:horizontal {
            background: rgba(0,0,0,0.12);
            border-radius: 3.5px;
            min-width: 20px;
            margin: 0 2px;
        }
        QScrollBar::handle:horizontal:hover {
            background: rgba(0,0,0,0.2);
        }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0; }
        QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal { background: none; }

        QListWidget {
            border: 1px solid #E5E5E5;
            border-radius: 6px;
            background: #FFFFFF;
            outline: none;
            padding: 4px;
        }
        QListWidget::item {
            padding: 8px 12px;
            border-radius: 4px;
            color: #1A1A1A;
        }
        QListWidget::item:selected {
            background: rgba(0,120,212,0.08);
            color: #1A1A1A;
        }
        QListWidget::item:hover {
            background: rgba(0,0,0,0.03);
        }

        QDialog {
            background: #F5F5F5;
        }

        QLabel {
            color: #1A1A1A;
        }

        QToolTip {
            background: #FFFFFF;
            color: #1A1A1A;
            border: 1px solid #E0E0E0;
            border-radius: 4px;
            padding: 4px 8px;
            font-size: 12px;
        }
    )";
    qApp->setStyleSheet(qss);
    emit themeChanged(false);
}

void ThemeManager::applyDarkTheme()
{
    m_isDark = true;

    QPalette pal;
    pal.setColor(QPalette::Window, QColor(0x1F, 0x1F, 0x1F));
    pal.setColor(QPalette::WindowText, QColor(0xE0, 0xE0, 0xE0));
    pal.setColor(QPalette::Base, QColor(0x2D, 0x2D, 0x2D));
    pal.setColor(QPalette::AlternateBase, QColor(0x35, 0x35, 0x35));
    pal.setColor(QPalette::ToolTipBase, QColor(0x2D, 0x2D, 0x2D));
    pal.setColor(QPalette::ToolTipText, QColor(0xE0, 0xE0, 0xE0));
    pal.setColor(QPalette::Text, QColor(0xE0, 0xE0, 0xE0));
    pal.setColor(QPalette::Button, QColor(0x3D, 0x3D, 0x3D));
    pal.setColor(QPalette::ButtonText, QColor(0xE0, 0xE0, 0xE0));
    pal.setColor(QPalette::BrightText, QColor(0xFF, 0xFF, 0xFF));
    pal.setColor(QPalette::Link, QColor(0x60, 0xCD, 0xFF));
    pal.setColor(QPalette::Highlight, QColor(0x00, 0x78, 0xD4));
    pal.setColor(QPalette::HighlightedText, QColor(0xFF, 0xFF, 0xFF));
    qApp->setPalette(pal);

    const QString qss = R"(
        * { font-family: "Segoe UI", "Ubuntu", "Noto Sans", sans-serif; }

        QMainWindow, QWidget {
            background-color: #1F1F1F;
        }

        QTabWidget::pane {
            border: none;
            background: #2D2D2D;
            border-top: 1px solid #383838;
        }

        QTabBar {
            background: #1F1F1F;
        }
        QTabBar::tab {
            background: transparent;
            color: #999999;
            padding: 7px 18px 7px 18px;
            border: none;
            font-size: 13px;
            min-width: 90px;
        }
        QTabBar::tab:selected {
            color: #FFFFFF;
            background: #2D2D2D;
            border-top-left-radius: 6px;
            border-top-right-radius: 6px;
        }
        QTabBar::tab:hover:!selected {
            background: rgba(255,255,255,0.04);
            border-top-left-radius: 6px;
            border-top-right-radius: 6px;
        }
        QTabBar::close-button {
            subcontrol-position: right;
            padding: 0 4px;
        }
        QTabBar::close-button:hover {
            background: rgba(255,255,255,0.08);
            border-radius: 3px;
        }

        QLineEdit {
            border: 1px solid #3D3D3D;
            border-radius: 6px;
            padding: 6px 12px;
            background: #333333;
            color: #E0E0E0;
            font-size: 13px;
            selection-background-color: rgba(0,120,212,0.3);
            selection-color: #FFFFFF;
        }
        QLineEdit:hover {
            border-color: #555555;
        }
        QLineEdit:focus {
            border-color: #0078D4;
            background: #383838;
        }

        QPushButton {
            border: none;
            border-radius: 5px;
            padding: 5px;
            background: transparent;
            color: #999999;
            font-size: 14px;
        }
        QPushButton:hover {
            background: rgba(255,255,255,0.06);
            border: 1px solid rgba(255,255,255,0.03);
        }
        QPushButton:pressed {
            background: rgba(255,255,255,0.1);
        }
        QPushButton:disabled {
            color: #555555;
        }
        QPushButton:checked {
            background: rgba(0,120,212,0.15);
            color: #60CDFF;
        }

        QProgressBar {
            border: none;
            background: transparent;
            text-align: center;
            height: 3px;
        }
        QProgressBar::chunk {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                stop:0 #0078D4, stop:1 #60CDFF);
            border-radius: 1.5px;
        }

        QStatusBar {
            background: #292929;
            color: #999999;
            border-top: 1px solid #383838;
            font-size: 12px;
            padding: 2px 12px;
        }
        QStatusBar::item { border: none; }

        QMenuBar {
            background: transparent;
            spacing: 2px;
            padding: 2px 0;
        }
        QMenuBar::item {
            padding: 4px 10px;
            border-radius: 4px;
            color: #999999;
            font-size: 13px;
        }
        QMenuBar::item:selected { background: rgba(255,255,255,0.06); }
        QMenuBar::item:pressed { background: rgba(255,255,255,0.1); }

        QMenu {
            background: #2D2D2D;
            border: 1px solid #3D3D3D;
            border-radius: 8px;
            padding: 4px;
            margin: 2px;
        }
        QMenu::item {
            padding: 6px 28px 6px 16px;
            border-radius: 4px;
            color: #E0E0E0;
            font-size: 13px;
        }
        QMenu::item:selected {
            background: rgba(255,255,255,0.06);
        }
        QMenu::separator {
            height: 1px;
            background: #3D3D3D;
            margin: 4px 8px;
        }
        QMenu::indicator {
            width: 16px;
            height: 16px;
        }

        QScrollBar:vertical {
            background: transparent;
            width: 7px;
            margin: 0;
        }
        QScrollBar::handle:vertical {
            background: rgba(255,255,255,0.08);
            border-radius: 3.5px;
            min-height: 20px;
            margin: 2px 0;
        }
        QScrollBar::handle:vertical:hover {
            background: rgba(255,255,255,0.14);
        }
        QScrollBar::handle:vertical:pressed {
            background: rgba(255,255,255,0.2);
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: none; }

        QScrollBar:horizontal {
            background: transparent;
            height: 7px;
            margin: 0;
        }
        QScrollBar::handle:horizontal {
            background: rgba(255,255,255,0.08);
            border-radius: 3.5px;
            min-width: 20px;
            margin: 0 2px;
        }
        QScrollBar::handle:horizontal:hover {
            background: rgba(255,255,255,0.14);
        }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0; }
        QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal { background: none; }

        QListWidget {
            border: 1px solid #3D3D3D;
            border-radius: 6px;
            background: #2D2D2D;
            outline: none;
            padding: 4px;
            color: #E0E0E0;
        }
        QListWidget::item {
            padding: 8px 12px;
            border-radius: 4px;
            color: #E0E0E0;
        }
        QListWidget::item:selected {
            background: rgba(0,120,212,0.15);
            color: #FFFFFF;
        }
        QListWidget::item:hover {
            background: rgba(255,255,255,0.03);
        }

        QDialog {
            background: #1F1F1F;
        }

        QLabel {
            color: #E0E0E0;
        }

        QToolTip {
            background: #2D2D2D;
            color: #E0E0E0;
            border: 1px solid #3D3D3D;
            border-radius: 4px;
            padding: 4px 8px;
            font-size: 12px;
        }
    )";
    qApp->setStyleSheet(qss);
    emit themeChanged(true);
}

bool ThemeManager::isDarkTheme() const
{
    return m_isDark;
}
