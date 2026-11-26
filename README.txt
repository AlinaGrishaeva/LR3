ЛАБОРАТОРНАЯ РАБОТА №3 — ОБЪЕКТНО-ОРИЕНТИРОВАННОЕ ПРОГРАММИРОВАНИЕ

Структура проекта:
  structures/       Реализации структур данных на C++
  serialization/    Бинарная сериализация C++
  tests/            Модульные тесты Google Test
  benchmark/        Бенчмарки Google Benchmark
  go/               Реализации структур данных на Go, тесты и JSON-сериализация
  docs/             Исходник UML-диаграммы классов

ТРЕБОВАНИЯ ДЛЯ UBUNTU:
  sudo apt update
  sudo apt install build-essential cmake libgtest-dev libbenchmark-dev gcovr clang-tidy golang-go

СБОРКА C++:
  cmake -S . -B build -DENABLE_COVERAGE=ON
  cmake --build build -j4

ЗАПУСК ПРОГРАММЫ:
  ./build/lr3

ТЕСТЫ C++:
  cd build
  ctest --output-on-failure
  cd ..

HTML-ОТЧЁТ ПОКРЫТИЯ C++:
  cmake --build build --target coverage_html
  Открыть build/coverage.html в браузере.
  Цель сначала собирает и запускает тесты Google Test, чтобы создать свежие
  файлы данных покрытия, затем формирует отчёт. В расчёт входят исходники
  структур данных и сериализации; main.cpp, тесты и бенчмарк исключены.
  Порог из методички — не менее 85% покрытия строк.

BENCHMARK:
  ./build/lr3_benchmark
  Для отдельного оптимизированного запуска:
  cmake -S . -B build-release -DENABLE_COVERAGE=OFF -DCMAKE_BUILD_TYPE=Release
  cmake --build build-release -j4
  ./build-release/lr3_benchmark
  Время зависит от процессора, сборки и состояния системы.

ЛИНТЕР C++:
  cmake --build build --target lint
  Если clang-tidy не установлен, установить пакет clang-tidy и повторить сборку.

GO: ТЕСТЫ И HTML-ПОКРЫТИЕ:
  cd go
  go run ./cmd/demo
  go test ./...
  go test -coverprofile=coverage.out ./...
  go tool cover -html=coverage.out -o coverage.html
  go vet ./...
  Открыть go/coverage.html в браузере.
  Также доступны цели из корня CMake: go_test, go_coverage, go_lint.

СЕРИАЛИЗАЦИЯ:
  C++ сохраняет данные в бинарном формате (файлы имеют сигнатуру и проверку размера).
  Go сохраняет данные в текстовом JSON-формате.
  Методы загрузки заменяют содержимое объекта, а не добавляют данные поверх старых.

UML:
  docs/uml_classes.puml — исходный файл диаграммы классов.
  Его можно открыть в PlantUML или использовать для создания изображения диаграммы.

Примечание:
  Файлы build/ и временные отчёты можно пересоздать командами выше.
  Бенчмарк — отдельный замер производительности; его время не является постоянной величиной.

ОСОБЕННОСТЬ РЕАЛИЗАЦИИ:
  В C++ для выдачи последовательностей используется собственный шаблонный
  класс Buffer на динамическом массиве. Контейнер std::vector не используется.
  В проекте не используется тип long long.

ПРОВЕРКА ПРОЕКТА:
  Файл VERIFICATION.txt содержит результаты проверок и ограничения среды,
  в которой выполнялась проверка архива.
