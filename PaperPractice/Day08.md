# День 8: паттерны и баланс в Unreal

Файл [Day08Patterns.h](../Source/PaperPractice/Day08Patterns.h) содержит безопасные переиспользуемые заготовки без UObject-регистрации, поэтому он не меняет текущую сцену сам по себе.

## Что реализовано

- Векторы: `Dot2D`, `Cross2D` и интерполяция `Lerp`.
- State: `IState` и `FStateMachine`.
- Observer: `IObserver` и `FEventSubject`.
- Object Pool: шаблон `TObjectPool<T>` с переиспользованием объектов.
- Баланс: `FBalanceMetrics` и расчёт TTK.

## Как проверить в проекте

1. Подключить заголовок в нужный C++ класс.
2. Для замеров использовать консоль Unreal: `stat unit`, `stat fps` и Unreal Insights.
3. Сравнить время кадра до/после изменения и записать числа в `docs/defense/journal.md`.
4. Не считать runtime проверенным, пока не выполнен PIE-тест и не сохранён лог.

## Пример формулы

`TTK = здоровье врага / DPS игрока`. Например, 100 HP / 40 DPS = 2.5 секунды.
