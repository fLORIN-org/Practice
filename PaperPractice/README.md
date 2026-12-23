# PaperPractice — дни 3, 4 и материалы дня 8

2D-платформер на Unreal Engine 5.9, C++ и Paper2D.

## День 3

Сделаны PaperSprite/Flipbook Idle-Run-Jump, ортографическая камера, Enhanced Input, герой, здоровье, монеты, патрульный враг и карта `L_Practice`. Управление: A/D или стрелки, пробел — прыжок.

## День 4

Добавлены UMG HUD, счёт, здоровье, атака, урон, рестарт, Niagara/Sound Cue заготовки, повторное появление монет и Shipping-конфигурация. Реальные PIE/Shipping/профилирование подтверждаются только локальным запуском Unreal.

## День 8

`Source/PaperPractice/Day08Patterns.h` содержит переносимые заготовки State, Observer, Object Pool, dot/cross/lerp и измерения профайлера. `Day08.md` описывает core loop, баланс и план проверки. Компоненты добавлены отдельно, чтобы не ломать существующую карту.

## Запуск

Откройте `PaperPractice.uproject` в Unreal Engine 5.9, соберите Development Editor и запустите PIE. Результат внесите в `docs/defense/journal.md`.
