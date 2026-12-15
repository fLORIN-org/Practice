
using Godot;

public partial class Player : CharacterBody2D
{
	[Export] public float Speed = 200.0f;

	private AnimatedSprite2D sprite;
	[Export] public int MaxHealth { get; set; } = 100;
	public int Health { get; private set; }
	private double invulnerability;
	private bool dead;
	[Signal] public delegate void StatsChangedEventHandler();
	public int Score { get; private set; }
	public int Coins { get; private set; }
	public int Shield { get; private set; }
	public int Power { get; private set; }
	public double BoostRemaining { get; private set; }
	public void AddScore(int amount) { Score += amount; Coins++; UpdateStats(); }
	public void Heal(int amount) { Health = Mathf.Min(MaxHealth, Health + amount); UpdateStats(); }
	public void AddShield(int amount) { Shield += amount; UpdateStats(); }
	public void AddPower(int amount) { Power += amount; UpdateStats(); }
	public void BoostSpeed(double duration) { BoostRemaining = duration; UpdateStats(); }
	private void UpdateStats() => EmitSignal(SignalName.StatsChanged);
	public void TakeDamage(int amount)
	{
		if (dead || invulnerability > 0 || amount <= 0) return;
		int absorbed = Mathf.Min(Shield, amount);
		Shield -= absorbed;
		Health = Mathf.Max(0, Health - (amount - absorbed));
		UpdateStats();
		GD.Print($"Здоровье: {Health}");
		invulnerability = 1.0;
		if (Health == 0)
		{
			dead = true;
			GD.Print("Игрок погиб!");
			Main.FinalScore = Score;
			Main.FinalCoins = Coins;
			GetTree().CallDeferred(SceneTree.MethodName.ChangeSceneToFile, "res://scenes/GameOver.tscn");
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

		if (BoostRemaining > 0) { BoostRemaining = System.Math.Max(0, BoostRemaining - delta); UpdateStats(); }
		Velocity = direction * (Speed + (BoostRemaining > 0 ? 50f : 0f));
		MoveAndSlide();
		
		
for (int i = 0; i < GetSlideCollisionCount(); i++)
{
	var collision = GetSlideCollision(i);

	if (collision.GetCollider() is RigidBody2D crate)
	{
		crate.ApplyCentralForce(
			-collision.GetNormal() * 500f
		);
	}
}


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
