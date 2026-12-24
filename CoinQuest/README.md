# CoinQuest — день 5 и материалы дня 8

Платформер на Kotlin + LibGDX 1.14.2. Игрок двигается по платформам, собирает монеты и избегает врагов.

## Что сделано в день 5

- Box2D: платформы, динамический игрок, сенсоры монет и урон.
- Idle/run/jump-анимации, TexturePacker-атлас и AssetManager.
- Scene2D HUD, пауза, победа/поражение, звук и музыка.
- Gradle-задачи запуска, JAR и Windows-пакета.

## День 8

Добавлены `Day8Patterns.kt` (State, Observer, Object Pool), `Day8Math.kt` (dot, cross, lerp, smoothStep), `Day8Profiler.kt` и `Day8Balance.kt` (DPS/TTK). Эти модули предназначены для подключения к gameplay и объяснения на защите; локальный Gradle/runtime тест ещё нужно записать в журнал. Полное задание находится в [docs/day08](../docs/day08/README.md).

## День 9

`Day9Networking.kt` содержит проверку серверных запросов движения и ограничение частоты. Полное задание находится в [docs/day09](../docs/day09/README.md).

## Запуск

```powershell
.\gradlew.bat lwjgl3:run
.\gradlew.bat lwjgl3:jar
```

Управление: A/D или стрелки — движение, Space/W/Up — прыжок, Esc — пауза, R — рестарт, F3 — физика.

Проверка сборки и медиа: `docs/defense/journal.md`.
