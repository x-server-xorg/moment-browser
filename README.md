# Moment

Веб-браузер на Qt6 WebEngine (Chromium) с дизайном в стиле Fluent Design.

## Возможности

- Вкладки с перетаскиванием и кастомной кнопкой "+" справа от последней вкладки
- Навигация: назад / вперёд / обновить / домой
- Умная адресная строка (распознаёт URL или ищет через Google)
- Светлая и тёмная темы с акцентным цветом `#0078D4`
- Acrylic-эффект (размытие фона) на панели навигации
- Закладки (Ctrl+D) с менеджером (Ctrl+Shift+O)
- История просмотров (Ctrl+H) с поиском и очисткой
- Менеджер загрузок через WebEngine Download API
- Material Design иконки, перекрашиваемые под тему
- Горячие клавиши: `Ctrl+T`, `Ctrl+W`, `Ctrl+L`, `Ctrl+H`, `Ctrl+D`, `F5`

## Структура проекта

```
moment/
├── CMakeLists.txt              # Конфигурация сборки
├── resources.qrc               # Ресурсы (иконки)
└── src/
    ├── main.cpp                # Точка входа
    ├── acrylicwidget.h/cpp     # Acrylic-панель с размытием
    ├── bookmarkmanager.h/cpp   # Менеджер закладок (JSON)
    ├── browserwindow.h/cpp     # Главное окно, навигация, меню
    ├── downloadmanager.h/cpp   # Менеджер загрузок
    ├── historymanager.h/cpp    # История просмотров (JSON)
    ├── tabbar.h/cpp            # Кастомный таб-бар с кнопкой "+"
    ├── tabwidget.h             # QTabWidget + TabBar
    ├── thememanager.h/cpp      # Светлая/тёмная тема (QSS + QPalette)
    ├── webview.h/cpp           # QWebEngineView с обработкой окон
    └── img/                    # Material Design иконки
        ├── left-arrow.png
        ├── right-arrow.png
        ├── circle-of-two-clockwise-arrows-rotation.png
        ├── home_24dp_....png
        ├── star_24dp_....png
        └── close_24dp_....png
```

## Зависимости

- Qt6 (Core, Gui, Widgets, WebEngineWidgets)
- CMake 3.16+
- Компилятор с C++17

```bash
sudo apt install qt6-base-dev qt6-webengine-dev cmake g++
```

## Сборка

```bash
cd moment
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)
./moment
```

## Установка

```bash
sudo apt install ./moment_1.0-1_amd64.deb
moment
```

## Управление

| Действие          | Клавиши          |
|-------------------|------------------|
| Новая вкладка     | `Ctrl+T`         |
| Закрыть вкладку   | `Ctrl+W`         |
| Адресная строка   | `Ctrl+L`         |
| История           | `Ctrl+H`         |
| Закладка          | `Ctrl+D`         |
| Менеджер закладок | `Ctrl+Shift+O`   |
| Обновить          | `F5`             |
| Выход             | `Ctrl+Q`         |

Данные истории и закладок хранятся в `~/.local/share/Moment/`.
