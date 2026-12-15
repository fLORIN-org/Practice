using Godot;
public partial class EnemyPatrol : PathFollow2D {
 [Export] public float Speed=50;
 private int direction=1;
 public override void _PhysicsProcess(double delta){Progress += Speed*(float)delta*direction; if(ProgressRatio>=1)direction=-1; else if(ProgressRatio<=0)direction=1;}
}