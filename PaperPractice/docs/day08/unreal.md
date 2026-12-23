# Unreal Day 8

Реализация паттернов находится в `Source/PaperPractice/Day08Patterns.h`.

- `Lerp`, `Dot2D`, `Cross2D` — интерполяция и векторная математика.
- `IState` и `FStateMachine` — State.
- `IObserver` и `FEventSubject` — Observer.
- `TObjectPool<T>` — повторное использование объектов.
- `FBalanceMetrics` — расчёт TTK через DPS и здоровье врага.

Для проверки в Unreal используйте PIE, `stat unit`, `stat fps` и Unreal Insights. Результаты замеров занесите в `docs/defense/journal.md`. Runtime не считается подтверждённым, пока не сохранён лог запуска.
