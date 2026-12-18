package ru.practice.coinquest

import com.badlogic.gdx.graphics.g2d.Animation
import com.badlogic.gdx.graphics.g2d.SpriteBatch
import com.badlogic.gdx.graphics.g2d.TextureRegion
import com.badlogic.gdx.math.Vector2
import com.badlogic.gdx.physics.box2d.*

class Player(world: World, private val assets: Assets) {
    val body: Body = world.createBody(BodyDef().apply {
        type = BodyDef.BodyType.DynamicBody
        position.set(2f, 2f)
        fixedRotation = true
        bullet = true
    })
    private val idle = Animation<TextureRegion>(0.35f, assets.region("player_idle_a"), assets.region("player_idle_b"))
    private val run = Animation<TextureRegion>(0.10f, assets.region("player_run_a"), assets.region("player_run_b"), assets.region("player_run_c"), assets.region("player_run_d"))
    private val airborne = assets.region("player_jump")
    var grounded = false
        private set
    private var facing = 1
    private var timer = 0f
    private var groundedHit = false
    private val start = Vector2()
    private val end = Vector2()
    private val groundRay = RayCastCallback { fixture, _, normal, _ ->
        if (fixture.body.userData == "ground" && normal.y > 0.5f) {
            groundedHit = true
            0f
        } else -1f
    }
    init {
        body.userData = this
        val shape = PolygonShape()
        shape.setAsBox(0.33f, 0.45f)
        body.createFixture(FixtureDef().apply {
            this.shape = shape
            density = 1f
            friction = 0f
        })
        shape.dispose()
    }
    fun updateGround(world: World) {
        groundedHit = false
        val p = body.position
        for (i in -1..1) {
            val x = p.x + i * 0.26f
            start.set(x, p.y - 0.37f)
            end.set(x, p.y - 0.57f)
            world.rayCast(groundRay, start, end)
        }
        grounded = groundedHit && body.linearVelocity.y <= 0.5f
    }
    fun update(axis: Float, jump: Boolean, dt: Float) {
        if (axis != 0f) facing = if (axis > 0f) 1 else -1
        val vy = body.linearVelocity.y
        body.setLinearVelocity(axis * 7f, vy)
        if (jump && grounded) {
            body.setLinearVelocity(axis * 7f, 10.1f)
            grounded = false
            assets.jump.play(0.35f)
        }
        timer += dt
    }
    fun draw(batch: SpriteBatch, blink: Boolean) {
        if (blink) batch.setColor(1f, 0.48f, 0.40f, 0.65f)
        val frame = if (!grounded) airborne else if (kotlin.math.abs(body.linearVelocity.x) > 0.1f) run.getKeyFrame(timer, true) else idle.getKeyFrame(timer, true)
        val p = body.position
        if (facing == 1) batch.draw(frame, p.x - 0.53f, p.y - 0.45f, 1.06f, 1.06f)
        else batch.draw(frame, p.x + 0.53f, p.y - 0.45f, -1.06f, 1.06f)
        batch.setColor(1f, 1f, 1f, 1f)
    }
}
