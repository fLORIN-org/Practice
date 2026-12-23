package ru.practice.coinquest.day08

/** Минимальный State-паттерн для игровых состояний. */
interface Day8State {
    fun enter() {}
    fun exit() {}
    fun update(delta: Float)
}

class Day8StateMachine(initial: Day8State) {
    private var current: Day8State = initial
    fun change(next: Day8State) {
        current.exit()
        current = next
        current.enter()
    }
    fun update(delta: Float) = current.update(delta)
}

/** Observer без аллокаций на событие: подписчики вызываются по очереди. */
class Day8Event<T> {
    private val listeners = mutableListOf<(T) -> Unit>()
    fun subscribe(listener: (T) -> Unit) { listeners += listener }
    fun emit(value: T) { listeners.toList().forEach { it(value) } }
}

/** Object Pool: сбрасывает объект перед повторной выдачей. */
class Day8Pool<T>(private val factory: () -> T, private val reset: (T) -> Unit) {
    private val free = ArrayDeque<T>()
    fun obtain(): T = if (free.isEmpty()) factory() else free.removeFirst()
    fun release(value: T) {
        reset(value)
        free.addLast(value)
    }
    val available: Int get() = free.size
}
