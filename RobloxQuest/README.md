# RobloxQuest — день 6

- Учебная 3D-сцена Roblox Studio на Luau: площадка, три платформы, лестница из трёх частей, два цветных блока и точка появления.
- Откройте сохранённый файл `RobloxQuest.rbxl` в Studio, нажмите F5; WASD — движение, Space — прыжок.
- E меняет цвет ColorBlock, Q — ColorBlock2. Цвет вычисляется сервером, а не клиентом.
- GameConfig и два RemoteEvent расположены в ReplicatedStorage; ColorServer и общий ColorLogic — в ServerScriptService; ColorClient — в StarterPlayerScripts.
- Сервер ограничивает запросы каждого игрока интервалом 0,5 с; отклонённые запросы отображаются в Output.
- F7: Server & Clients, 2 клиента; убедитесь, что смену цвета видят оба. Исходники скриптов находятся в `src`.
- Проверка в Studio, сохранение локального .rbxl и облачной версии, скриншоты сцены и Explorer выполняются после импорта.
