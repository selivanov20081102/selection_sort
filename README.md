# selection_sort

Лабораторная работа № 6 «Сортировка выбором» (Алгоритмизация и программирование).

Два решения одной задачи: наивное («грубая сила») и метод уменьшения размера задачи
(рекурсия), с замерами времени и числа операций.

Модули: `selection_sort` (решения), `array_io` (ввод и вывод), `benchmark` (замеры).

## Сборка и запуск

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel $(nproc)
ctest --test-dir build --output-on-failure
./build/selection_sort
```
