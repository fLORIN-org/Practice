package ru.practice.coinquest.day08

/** Балансируемые параметры core loop CoinQuest. */
data class Day8Balance(
    val playerDamage: Float = 10f,
    val shotsPerSecond: Float = 4f,
    val enemyHealth: Float = 100f,
    val enemyDps: Float = 8f,
    val playerHealth: Float = 100f
) {
    val playerDps: Float get() = playerDamage * shotsPerSecond
    val enemyTtkSeconds: Float get() = enemyHealth / playerDps.coerceAtLeast(0.01f)
    val playerTtkSeconds: Float get() = playerHealth / enemyDps.coerceAtLeast(0.01f)
}
