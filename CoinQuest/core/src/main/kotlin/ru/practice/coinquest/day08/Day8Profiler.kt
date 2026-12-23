package ru.practice.coinquest.day08

/** Простой профайлер участка кадра, пригодный для логирования в LibGDX. */
object Day8Profiler {
    data class Sample(val label: String, val milliseconds: Double)
    fun <T> measure(label: String, block: () -> T): Pair<T, Sample> {
        val start = System.nanoTime()
        val result = block()
        val elapsed = (System.nanoTime() - start) / 1_000_000.0
        return result to Sample(label, elapsed)
    }
}
