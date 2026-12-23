# Аудит соответствия Practice заданиям Practika-3k

Дата проверки: 23.12.2026.

## Источники

Проверены главная страница практики и страницы дней 1–8:

- https://yaroslavrychikin-crypto.github.io/Practika-3k/
- https://yaroslavrychikin-crypto.github.io/Practika-3k/day-01.html
- https://yaroslavrychikin-crypto.github.io/Practika-3k/day-02.html
- https://yaroslavrychikin-crypto.github.io/Practika-3k/day-03.html
- https://yaroslavrychikin-crypto.github.io/Practika-3k/day-04.html
- https://yaroslavrychikin-crypto.github.io/Practika-3k/day-05.html
- https://yaroslavrychikin-crypto.github.io/Practika-3k/day-06.html
- https://yaroslavrychikin-crypto.github.io/Practika-3k/day-07.html
- https://yaroslavrychikin-crypto.github.io/Practika-3k/day-08.html

Главная страница заявляет десять дней, но `day-09.html` и `day-10.html` на момент проверки возвращают GitHub Pages 404. Поэтому требования этих двух дней нельзя подтвердить по опубликованным материалам и они не помечаются как выполненные.

## Найденные расхождения и исправления

### День 1 — Godot + C#

- На сайте указаны Godot 4.5 .NET и .NET SDK 8, а текущий проект использует более новую установленную конфигурацию Godot/.NET.
- В исходном репозитории был только пресет Windows Desktop. Добавлены пресеты Linux/X11 и Web в `export_presets.cfg`.
- Совместимость Web-экспорта C# требует отдельной локальной сборки и не считается подтверждённой только наличием пресета.

### День 2 — физика, враги, HUD и игровой цикл

- В проекте уже присутствуют слои, тайловые коллизии, ящик, шипы, враги, здоровье, предметы и HUD.
- В `scenes/GameState.cs` добавлены явные состояния `Playing`, `Won`, `Lost`; прежние значения сохранены для совместимости.
- Добавлены учебные `scenes/Bullet.cs` и `scenes/BulletPool.cs` для Object Pool.
- BulletPool является отдельным примером и не подключён к уровню автоматически. Runtime-проверка пула требует запуска Godot .NET.

### Дни 3–4 — Unreal Paper2D + C++

- В `PaperPractice` присутствуют исходники, ассеты Paper2D, HUD/UMG, эффекты и конфигурация проекта.
- PIE, Niagara, звук, Shipping-пакет и оптимизацию необходимо подтверждать логами и скриншотами из Unreal Editor. GitHub-файлы сами по себе не доказывают запуск.

### День 5 — LibGDX + Kotlin

- Проект `CoinQuest` присутствует вместе с Kotlin/Gradle, Box2D, HUD и ассетами.
- Фактическую Gradle-сборку, JAR и Windows EXE нужно подтвердить локальным запуском и сохранить лог/скриншот.

### Дни 6–7 — Roblox Studio + Luau

- В `RobloxQuest` присутствуют сцена и Luau-скрипты для RemoteEvent, серверной логики, HUD, прогресса и NPC.
- Публикацию, F5/F7 с двумя клиентами, DataStore и поведение в Roblox Studio нельзя подтвердить по текстовым исходникам и бинарному `.rbxl` без локального запуска.

### День 8 — паттерны, баланс и профилирование

- Добавлены отдельные учебные модули в `RobloxQuest/src/ReplicatedStorage/Day08/`: `State.lua`, `Observer.lua`, `ObjectPool.lua`, `MathUtils.lua`, `Profiler.lua`.
- Модули не подключены автоматически к сцене и должны быть перенесены/подключены в Roblox Studio перед заявлением о runtime-реализации.
- Профилирование, таблица баланса и плейтест требуют реального запуска и числовых измерений.

## Ограничения проверки

- В доступной среде не было Windows-проектов пользователя, Godot .NET, Unreal Editor и Roblox Studio.
- Поэтому не заявляются новые скриншоты, видео, профайлер-трейсы или успешные runtime-сборки.
- Все пункты, которым нужен запуск движка, отмечены как требующие локального подтверждения в `docs/defense/journal.md`.

## Чек-лист перед защитой

1. Запустить Godot .NET и сохранить лог сборки и скриншоты HUD/Game Over.
2. Запустить CoinQuest, проверить Gradle/JAR/EXE и сохранить доказательства.
3. Открыть Roblox Studio, проверить Explorer, Output, HUD и F7 с двумя клиентами.
4. Запустить Unreal PIE, проверить HUD, эффекты, звук и Shipping-пакет.
5. Записать честное видео core loop каждого доступного прототипа.
6. Заполнить `docs/defense/journal.md` датой, окружением и фактическими результатами.
7. Не считать дни 9–10 выполненными, пока на сайте не появятся доступные задания.
