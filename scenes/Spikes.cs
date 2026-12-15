using Godot;

public partial class Spikes : Area2D
{
    [Export] public int Damage = 20;
    public override void _Ready()
    {
        BodyEntered += OnBodyEntered;
    }
    private void OnBodyEntered(Node2D body)
    {
        if (body.IsInGroup("player") && body is Player player)
            player.TakeDamage(Damage);
    }
}
