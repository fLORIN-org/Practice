package ru.practice.coinquest

import com.badlogic.gdx.ApplicationAdapter
import com.badlogic.gdx.Gdx
import com.badlogic.gdx.Input
import com.badlogic.gdx.InputAdapter
import com.badlogic.gdx.InputMultiplexer
import com.badlogic.gdx.graphics.OrthographicCamera
import com.badlogic.gdx.graphics.g2d.BitmapFont
import com.badlogic.gdx.graphics.g2d.SpriteBatch
import com.badlogic.gdx.graphics.g2d.TextureRegion
import com.badlogic.gdx.physics.box2d.Box2D
import com.badlogic.gdx.physics.box2d.Box2DDebugRenderer
import com.badlogic.gdx.utils.ScreenUtils
import com.badlogic.gdx.utils.viewport.FitViewport
import kotlin.math.*

class Main : ApplicationAdapter() {
    private lateinit var assets: Assets
    private lateinit var batch: SpriteBatch
    private lateinit var font: BitmapFont
    private lateinit var hud: Hud
    private lateinit var background: TextureRegion
    private lateinit var debugRenderer: Box2DDebugRenderer
    private val camera = OrthographicCamera()
    private val viewport = FitViewport(Rules.VIEW_W, Rules.VIEW_H, camera)
    private val loadingCamera = OrthographicCamera()
    private var level: Level? = null
    private var state: GameState = GameState.Playing
    private var accumulator = 0f
    private var jumpQueued = false
    private var restartQueued = false
    private var debug = false
    private var metricsTimer = 0f
    private var shownCoins = -1
    private var shownHealth = -1
    private var shownTotal = -1

    override fun create() {
        Gdx.app.log("CoinQuest", "create")
        Box2D.init()
        batch = SpriteBatch()
        font = BitmapFont()
        assets = Assets()
        assets.queue()
        debugRenderer = Box2DDebugRenderer()
        hud = Hud(::togglePause) { restartQueued = true }
        val input = object : InputAdapter() {
            override fun keyDown(keycode: Int): Boolean {
                when (keycode) {
                    Input.Keys.ESCAPE -> togglePause()
                    Input.Keys.SPACE, Input.Keys.UP, Input.Keys.W -> if (state == GameState.Playing) jumpQueued = true
                    Input.Keys.R -> restartQueued = true
                    Input.Keys.F3 -> debug = !debug
                    else -> return false
                }
                return true
            }
        }
        Gdx.input.inputProcessor = InputMultiplexer(hud.stage, input)
        resize(Gdx.graphics.width, Gdx.graphics.height)
    }
    private fun togglePause() {
        if (level == null) return
        state = when (state) {
            GameState.Playing -> GameState.Paused
            GameState.Paused -> GameState.Playing
            GameState.Won, GameState.Lost -> state
        }
        accumulator = 0f
        jumpQueued = false
        hud.state(state)
        if (state == GameState.Playing) assets.music.play() else assets.music.pause()
    }
    private fun restart() {
        level?.dispose()
        level = Level(assets)
        state = GameState.Playing
        camera.position.set(Rules.VIEW_W / 2f, Rules.VIEW_H / 2f, 0f)
        camera.update()
        accumulator = 0f; jumpQueued = false; restartQueued = false
        shownCoins = -1; shownHealth = -1; shownTotal = -1
        hud.state(state)
        assets.music.play()
    }
    override fun render() {
        val dt = Gdx.graphics.deltaTime.coerceIn(0f, 0.05f)
        ScreenUtils.clear(0.035f, 0.065f, 0.11f, 1f)
        if (level == null) {
            if (!assets.update()) {
                Gdx.gl.glViewport(0, 0, Gdx.graphics.backBufferWidth, Gdx.graphics.backBufferHeight)
                batch.projectionMatrix = loadingCamera.combined
                batch.begin()
                font.draw(batch, "Loading CoinQuest... ${(assets.progress * 100).toInt()}%", 24f, 50f)
                batch.end()
                return
            }
            assets.finish()
            background = assets.region("background")
            restart()
        }
        if (restartQueued) restart()
        val current = level ?: return
        if (state == GameState.Playing) {
            val left = Gdx.input.isKeyPressed(Input.Keys.A) || Gdx.input.isKeyPressed(Input.Keys.LEFT)
            val right = Gdx.input.isKeyPressed(Input.Keys.D) || Gdx.input.isKeyPressed(Input.Keys.RIGHT)
            val axis = (if (right) 1f else 0f) - (if (left) 1f else 0f)
            accumulator += dt
            var steps = 0
            while (accumulator >= Rules.STEP && steps < 5) {
                current.step(axis, jumpQueued)
                jumpQueued = false
                accumulator -= Rules.STEP
                steps++
                state = when {
                    current.health <= 0 -> GameState.Lost
                    current.score == current.total -> GameState.Won
                    else -> GameState.Playing
                }
                if (state != GameState.Playing) { accumulator = 0f; assets.music.pause(); break }
            }
            val p = current.player.body.position
            val smoothing = 1f - exp(-8f * dt)
            val x = p.x.coerceIn(Rules.VIEW_W / 2f, Rules.WIDTH - Rules.VIEW_W / 2f)
            val y = (p.y + 2f).coerceIn(Rules.VIEW_H / 2f, Rules.HEIGHT - Rules.VIEW_H / 2f)
            camera.position.x += (x - camera.position.x) * smoothing
            camera.position.y += (y - camera.position.y) * smoothing
            camera.update()
        }
        viewport.apply()
        batch.projectionMatrix = camera.combined
        batch.begin()
        batch.draw(background, camera.position.x - Rules.VIEW_W / 2f, camera.position.y - Rules.VIEW_H / 2f, Rules.VIEW_W, Rules.VIEW_H)
        current.draw(batch)
        batch.end()
        val calls = batch.renderCalls
        if (debug) debugRenderer.render(current.world, camera.combined)
        if (shownCoins != current.score || shownHealth != current.health || shownTotal != current.total) {
            shownCoins = current.score; shownHealth = current.health; shownTotal = current.total
            hud.sync(RunStats(shownCoins, shownTotal, shownHealth))
        }
        metricsTimer += dt
        if (metricsTimer >= 1f) { metricsTimer = 0f; hud.metrics(Gdx.graphics.framesPerSecond, calls) }
        hud.state(state)
        hud.stage.viewport.apply()
        hud.stage.act(dt)
        hud.stage.draw()
    }
    override fun resize(width: Int, height: Int) {
        if (width <= 0 || height <= 0) return
        viewport.update(width, height, false)
        loadingCamera.setToOrtho(false, width.toFloat(), height.toFloat())
        if (::hud.isInitialized) hud.stage.viewport.update(width, height, true)
    }
    override fun pause() {
        if (level != null && state == GameState.Playing) togglePause()
    }
    override fun resume() { Gdx.app.log("CoinQuest", "resume") }
    override fun dispose() {
        Gdx.app.log("CoinQuest", "dispose")
        Gdx.input.inputProcessor = null
        level?.dispose()
        if (::hud.isInitialized) hud.dispose()
        if (::debugRenderer.isInitialized) debugRenderer.dispose()
        if (::font.isInitialized) font.dispose()
        if (::batch.isInitialized) batch.dispose()
        if (::assets.isInitialized) assets.dispose()
    }
}
