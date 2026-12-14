
using Godot;

public partial class Player : CharacterBody2D
{
	[Export] public float Speed = 200.0f;

	private AnimatedSprite2D sprite;

	public override void _Ready()
	{
		sprite = GetNode<AnimatedSprite2D>("AnimatedSprite2D");
		sprite.Play("idle");
	}

	public override void _PhysicsProcess(double delta)
	{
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
