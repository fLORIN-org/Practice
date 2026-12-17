using Godot;
public partial class EnemyStanding : CharacterBody2D
{
 private int health = 3;
 private AudioStreamPlayer attackSound;
 public override void _Ready()
 {
  AddToGroup("damageable_enemies");
  attackSound = PracticeAudio.AddPlayer(this, "AttackSound", "enemy", -12);
  GetNode<Area2D>("AttackZone").BodyEntered += body =>
  {
   if(body is Player p && health > 0) { attackSound.Play(); p.TakeDamage(10); }
  };
 }
 public void TakeHit(int damage)
 {
  if (health <= 0) return;
  health -= damage;
  if (health <= 0) { QueueFree(); return; }
  var tween = CreateTween();
  Modulate = new Color(1, 0.4f, 0.4f);
  tween.TweenProperty(this, "modulate", Colors.White, 0.18);
 }
}
