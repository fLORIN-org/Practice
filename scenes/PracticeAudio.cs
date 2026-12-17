using Godot;
using System;
using System.Collections.Generic;

// Original synthetic audio. No external sound pack is needed.
public static class PracticeAudio
{
    private const int Rate = 22050;
    private static readonly Dictionary<string, AudioStreamWav> Cache = new();
    public static AudioStreamPlayer AddPlayer(Node parent, string name, string sound, float volume)
    {
        var player = new AudioStreamPlayer { Name = name, Stream = Get(sound), VolumeDb = volume };
        parent.AddChild(player);
        return player;
    }
    private static double Osc(double hz, double t) => Math.Sin(2 * Math.PI * hz * t);
    private static AudioStreamWav Get(string name)
    {
        if (Cache.TryGetValue(name, out var saved)) return saved;
        bool music = name == "music";
        double duration = music ? 8.0 : name == "step" ? 0.16 : 0.25;
        int count = (int)(Rate * duration);
        byte[] pcm = new byte[count * 2];
        var random = new Random(42);
        double[] notes = { 220, 261.63, 329.63, 261.63, 196, 246.94, 293.66, 246.94,
                           174.61, 220, 261.63, 220, 196, 246.94, 293.66, 246.94 };
        for (int i = 0; i < count; i++)
        {
            double t = (double)i / Rate, u = t / duration, sample;
            double noise = random.NextDouble() * 2 - 1;
            double envelope = Math.Min(1, t / 0.009) * Math.Pow(1 - u, 2);
            if (music)
            {
                double local = t % 0.5;
                double n = notes[Math.Min(15, (int)(t / 0.5))];
                double e = Math.Min(1, local / 0.03) * Math.Pow(1 - local / 0.5, 1.5);
                sample = e * (0.32 * Osc(n, local) + 0.12 * Osc(n * 2, local) + 0.20 * Osc(n / 2, local));
            }
            else sample = envelope * (name switch
            {
                "step" => 0.6 * noise + 0.2 * Osc(95, t),
                "attack" => 0.45 * noise + 0.25 * Osc(320 - 210 * u, t),
                "hurt" => 0.6 * Osc(125, t) + 0.2 * noise,
                "enemy" => 0.4 * Osc(180 - 90 * u, t) + 0.4 * noise,
                "coin" => 0.65 * Osc(u < 0.4 ? 880 : 1320, t),
                "health" => 0.6 * Osc(u < 0.4 ? 440 : 660, t),
                "shield" => 0.5 * Osc(350, t) + 0.2 * Osc(700, t),
                "speed" => 0.55 * Osc(330 + 700 * u, t),
                "power" => 0.55 * Osc(u < 0.5 ? 220 : 440, t),
                _ => 0.5 * Osc(500, t)
            });
            short value = (short)(Math.Clamp(sample, -1, 1) * 32767);
            pcm[2 * i] = (byte)(value & 255);
            pcm[2 * i + 1] = (byte)((value >> 8) & 255);
        }
        var audio = new AudioStreamWav { Format = AudioStreamWav.FormatEnum.Format16Bits, MixRate = Rate, Data = pcm };
        if (music) { audio.LoopMode = AudioStreamWav.LoopModeEnum.Forward; audio.LoopEnd = count; }
        Cache[name] = audio;
        return audio;
    }
}
