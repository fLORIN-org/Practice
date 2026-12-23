# День 8 — CoinQuest (LibGDX + Kotlin)

В проект добавлены переносимые заготовки, которые можно использовать в игровом цикле:

- `Day8StateMachine` и `Day8State` — State-паттерн;
- `Day8Event` — Observer через события;
- `Day8Pool` — Object Pool с обязательным reset перед возвратом;
- `Day8Math` — dot, cross, lerp и smoothStep;
- `Day8Profiler` — замер времени участка кода;
- `Day8Balance` — расчёт DPS и TTK для балансировки.

Исходники находятся в `CoinQuest/core/src/main/kotlin/ru/practice/coinquest/day08/`.
Модули не меняют существующий игровой уровень автоматически: после локального запуска их можно подключить к `Main`/HUD и зафиксировать реальные цифры профилирования в `docs/defense/journal.md`.
