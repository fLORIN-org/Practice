package ru.practice.coinquest

import com.badlogic.gdx.Gdx
import com.badlogic.gdx.graphics.Color
import com.badlogic.gdx.graphics.Pixmap
import com.badlogic.gdx.graphics.Texture
import com.badlogic.gdx.graphics.g2d.BitmapFont
import com.badlogic.gdx.graphics.g2d.TextureRegion
import com.badlogic.gdx.scenes.scene2d.Stage
import com.badlogic.gdx.scenes.scene2d.ui.*
import com.badlogic.gdx.scenes.scene2d.utils.ChangeListener
import com.badlogic.gdx.scenes.scene2d.Actor
import com.badlogic.gdx.scenes.scene2d.utils.Drawable
import com.badlogic.gdx.scenes.scene2d.utils.TextureRegionDrawable
import com.badlogic.gdx.utils.Disposable
import com.badlogic.gdx.utils.viewport.FitViewport

class Hud(onPause: () -> Unit, onRestart: () -> Unit) : Disposable {
    val stage = Stage(FitViewport(960f, 540f))
    private val skin = Skin()
    private val font = BitmapFont()
    private val coins: Label
    private val hp: ProgressBar
    private val status: Label
    private val fps: Label
    private val pauseButton: TextButton
    private val modal = Table()
    private val heading: Label
    private val message: Label
    private val resume: TextButton
    private var lastCoins = -1
    private var lastHp = -1
    private var lastTotal = -1
    private var currentState: GameState? = null
    init {
        val pixmap = Pixmap(1, 1, Pixmap.Format.RGBA8888)
        pixmap.setColor(Color.WHITE)
        pixmap.fill()
        val texture = Texture(pixmap)
        pixmap.dispose()
        skin.add("pixel-texture", texture)
        skin.add("font", font)
        val base = TextureRegionDrawable(TextureRegion(texture))
        fun tint(hex: String): Drawable = base.tint(Color.valueOf(hex))
        val background = tint("101d2dec")
        val barBack = tint("293c50")
        val barFill = tint("63d9a4")
        barBack.minHeight = 16f
        barFill.minHeight = 16f
        barFill.minWidth = 0f
        skin.add("default", Label.LabelStyle(font, Color.valueOf("e8f4f2")))
        skin.add("default", TextButton.TextButtonStyle(tint("285b65"), tint("347f78"), null, font).apply {
            over = tint("367d80")
            fontColor = Color.WHITE
        })
        skin.add("default-horizontal", ProgressBar.ProgressBarStyle(barBack, null).apply {
            knobBefore = barFill
        })
        fun button(text: String, action: () -> Unit): TextButton {
            return TextButton(text, skin).apply {
                addListener(object : ChangeListener() {
                    override fun changed(event: ChangeEvent, actor: Actor) = action()
                })
            }
        }
        val root = Table().apply { setFillParent(true); top(); pad(14f) }
        stage.addActor(root)
        val strip = Table().apply { this.background = background; pad(12f) }
        val brand = Label("COINQUEST  /  SKY RUINS", skin).apply { setFontScale(1.05f) }
        hp = ProgressBar(0f, Rules.HP.toFloat(), 1f, false, skin)
        coins = Label("COINS  0 / 0", skin).apply { color = Color.valueOf("ffda83") }
        status = Label("HEALTH  3/3", skin)
        fps = Label("", skin).apply { color = Color.valueOf("92adb9") }
        pauseButton = button("Pause   [Esc]", onPause)
        strip.add(brand).left().padRight(18f)
        strip.add(status).padRight(8f)
        strip.add(hp).width(92f).padRight(18f)
        strip.add(coins).expandX().left().padRight(10f)
        strip.add(fps).padRight(10f)
        strip.add(pauseButton).width(114f).height(34f)
        root.add(strip).growX()
        root.row()
        root.add().expand()
        root.row()
        root.add(Label("A / D or arrows: move     SPACE: jump     Collect every coin     F3: physics", skin)
            .apply { color = Color.valueOf("bed4dd") }).left().padBottom(4f)
        val overlay = Table().apply { setFillParent(true) }
        stage.addActor(overlay)
        overlay.add(modal).width(360f)
        modal.background = background
        modal.pad(26f)
        heading = Label("", skin).apply { setFontScale(2f); color = Color.valueOf("ffda83") }
        message = Label("", skin).apply { setWrap(true); setAlignment(com.badlogic.gdx.utils.Align.center) }
        resume = button("Resume", onPause)
        modal.add(heading).padBottom(16f).row()
        modal.add(message).width(290f).padBottom(22f).row()
        modal.add(resume).width(240f).height(38f).padBottom(8f).row()
        modal.add(button("Restart", onRestart)).width(240f).height(38f).padBottom(8f).row()
        modal.add(button("Exit") { Gdx.app.exit() }).width(240f).height(38f)
        modal.isVisible = false
    }
    fun sync(stats: RunStats) {
        if (stats.coins != lastCoins || stats.total != lastTotal) {
            lastCoins = stats.coins; lastTotal = stats.total
            coins.setText("COINS  ${stats.coins} / ${stats.total}")
        }
        if (stats.health != lastHp) {
            lastHp = stats.health
            hp.value = stats.health.toFloat()
            status.setText("HEALTH  ${stats.health}/${Rules.HP}")
        }
    }
    fun metrics(fpsValue: Int, calls: Int) { fps.setText("$fpsValue FPS / $calls DC") }
    fun state(state: GameState) {
        if (state == currentState) return
        currentState = state
        val playing = state == GameState.Playing
        modal.isVisible = !playing
        pauseButton.isDisabled = state == GameState.Lost || state == GameState.Won
        resume.isVisible = state == GameState.Paused
        when (state) {
            GameState.Playing -> stage.unfocusAll()
            GameState.Paused -> { heading.setText("PAUSED"); message.setText("Take a breath. Your progress is safe.") }
            GameState.Won -> { heading.setText("VICTORY"); message.setText("All coins collected! The sky ruins are yours.") }
            GameState.Lost -> { heading.setText("GAME OVER"); message.setText("Watch the sentinels and try again.") }
        }
    }
    override fun dispose() { stage.dispose(); skin.dispose() }
}
