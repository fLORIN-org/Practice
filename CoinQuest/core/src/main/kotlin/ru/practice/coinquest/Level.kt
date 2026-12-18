package ru.practice.coinquest

import com.badlogic.gdx.graphics.g2d.SpriteBatch
import com.badlogic.gdx.math.Vector2
import com.badlogic.gdx.physics.box2d.*
import com.badlogic.gdx.utils.Disposable
import kotlin.math.*

class Level(private val assets: Assets) : Disposable {
    private data class Platform(val x: Float, val y: Float, val w: Float, val h: Float)
    private class Coin(val body: Body) { var collected = false; var pending = false }
    private class Spark { var x = 0f; var y = 0f; var vx = 0f; var vy = 0f; var life = 0f }
    val world = World(Vector2(0f, -19f), true)
    private val platforms = arrayOf(
        Platform(0f, 0f, 48f, 1f),
        Platform(4f, 2.1f, 4f, .5f), Platform(9f, 3.9f, 4f, .5f),
        Platform(14f, 5.7f, 4f, .5f), Platform(19f, 7.5f, 4f, .5f),
        Platform(24f, 9.3f, 4f, .5f), Platform(29f, 11.1f, 4f, .5f),
        Platform(34f, 12.9f, 5f, .5f), Platform(40f, 14.7f, 5f, .5f),
        Platform(29f, 2.3f, 5f, .5f), Platform(37f, 3.8f, 6f, .5f)
    )
    val player: Player
    private val coins = ArrayList<Coin>()
    private val enemies = ArrayList<Enemy>()
    private val sparks = Array(80) { Spark() }
    private var sparkIndex = 0
    private var contacts = 0
    private var elapsed = 0f
    private var shield = 0f
    var health = Rules.HP
        private set
    var score = 0
        private set
    val total: Int get() = coins.size
    private val tile = assets.region("tile")
    private val soil = assets.region("soil")
    private val coinA = assets.region("coin_a")
    private val coinB = assets.region("coin_b")
    private val coinC = assets.region("coin_c")
    private val sparkTexture = assets.region("spark")
    init {
        for (p in platforms) {
            val body = world.createBody(BodyDef().apply {
                position.set(p.x + p.w / 2, p.y + p.h / 2)
            })
            body.userData = "ground"
            val shape = PolygonShape()
            shape.setAsBox(p.w / 2, p.h / 2)
            body.createFixture(shape, 0f)
            shape.dispose()
        }
        for (x in floatArrayOf(-.3f, Rules.WIDTH + .3f)) {
            val wall = world.createBody(BodyDef().apply { position.set(x, 11f) })
            val shape = PolygonShape()
            shape.setAsBox(.3f, 11f)
            wall.createFixture(shape, 0f)
            shape.dispose()
        }
        player = Player(world, assets)
        for (p in platforms) {
            if (p.y == 0f) {
                for (x in floatArrayOf(3.2f, 12f, 22f, 31f, 45f)) addCoin(x, 1.8f)
            } else {
                addCoin(p.x + p.w * .5f, p.y + p.h + .7f)
            }
        }
        enemies.add(Enemy(world, 9f, 18f, 1.42f, assets))
        enemies.add(Enemy(world, 24f, 30f, 1.42f, assets))
        enemies.add(Enemy(world, 38f, 46f, 1.42f, assets))
        enemies.add(Enemy(world, 34.6f, 38.3f, 13.82f, assets))
        world.setContactListener(object : ContactListener {
            private fun other(c: Contact): Any? {
                val a = c.fixtureA.body.userData
                val b = c.fixtureB.body.userData
                return if (a === player) b else if (b === player) a else null
            }
            override fun beginContact(c: Contact) {
                when (val target = other(c)) {
                    is Coin -> if (!target.collected) target.pending = true
                    is Enemy -> contacts++
                }
            }
            override fun endContact(c: Contact) {
                if (other(c) is Enemy) contacts = (contacts - 1).coerceAtLeast(0)
            }
            override fun preSolve(c: Contact, old: Manifold) {}
            override fun postSolve(c: Contact, impulse: ContactImpulse) {}
        })
    }
    private fun addCoin(x: Float, y: Float) {
        val body = world.createBody(BodyDef().apply { position.set(x, y) })
        val circle = CircleShape().apply { radius = .32f }
        body.createFixture(FixtureDef().apply { shape = circle; isSensor = true })
        circle.dispose()
        val coin = Coin(body)
        body.userData = coin
        coins.add(coin)
    }
    private fun burst(x: Float, y: Float) {
        for (i in 0 until 10) {
            val s = sparks[sparkIndex]
            sparkIndex = (sparkIndex + 1) % sparks.size
            val angle = i * 0.6283185f
            s.x = x; s.y = y
            s.vx = cos(angle) * 2.6f; s.vy = sin(angle) * 2.6f + 1.5f
            s.life = .45f
        }
    }
    fun step(axis: Float, jump: Boolean) {
        val dt = Rules.STEP
        elapsed += dt
        shield = max(0f, shield - dt)
        player.updateGround(world)
        player.update(axis, jump, dt)
        for (enemy in enemies) enemy.update(dt)
        world.step(dt, 6, 2)
        for (coin in coins) {
            if (coin.pending && !coin.collected) {
                val p = coin.body.position
                burst(p.x, p.y)
                coin.collected = true
                coin.pending = false
                score++
                assets.coin.play(.4f)
                world.destroyBody(coin.body)
            }
        }
        if (contacts > 0 && shield <= 0f) {
            health = (health - 1).coerceAtLeast(0)
            shield = 1.3f
            assets.hit.play(.45f)
            player.body.setLinearVelocity(0f, 4f)
        }
        if (player.body.position.y < -2f) health = 0
        for (s in sparks) {
            if (s.life <= 0f) continue
            s.life -= dt; s.x += s.vx * dt; s.y += s.vy * dt; s.vy -= 7f * dt
        }
    }
    fun draw(batch: SpriteBatch) {
        for (p in platforms) {
            var x = p.x
            while (x < p.x + p.w) {
                val w = min(1f, p.x + p.w - x)
                if (p.h > .51f) batch.draw(soil, x, p.y, w, p.h - .5f)
                batch.draw(tile, x, p.y + max(0f, p.h - .5f), w, min(p.h, .5f))
                x += 1f
            }
        }
        for (coin in coins) {
            if (coin.collected) continue
            val p = coin.body.position
            val frame = when ((elapsed * 6).toInt() % 4) {
                0 -> coinA; 2 -> coinC; else -> coinB
            }
            batch.draw(frame, p.x - .38f, p.y - .38f + sin(elapsed * 4f + p.x) * .06f, .76f, .76f)
        }
        for (enemy in enemies) enemy.draw(batch)
        player.draw(batch, shield > 0f && (shield * 12f).toInt() % 2 == 0)
        for (s in sparks) {
            if (s.life <= 0f) continue
            batch.setColor(1f, 1f, 1f, (s.life / .45f).coerceIn(0f, 1f))
            batch.draw(sparkTexture, s.x - .09f, s.y - .09f, .18f, .18f)
        }
        batch.setColor(1f, 1f, 1f, 1f)
    }
    override fun dispose() = world.dispose()
}
