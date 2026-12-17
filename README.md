# 402CSAD1

- **ПІП:** Бать Максим Олегович
- **Група:** КІ-402
- **Варіант:** 1 (C++, CMake, GoogleTest/CTest)

## Опис проєкту

AI-агент для VS Code Copilot, який створює кросплатформний C++ Hello World-проєкт із функцією `add`, збіркою через CMake, юніт-тестами GoogleTest/CTest та CI на GitHub Actions для Windows, Linux і macOS.

## Запуск агента

1. Відкрий папку репозиторію у VS Code.
2. Відкрий Copilot Chat.
3. Вибери агента `build-engineer`.
4. Виконай `/init-local` для повного налаштування проєкту.

`/init-local` — локальна назва команди ініціалізації, обрана для уникнення колізії з `/init`.

## Commands

- `/git-init-local` — перевірити Git-репозиторій і налаштувати `.gitignore`.
- `/create-project-local` — створити початковий C++ Hello World scaffold.
- `/create-build-local` — налаштувати CMake, GoogleTest/CTest і скрипти збірки.
- `/create-actions-local` — створити GitHub Actions workflow.
- `/check-local` — перевірити проєкт без змін файлів.
- `/init-local` — послідовно виконати всі кроки й перевірити результат.
