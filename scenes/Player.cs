
using Godot;

public partial class Player : CharacterBody2D
{
	[Export] public float Speed = 200.0f;

	private AnimatedSprite2D sprite;
	[Export] public int MaxHealth { get; set; } = 100;
	public int Health { get; private set; }
	private double invulnerability;
	private bool dead;
	public void TakeDamage(int amount)
	{
		if (dead || invulnerability > 0 || amount <= 0) return;
		Health = Mathf.Max(0, Health - amount);
		GD.Print($"Здоровье: {Health}");
		invulnerability = 1.0;
		if (Health == 0)
		{
			dead = true;
			GD.Print("Игрок погиб!");
			GetTree().CallDeferred(SceneTree.MethodName.ReloadCurrentScene);
		}
	}

	public override void _Ready()
	{
		Health = MaxHealth;
		AddToGroup("player");
		sprite = GetNode<AnimatedSprite2D>("AnimatedSprite2D");
		sprite.Play("idle");
	}

	public override void _PhysicsProcess(double delta)
	{
		if (dead) return;
		invulnerability = System.Math.Max(0, invulnerability - delta);
		sprite.Modulate = invulnerability > 0 && ((int)(invulnerability * 12) % 2 == 0) ? new Color(1, 0.4f, 0.4f, 0.6f) : Colors.White;
		Vector2 direction = Input.GetVector(
			"move_left",
			"move_right",
			"move_up",
            "move_down"
		);

		Velocity = direction * Speed;
		MoveAndSlide();

		// Ограничение движения
		Position = new Vector2(
			Mathf.Clamp(Position.X, 64f, 416f),
			Mathf.Clamp(Position.Y, 64f, 656f)
		);

		// Анимация движения
		if (direction != Vector2.Zero)
		{
			sprite.Play("run");

			if (direction.X != 0)
				sprite.FlipH = direction.X < 0;
		}
		else
		{
			sprite.Play("idle");
		}
	}
}
