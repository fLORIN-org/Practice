package ru.practice.coinquest.day08

/** Математика игрового цикла: dot/cross и линейная интерполяция. */
object Day8Math {
    fun dot(ax: Float, ay: Float, bx: Float, by: Float): Float = ax * bx + ay * by
    fun cross(ax: Float, ay: Float, bx: Float, by: Float): Float = ax * by - ay * bx
    fun lerp(from: Float, to: Float, alpha: Float): Float =
        from + (to - from) * alpha.coerceIn(0f, 1f)
    fun smoothStep(from: Float, to: Float, alpha: Float): Float {
        val t = alpha.coerceIn(0f, 1f)
        return lerp(from, to, t * t * (3f - 2f * t))
    }
}
