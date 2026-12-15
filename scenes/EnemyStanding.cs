using Godot;
public partial class EnemyStanding : CharacterBody2D {
 public override void _Ready(){GetNode<Area2D>("AttackZone").BodyEntered += body => {if(body is Player p) p.TakeDamage(10);};}
}