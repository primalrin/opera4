# Сборка проекта

## Команды для сборки

### Windows (PowerShell)
```powershell
# Конфигурация и сборка
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug

# Запуск тестов
ctest --test-dir build --verbose
```

## Запуск программы
- Демо: `build/src/Debug/opera4_demo.exe`
- Тесты: `build/tests/Debug/tests_run.exe`