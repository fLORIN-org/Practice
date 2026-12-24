# День 9 — Unreal Replication и RPC

Сетевой слой проекта должен считать сервер источником истины. В `APaperHero` или
`APlayerController` добавьте `UPROPERTY(ReplicatedUsing=OnRep_Health)`,
`GetLifetimeReplicatedProps` с `DOREPLIFETIME`, а покупку/атаку оформите как
`UFUNCTION(Server, Reliable)`. В `_Implementation` проверяйте цену, кулдаун и
право игрока до изменения `Health` или `Coins`. Визуальный эффект можно отправить
через `NetMulticast, Unreliable`.

Проверка из сайта для лабораторной 3:

1. Запустить PIE с двумя клиентами.
2. Изменить здоровье только через server RPC.
3. Убедиться, что `OnRep_Health` обновляет HUD обоих клиентов.
4. Сохранить Output Log и скриншот в `docs/defense/journal.md`.

Кодовые заготовки страницы day-09 намеренно не подключены к карте автоматически,
пока не выполнен PIE-тест.
