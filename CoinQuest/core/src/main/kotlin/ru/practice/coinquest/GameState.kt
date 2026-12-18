package ru.practice.coinquest

sealed interface GameState {
    data object Playing : GameState
    data object Paused : GameState
    data object Won : GameState
    data object Lost : GameState
}
data class RunStats(val coins: Int, val total: Int, val health: Int)
object Rules {
    const val WIDTH = 48f
    const val HEIGHT = 22f
    const val VIEW_W = 20f
    const val VIEW_H = 11.25f
    const val STEP = 1f / 60f
    const val HP = 3
}
