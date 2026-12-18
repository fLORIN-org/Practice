package ru.practice.coinquest

import com.badlogic.gdx.graphics.g2d.SpriteBatch
import com.badlogic.gdx.physics.box2d.*

class Enemy(world: World, private val left: Float, private val right: Float, y: Float, private val assets: Assets) {
    val body: Body = world.createBody(BodyDef().apply {
        type = BodyDef.BodyType.KinematicBody
        position.set(left, y)
    })
    private var direction = 1f
    private var timer = 0f
    private val a = assets.region("enemy_a")
    private val b = assets.region("enemy_b")
    init {
        body.userData = this
        val shape = PolygonShape()
        shape.setAsBox(0.43f, 0.38f)
        body.createFixture(FixtureDef().apply { this.shape = shape; isSensor = true })
        shape.dispose()
    }
    fun update(dt: Float) {
        if (body.position.x >= right) direction = -1f
        if (body.position.x <= left) direction = 1f
        body.setLinearVelocity(direction * 2.6f, 0f)
        timer += dt
    }
    fun draw(batch: SpriteBatch) {
        val p = body.position
        batch.draw(if ((timer * 6).toInt() % 2 == 0) a else b, p.x - 0.53f, p.y - 0.42f, 1.06f, 0.90f)
    }
}
