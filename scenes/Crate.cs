using Godot;
public partial class Crate : RigidBody2D {
 public override void _Ready(){ContactMonitor=true;MaxContactsReported=4;BodyEntered += Hit;}
 private void Hit(Node body){if(body is Player p)ApplyCentralImpulse((GlobalPosition-p.GlobalPosition).Normalized()*100);}
}