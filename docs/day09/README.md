# День 9 — сети и Git

Цель дня — научиться отделять клиентский ввод от серверного состояния и подготовить
репозиторий к совместной работе. Страница `day-09.html` доступна на сайте.

## Лабораторная 1. Авторитетный сервер

Для каждого проекта выберите одно действие, например покупку, рывок или изменение
здоровья. Клиент отправляет только запрос. Сервер проверяет игрока, типы данных,
границы, право на действие и кулдаун. Клиентское значение Coins/Score/Health не
может напрямую изменить состояние.

Готовые материалы:

- Roblox — `RobloxQuest/src/ServerScriptService/Day09Network.server.lua` и
  `RobloxQuest/src/StarterPlayerScripts/Day09Network.client.lua`.
- Godot — `scenes/Day9Authority.cs` и план ENet/RPC в этом документе.
- Unreal — `PaperPractice/docs/day09/unreal.md`.
- LibGDX — `CoinQuest/core/src/main/kotlin/ru/practice/coinquest/day09/Day9Networking.kt`.

## Лабораторная 2. RPC и репликация

- Godot — запустить ENet host и client, проверить `@rpc` и подключение peer.
- Unreal — проверить `ReplicatedUsing`, `DOREPLIFETIME` и Server RPC в PIE с двумя клиентами.
- Roblox — проверить RemoteEvent и RemoteFunction в Server & Clients.
- LibGDX — описать пакет запроса, авторитетный snapshot и ограничение частоты.

## Лабораторная 3. Git, конфликт и LFS

```bash
git switch -c feature/day09
# сделать небольшой коммит
git fetch origin
git merge origin/main
# либо git rebase origin/main
git status
git log --oneline --graph --decorate -n 10
```

При конфликте исправьте маркеры, выполните `git add` и завершите merge/rebase.
Для больших бинарных файлов подключите Git LFS, затем проверьте `git lfs ls-files`.
В репозитории есть корневой `.gitattributes` с правилами для игровых ассетов.

### Критерии готовности

- сервер меняет состояние после валидного запроса;
- неверные типы, диапазон и частые запросы отклоняются;
- есть описание репликации или RPC для выбранного движка;
- история Git и правила ассетов проверены командами.

Два клиента и сетевой runtime считаются выполненными только после сохранения лога,
скриншота и команды запуска в `docs/defense/journal.md`.
