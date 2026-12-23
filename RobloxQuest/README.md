# RobloxQuest — день 7
Roblox Studio + Luau. Добавлены серверные монеты, leaderstats Coins/Score/Time, DataStore-сохранение, HUD ScreenGui, покупка и использование рывка, уведомления и NPC с PathfindingService.
Управление: WASD, Space, E/Q из дня 6, B купить рывок за 50 монет, Q использовать рывок.
Для DataStore включите Game Settings → Security → Enable Studio Access to API Services. Сохраните место и тестируйте через F5.
Исходники находятся в src. Проверка публикации и доступа DataStore выполняется в Roblox Studio.

## День 8 — Дизайн, баланс и профилирование

- Описан игровой цикл и баланс проекта.
- Добавлены состояния Playing и Won.
- Реализованы отдельные цветовые циклы для ColorBlock и ColorBlock2.
- Добавлены подбор, возрождение и сохранение Coins и Score.
- Реализована покупка рывка за Coins.
- Рывок работает при удержании Q после покупки.
- Добавлен профайлер FPS и времени кадра.
- Проверена игра в Roblox Studio через F5 и режим Server and Clients.
