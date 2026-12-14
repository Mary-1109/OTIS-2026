# Лабораторная работа №3 — ПИД-регулятор

**Вариант:** 18 · **Группа:** ИИ-29 · **Студент:** Канцер М.А. · **ID:** ii02910

## Содержимое
- `src/` — три объекта управления, PID, симулятор и CSV-экспорт.
- `test/` — модульные тесты Google Test.
- `scripts/plot_results.py` — построение графиков из CSV.
- `doc/readme.md` — отчёт.
- `Doxyfile` — конфигурация Doxygen.
- `run_all.bat` — сборка, тесты и генерация документации.

## Модели варианта 18
Перенесены из отчёта ЛР №1: Model 1.8 (ARX), Model 2.2 (насыщение актуатора), Model 3.6 (кубическое ДУ, метод Эйлера). Значения по умолчанию взяты из экспериментальных примеров ЛР №1; перед запуском их можно изменить.

## Требования
Visual Studio 2022 с C++ workload, CMake 3.20+, интернет при первой загрузке Google Test, Python 3 + Matplotlib для графиков, Doxygen для HTML-документации.

## Сборка и тесты
Откройте эту папку в Visual Studio 2022 или запустите `run_all.bat`.
CMake использует FetchContent для Google Test, если GTest не установлен в системе.

## Запуск и графики
Программа сохраняет `results/last_run.csv`. Построить PNG:
```bat
python -m pip install matplotlib
python scripts\plot_results.py results\last_run.csv results\last_run.png
```

## GitHub Pages
Шаблон workflow находится в `doc/github-pages-workflow.yml`. Скопируйте его в корень репозитория в `.github/workflows/doxygen-pages.yml` и включите GitHub Actions в настройках Pages.
