# Інструкція користувача

## Запуск агента у VS Code

1. Відкрий папку репозиторію у VS Code.
2. Відкрий Copilot Chat.
3. Вибери агента `build-engineer`.
4. Для повної ініціалізації введи:

   ```text
   /init
   ```

5. Для перевірки поточного стану введи:

   ```text
   /check
   ```

## Локальна збірка

На Linux або macOS запусти:

```bash
./ci.sh
```

На Windows запусти з командного рядка:

```bat
ci.bat
```

## Запуск `hello`

На Linux або macOS запусти:

```bash
./dist/hello
```

На Windows запусти:

```bat
dist\hello.exe
```

## Запуск тестів

На Linux, macOS або Windows запусти:

```text
ctest --test-dir build -C Release --output-on-failure
```
