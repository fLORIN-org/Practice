using Godot;
public partial class MainMenu : Control {
 public override void _Ready(){
 GetNode<Button>("VBoxContainer/StartGame").Pressed += ()=>GetTree().ChangeSceneToFile("res://scenes/main.tscn");
 GetNode<Button>("VBoxContainer/Settings").Pressed += ()=>GetNode<Label>("VBoxContainer/Info").Text="WASD / arrows • Esc: pause";
 GetNode<Button>("VBoxContainer/Exit").Pressed += ()=>GetTree().Quit();
 }
}