using Godot;
using System.Collections.Generic;

/// Пул снарядов: повторно использует экземпляры вместо Instantiate/Free на каждый выстрел.
public partial class BulletPool : Node2D
{
    [Export] public PackedScene BulletScene { get; set; }
    [Export] public int Prewarm { get; set; } = 8;

    private readonly Queue<Bullet> _pool = new();
    private readonly HashSet<Bullet> _active = new();

    public override void _Ready()
    {
        for (var i = 0; i < Prewarm; i++)
        {
            var bullet = CreateBullet();
            if (bullet != null)
                _pool.Enqueue(bullet);
        }
    }

    public Bullet Get(Vector2 position, Vector2 direction)
    {
        var bullet = _pool.Count > 0 ? _pool.Dequeue() : CreateBullet();
        if (bullet == null)
            return null;

        bullet.Reset(position, direction);
        bullet.Show();
        bullet.SetPhysicsProcess(true);
        _active.Add(bullet);
        return bullet;
    }

    public void Return(Bullet bullet)
    {
        if (bullet == null || !_active.Remove(bullet))
            return;

        bullet.Hide();
        bullet.SetPhysicsProcess(false);
        bullet.Reset(Vector2.Zero, Vector2.Right);
        _pool.Enqueue(bullet);
    }

    private Bullet CreateBullet()
    {
        if (BulletScene == null)
            return null;

        var bullet = BulletScene.Instantiate<Bullet>();
        AddChild(bullet);
        bullet.Hide();
        bullet.SetPhysicsProcess(false);
        return bullet;
    }
}
