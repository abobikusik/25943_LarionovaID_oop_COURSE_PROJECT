# ElectronicJournal

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)
![CMake](https://img.shields.io/badge/CMake-3.16%2B-064F8C)
![Qt6](https://img.shields.io/badge/Qt-6.8-41CD52)
![GoogleTest](https://img.shields.io/badge/GoogleTest-1.14.0-4285F4)
![GitHub Actions](https://img.shields.io/badge/CI-GitHub%20Actions-2088FF)

Кроссплатформенное настольное приложение для учёта и анализа академической успеваемости студентов. Позволяет вести справочники студентов и дисциплин, выставлять оценки, строить сводные ведомости, рейтинги и аналитику, а также сохранять состояние в JSON.

## Основные возможности

- Ведение справочников студентов и учебных дисциплин, выставление оценок.
- Контроль ссылочной целостности и каскадное удаление связанных оценок при удалении студента или дисциплины.
- Сводная ведомость по группе, расчёт средних баллов и рейтинга студентов.
- Хронологический журнал действий пользователя в рамках сессии (на базе полиморфного `ActionLogger`).
- Автозагрузка состояния при старте и автосохранение при закрытии окна в `journal_data.json`.

## Архитектура и структура проекта

Проект построен по четырёхуровневой модульной архитектуре с однонаправленными зависимостями:

```text
journal_ui  ──►  journal_storage  ──►  journal_core  ──►  journal_models
```

| Модуль | Цель CMake | Назначение |
|---|---|---|
| Модели | `journal_models` | Доменные сущности `Entity`, `Student`, `Subject`, `Grade` и функции валидации |
| Ядро | `journal_core` | Фасад `JournalManager` (CRUD, каскадное удаление, аналитика) и `ActionLogger` |
| Хранилище | `journal_storage` | Сериализация/десериализация состояния в JSON (`JsonStorage`) |
| Интерфейс | `journal_ui` | Qt6-виджеты: главное окно, вкладки, стили и вспомогательные компоненты |

Точка входа — исполняемый файл `ElectronicJournal` (`src/main.cpp`), связывающий модули `journal_core`, `journal_storage` и `journal_ui`.

### Дерево каталогов

```text
course_project/
├── .github/
│   └── workflows/
│       └── release.yml            # CI: сборка Windows/Linux и упаковка релизов
├── ElectronicJournal/
│   ├── CMakeLists.txt             # Корневой CMake-проект
│   ├── Doxyfile                   # Конфигурация Doxygen
│   ├── journal_data.json          # Файл состояния по умолчанию
│   ├── src/
│   │   ├── main.cpp               # Точка входа приложения
│   │   ├── models/                # Доменные сущности и валидация
│   │   ├── core/                  # JournalManager и ActionLogger
│   │   ├── storage/               # JsonStorage
│   │   └── ui/                    # Qt6-интерфейс (вкладки, стили, хелперы)
│   ├── tests/                     # Модульные тесты GoogleTest
│   └── docs/                      # Сгенерированная документация (HTML/LaTeX/PDF)
└── Пояснительная_записка_ElectronicJournal.docx
```

## Стек технологий

| Компонент | Версия / параметр |
|---|---|
| Язык | C++17 |
| Система сборки | CMake ≥ 3.16 |
| GUI-фреймворк | Qt6 (компонент `Widgets`) |
| JSON-библиотека | nlohmann/json 3.11.3 (`FetchContent`) |
| Тестирование | GoogleTest 1.14.0 (`FetchContent`) |
| CI | GitHub Actions (`Build & Release`) |

## Сборка и запуск

### Системные зависимости

- Компилятор с поддержкой C++17 (GCC/Clang на Linux, MSVC 2022 на Windows).
- CMake 3.16 или новее.
- Qt6 Widgets (`qt6-base-dev` в Ubuntu).
- Доступ к сети при первой конфигурации: nlohmann/json и GoogleTest загружаются через `FetchContent`.

### Linux (Ubuntu)

```bash
sudo apt-get update
sudo apt-get install -y qt6-base-dev cmake ninja-build

cmake -S ElectronicJournal -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"

# Запуск (из каталога, где будет лежать journal_data.json)
./build/ElectronicJournal
```

### Windows

```pwsh
cmake -S ElectronicJournal -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release

# Упаковка исполняемого файла со всеми зависимостями Qt
New-Item -ItemType Directory -Force -Path dist | Out-Null
Copy-Item build\Release\ElectronicJournal.exe dist\
windeployqt --release --no-translations dist\ElectronicJournal.exe
```

Официальный CI-процесс описан в `.github/workflows/release.yml`: Qt 6.8.1 (`win64_msvc2022_64`), Python 3.12, упаковка через `windeployqt` в `ElectronicJournal-Windows-x64.zip`.

> Приложение автоматически загружает `journal_data.json` из рабочего каталога при старте и сохраняет его при закрытии. Если файл отсутствует, журнал стартует пустым.

## Тестирование и документация

### Модульные тесты

Тесты собираются вместе с проектом (опция `BUILD_TESTS`, по умолчанию `ON`) в исполняемый файл `unit_tests` и регистрируются в CTest.

```bash
cmake -S ElectronicJournal -B build -DBUILD_TESTS=ON
cmake --build build

cd build
ctest --output-on-failure          # запуск через CTest
./tests/unit_tests                 # либо прямой запуск
```

### Документация Doxygen

В репозитории есть `ElectronicJournal/Doxyfile` (`INPUT = src`, `RECURSIVE = YES`, `OUTPUT_DIRECTORY = docs`, включены HTML и LaTeX, графы через Graphviz).

```bash
cd ElectronicJournal
doxygen Doxyfile
# Результат: docs/html/index.html и docs/latex/
```

Готовая документация уже лежит в `ElectronicJournal/docs/` (включая `Documentation.pdf`).

## Формат хранения данных

Состояние хранится в `journal_data.json`. Структура:

```json
{
  "next_student_id": 16,
  "next_subject_id": 9,
  "next_grade_id": 33,
  "students": [
    { "id": 1, "name": "Ларионова Ирина Дмитриевна", "group": "25943" }
  ],
  "subjects": [
    { "id": 1, "name": "Основы ООП", "hours": 60 }
  ],
  "grades": [
    { "id": 1, "student_id": 1, "subject_id": 1, "value": 5.0, "date": "2026-12-11" }
  ]
}
```

Счётчики `next_student_id`, `next_subject_id`, `next_grade_id` — монотонно возрастающие генераторы идентификаторов. Они сохраняются и загружаются вместе с данными, чтобы новые сущности не получали уже занятые Id даже после удаления записей.

## Скриншоты интерфейса

> Разместите изображения в `docs/screenshots/` и раскомментируйте соответствующие строки.

```text
docs/screenshots/main_window.png   # Панель управления с KPI-карточками
docs/screenshots/analytics.png     # Вкладка «Рейтинг и аналитика»
```

<!--
![Главное окно](docs/screenshots/main_window.png)
![Аналитика](docs/screenshots/analytics.png)
-->
