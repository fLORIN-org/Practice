using Godot;

/// Математические приёмы дня 8: dot, cross и интерполяция.
public static class Day8Math
{
    public static float Dot(Vector2 a, Vector2 b) => a.Dot(b);
    public static float Cross(Vector2 a, Vector2 b) => a.X * b.Y - a.Y * b.X;
    public static Vector2 Interpolate(Vector2 from, Vector2 to, float weight)
        => from.Lerp(to, Mathf.Clamp(weight, 0f, 1f));
}
