package ru.practice.coinquest.day09

/** Payload sent by a client. The server validates it before applying movement. */
data class MoveRequest(val sequence: Int, val dx: Float, val dy: Float)

data class AuthoritativeSnapshot(val sequence: Int, val x: Float, val y: Float)

class Day9ServerAuthority(
    private val maxAxis: Float = 1f,
    private val maxRequestsPerSecond: Int = 30
) {
    private var windowStartMs = Long.MIN_VALUE
    private var requestsInWindow = 0

    fun validate(request: MoveRequest, nowMs: Long): Boolean {
        if (windowStartMs == Long.MIN_VALUE || nowMs - windowStartMs >= 1_000L) {
            windowStartMs = nowMs
            requestsInWindow = 0
        }
        if (requestsInWindow >= maxRequestsPerSecond) return false
        if (!request.dx.isFinite() || !request.dy.isFinite()) return false
        if (kotlin.math.abs(request.dx) > maxAxis || kotlin.math.abs(request.dy) > maxAxis) return false
        requestsInWindow++
        return true
    }
}
