using Godot;

/// Небольшой переиспользуемый снаряд для демонстрации Object Pool (день 2).
public partial class Bullet : Area2D
{
    [Export] public float Speed { get; set; } = 700f;

    public Vector2 Direction { get; private set; } = Vector2.Right;

    public void Reset(Vector2 position, Vector2 direction)
    {
        Position = position;
        Direction = direction.LengthSquared() > 0.001f
            ? direction.Normalized()
            : Vector2.Right;
    }

    public override void _PhysicsProcess(double delta)
    {
        Position += Direction * Speed * (float)delta;

        // Снаряд возвращает пул после выхода за пределы экрана.
        var bounds = GetViewportRect().Grow(64f);
        if (!bounds.HasPoint(Position))
        {
            var pool = GetParentOrNull<BulletPool>();
            if (pool != null)
                pool.Return(this);
            else
                Hide();
        }
    }
}
