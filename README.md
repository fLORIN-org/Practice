# Учебная практика по разработке игр

Репозиторий содержит результаты практики по четырём технологиям: Godot + C#, Unreal Paper2D + C++, LibGDX + Kotlin и Roblox + Luau.

## Что сделано по дням

### День 1 — Godot: основы 2D
Создан проект Godot .NET: структура `res://`, сцена игрока, AnimatedSprite2D, CollisionShape2D, Input Map и движение в четырёх направлениях. Добавлены idle/run-анимации, разворот спрайта и профили экспорта Windows, Linux/X11 и Web.

### День 2 — Godot: физика, враги и HUD
Добавлены TileMap-коллизии, физические слои, сундук/ящик, шипы, стоящий и патрулирующий враги, здоровье, щит, урон, неуязвимость, монеты и предметы. Сделаны HUD, меню, пауза, Game Over и сенсорные кнопки. Добавлены `GameState`, `Bullet.cs` и `BulletPool.cs` как пример State/Object Pool.

### День 3 — Unreal Paper2D: платформер
Создан `PaperPractice`: PaperSprite/Flipbook-анимации, ортографическая камера, Enhanced Input, герой, монеты, противник, здоровье и уровень `L_Practice`.

### День 4 — Unreal: UMG, эффекты и сборка
Добавлены HUD на UMG, счёт, здоровье, атака, урон, Niagara/Sound Cue заготовки, рестарт и Shipping-конфигурация. Оптимизации и упаковка требуют локального подтверждения в Unreal Editor.

### День 5 — LibGDX + Kotlin
Создан `CoinQuest`: Box2D-физика, платформы, монеты, враги, анимации, TexturePacker, AssetManager, Scene2D HUD, звук, пауза, победа/поражение и Gradle-задачи сборки.

### День 6 — Roblox: клиент и сервер
Создан `RobloxQuest`: Workspace, ServerScriptService, ReplicatedStorage, ModuleScript, Script/LocalScript, RemoteEvent и серверная смена цвета блока с кулдауном.

### День 7 — Roblox: прогресс и UI
Добавлены leaderstats Coins/Score/Time, DataStore-логика, HUD, магазин рывка, уведомления, ColorBlock2 и NPC с PathfindingService. Публикация и F5/F7 требуют проверки в Roblox Studio.

### День 8 — все проекты
Для Godot, Unreal, LibGDX и Roblox добавлены материалы State, Observer, Object Pool, dot/cross/интерполяции, профилирования, core loop и баланса. Исходники и инструкции находятся в `scenes/Day8*.cs`, `PaperPractice/Source/PaperPractice/Day08Patterns.h`, `CoinQuest/core/src/main/kotlin/ru/practice/coinquest/day08/Day8*.kt`, `RobloxQuest/src/ReplicatedStorage/Day08/` и `docs/day08/`.

### День 9 — сети и Git
Добавлены учебные материалы по authoritative server, RemoteEvent/RemoteFunction, RPC/репликации, веткам Git, merge/rebase, Git LFS и .gitignore в `docs/day09/`. Страница day-09 доступна на сайте. В репозитории добавлены сетевые заготовки для всех четырёх проектов, но runtime-тест с двумя клиентами требует запуска соответствующего редактора.

### День 10 — защита
Подготовлена одна презентация на 10–15 минут с запуском проекта на экране. Чек-листы сборки, вопросы по коду, Git-история и журнал находятся в `docs/day10/` и `docs/defense/`. Скриншоты, видео и логи нужно получить локальным запуском.

## Запуск

- Godot: открыть корневой `project.godot` в Godot .NET и нажать F6/F5.
- LibGDX: `cd CoinQuest && .\gradlew.bat lwjgl3:run`.
- Roblox: открыть `RobloxQuest/RobloxQuest.rbxl` в Roblox Studio.
- Unreal: открыть `PaperPractice/PaperPractice.uproject` в Unreal Engine 5.9.

Задания: [день 8](docs/day08/README.md), [день 9](docs/day09/README.md), [день 10](docs/day10/README.md). Подробные ограничения и расхождения: [docs/audit.md](docs/audit.md). Журнал локальной проверки: [docs/defense/journal.md](docs/defense/journal.md). Runtime и сборки считаются подтверждёнными только после записи результата в журнал.
