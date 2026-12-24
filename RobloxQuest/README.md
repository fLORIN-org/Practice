# RobloxQuest — дни 6–9

Проект Roblox Studio + Luau с серверной логикой и RemoteEvent.

## День 6

Собраны уровень, платформы, SpawnLocation, ColorBlock, GameConfig, ChangeColor, ColorServer и ColorClient. Сервер меняет цвет блока, а запрос клиента ограничен кулдауном.

## День 7

Добавлены leaderstats Coins/Score/Time, сохранение DataStore, HUD, магазин рывка, уведомления, ColorBlock2 и NPC с PathfindingService. Управление: WASD, Space, E/R, B — покупка, Q — рывок. Для DataStore нужен Studio Access to API Services.

## День 8

Добавлены core loop и баланс, State/Observer/Object Pool, MathUtils и Profiler в `src/ReplicatedStorage/Day08/`, а также Day08Controller и описание в `docs/day08/`. Модули подготовлены для подключения к Studio; FPS, F7 и DataStore считаются подтверждёнными только после локальной записи в журнал. Полное задание находится в [docs/day08](../docs/day08/README.md).

## День 9

`src/ServerScriptService/Day09Network.server.lua` и `src/StarterPlayerScripts/Day09Network.client.lua` показывают серверную проверку RemoteEvent и RemoteFunction. Проверяйте их через Server & Clients. Полное задание находится в [docs/day09](../docs/day09/README.md).

## Запуск

Откройте `RobloxQuest.rbxl` в Roblox Studio, включите API Services для DataStore и проверяйте F5/F7 Server & Clients. Публикацию и runtime-результаты внесите в `docs/defense/journal.md`.

## Исправления перед записью видео

- `ProgressServer.server.lua` создаёт `leaderstats` и для уже подключённого игрока.
- `Hud.client.lua` больше не зависает навсегда, если серверный скрипт запускается позже.
- `CoinServer.server.lua` расставляет монеты по периметру пола и по маршруту к платформам.
- `Chaser.server.lua` создаёт охотника, который преследует ближайшего игрока и наносит 15 урона раз в секунду на близкой дистанции.

В Roblox Studio эти файлы должны находиться как обычные `Script` в
`ServerScriptService` и `LocalScript` в `StarterGui`. После замены остановите
текущий Playtest и запустите F5 заново.
