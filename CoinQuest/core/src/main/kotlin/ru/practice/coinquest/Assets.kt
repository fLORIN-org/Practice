package ru.practice.coinquest

import com.badlogic.gdx.assets.AssetManager
import com.badlogic.gdx.audio.Music
import com.badlogic.gdx.audio.Sound
import com.badlogic.gdx.graphics.g2d.TextureAtlas
import com.badlogic.gdx.graphics.g2d.TextureRegion
import com.badlogic.gdx.utils.Disposable

class Assets : Disposable {
    private val manager = AssetManager()
    private lateinit var atlas: TextureAtlas
    lateinit var coin: Sound
        private set
    lateinit var jump: Sound
        private set
    lateinit var hit: Sound
        private set
    lateinit var music: Music
        private set

    fun queue() {
        manager.load("images/game.atlas", TextureAtlas::class.java)
        manager.load("audio/coin.wav", Sound::class.java)
        manager.load("audio/jump.wav", Sound::class.java)
        manager.load("audio/hit.wav", Sound::class.java)
        manager.load("audio/music.wav", Music::class.java)
    }
    fun update(): Boolean = manager.update()
    val progress: Float get() = manager.progress
    fun finish() {
        atlas = manager.get("images/game.atlas", TextureAtlas::class.java)
        coin = manager.get("audio/coin.wav", Sound::class.java)
        jump = manager.get("audio/jump.wav", Sound::class.java)
        hit = manager.get("audio/hit.wav", Sound::class.java)
        music = manager.get("audio/music.wav", Music::class.java)
        music.isLooping = true
        music.volume = 0.22f
    }
    fun region(name: String): TextureRegion =
        atlas.findRegion(name) ?: error("Missing atlas region: $name")
    override fun dispose() = manager.dispose()
}
