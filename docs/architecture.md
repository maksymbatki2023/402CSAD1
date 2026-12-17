# Архітектура агента

## 1. Які проблеми вирішує агент

Агент `build-engineer` автоматизує початкове налаштування кросплатформного C++ Hello World-проєкту у VS Code Copilot. Він допомагає узгоджено створити структуру проєкту, налаштувати CMake, під'єднати GoogleTest/CTest і підготувати GitHub Actions для Windows, Linux та macOS. Окрема команда перевіряє результат, не змінюючи файли проєкту.

## 2. Skills та їх призначення

- [`project-scaffold`](../.github/skills/project-scaffold/SKILL.md) — створює початкову структуру C++-проєкту: `src/main.cpp`, `src/add.h`, `src/add.cpp`, каталоги для тестів і документації та README за потреби.
- [`build-and-test`](../.github/skills/build-and-test/SKILL.md) — описує налаштування CMake, C++17, GoogleTest/CTest, тесту `BasicAddition` і скриптів збірки для Unix-подібних систем та Windows.
- [`github-actions`](../.github/skills/github-actions/SKILL.md) — визначає workflow GitHub Actions для трьох ОС, що викликає наявні скрипти CI та завантажує зібраний артефакт.

## 3. Commands, доступні користувачу

- `/git-init-local` — перевірити Git-репозиторій, створити або доповнити `.gitignore`.
- `/create-project-local` — створити C++ scaffold.
- `/create-build-local` — налаштувати CMake, GoogleTest/CTest і скрипти збірки.
- `/create-actions-local` — створити GitHub Actions workflow.
- `/check-local` — виконати перевірки проєкту в режимі лише для читання, крім дозволених тимчасових файлів у `build/`.
- `/init-local` — оркеструвати попередні кроки послідовно та перевірити підсумковий результат.

Суфікс `-local` використовується для узгоджених назв prompt-команд і щоб уникнути колізії з загальною командою `/init`.

## 4. Дані між етапами

Потік даних і артефактів:

1. **`project_name` → `src/`:** skill scaffold приймає `language=C++` і `project_name=hello` (типові значення). Він створює `main.cpp`, який використовує `add`, та оголошення й реалізацію `add` у `add.h` і `add.cpp`.
2. **`src/` → `CMakeLists.txt`:** конфігурація CMake використовує ці вихідні файли, визначає бібліотеку `add_lib`, виконуваний файл `hello` та тестову ціль із GoogleTest.
3. **`CMakeLists.txt` → `ci.sh` / `ci.bat`:** скрипти налаштовують і збирають проєкт, запускають CTest, а після успіху копіюють виконуваний файл у `dist/`. Unix-подібні системи використовують `ci.sh`, Windows — `ci.bat`.
4. **`ci.sh` / `ci.bat` → `ci.yml`:** workflow викликає відповідний скрипт у матриці Windows, Linux і macOS, а потім завантажує вміст `dist/` як артефакт.

Це опис очікуваного потоку генерації; наявність перелічених артефактів перевіряється командами, а не припускається наперед.

## 5. Обробка помилок в `init-local`

Оркестратор читає та виконує п'ять prompt-файлів у визначеному порядку: Git ігнорування, scaffold, збірка й тести, GitHub Actions, фінальна перевірка. Після кожного кроку він перевіряє результат і фіксує фактично створені або змінені файли. Якщо крок або його перевірка завершується помилкою, оркестратор зупиняється, повідомляє номер кроку, причину та що потрібно виправити; наступні кроки позначає `NOT RUN`. Успіх оголошується лише коли `check-local` завершується зі статусом `PASSED`.

## 6. Відповідність файлів ролям

| Роль | Каталог | Призначення |
|---|---|---|
| Agent | [`.github/agents/`](../.github/agents/) | Роль, межі відповідальності, доступні skills і команди та загальні правила роботи. |
| Skills | [`.github/skills/`](../.github/skills/) | Повторно використовувані інструкції для scaffold, збірки/тестів і GitHub Actions. |
| Commands | [`.github/prompts/`](../.github/prompts/) | Викликані користувачем prompts для окремих дій та оркестрації. |

Основні файли ролей: [`build-engineer.agent.md`](../.github/agents/build-engineer.agent.md), три `SKILL.md` у каталозі skills і шість `*-local.prompt.md` у каталозі prompts.

## 7. Формат VS Code Copilot

Репозиторій використовує формат VS Code Copilot: custom agent для ролі build engineer, prompt files для команд і agent skills для спеціалізованих інструкцій.
