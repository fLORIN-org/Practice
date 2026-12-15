using Godot;
public partial class Hud : Control {
 private Player p;
 public override void _Ready(){
 p=GetTree().GetFirstNodeInGroup("player") as Player;
 if(p!=null){p.StatsChanged+=Refresh;Refresh();}
 GetNode<Button>("CanvasLayer/Pause").Pressed+=Toggle;
 }
 private void Refresh(){
 GetNode<TextureProgressBar>("CanvasLayer/HP").Value = p.Health;
 GetNode<TextureProgressBar>("CanvasLayer/Shield").Value = p.Shield;

 GetNode<Label>("CanvasLayer/Stats").Text=$"HP {p.Health} | Shield {p.Shield} | Coins {p.Coins} | Score {p.Score}\nSpeed: {p.BoostRemaining:F1}s | Power: {p.Power}";
 }
 public override void _Input(InputEvent e){if(e is InputEventKey k && k.Pressed && !k.Echo && k.Keycode==Key.Escape){Toggle();GetViewport().SetInputAsHandled();}}
 private void Toggle(){var m=GetTree().CurrentScene as Main;if(m==null)return;var b=GetNode<Button>("CanvasLayer/Pause");if(GetTree().Paused){m.ResumeGame();b.Text="Pause";}else{m.PauseGame();b.Text="Resume";}}
}
