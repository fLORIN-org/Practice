using Godot;
using System;

/// Маленький профайлер участка кода для ручного сравнения до/после.
public static class Day8Profiler
{
    public static double Measure(string label, Action action)
    {
        var started = Time.GetTicksUsec();
        action();
        var milliseconds = (Time.GetTicksUsec() - started) / 1000.0;
        GD.Print($"[Day8Profiler] {label}: {milliseconds:F3} ms");
        return milliseconds;
    }
}
