using Godot;
public partial class PickupItem : Area2D {
 [Export] public string ItemType="coin";
 private bool collected;
 private Tween floating;
 private AudioStreamPlayer pickupSound;
 public override void _Ready(){
 pickupSound = PracticeAudio.AddPlayer(this, "PickupSound", ItemType, -9);
 BodyEntered += Collect;
 var visual=GetNode<Node2D>("Visual");
 floating=CreateTween().SetLoops();
 floating.TweenProperty(visual,"position:y",-5f,0.5);
 floating.TweenProperty(visual,"position:y",0f,0.5);
 }
 private void Collect(Node2D body){
 if(collected || body is not Player p)return;
 collected=true;
 pickupSound.Play();
 switch(ItemType){case "coin":p.AddScore(10);break;case "health":p.Heal(20);break;case "shield":p.AddShield(10);break;case "speed":p.BoostSpeed(5);break;case "power":p.AddPower(3);break;}
 floating.Kill();
 var t=CreateTween();t.TweenProperty(this,"modulate:a",0f,0.5);t.TweenCallback(Callable.From(QueueFree));
 }
}