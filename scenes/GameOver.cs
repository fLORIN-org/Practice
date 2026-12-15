using Godot;
public partial class GameOver : Control {
 public override void _Ready(){
 GetNode<Label>("VBoxContainer/Info").Text=$"Score: {Main.FinalScore} | Coins: {Main.FinalCoins}";
 GetNode<Button>("VBoxContainer/RetryButton").Pressed += ()=>GetTree().ChangeSceneToFile("res://scenes/main.tscn");
 GetNode<Button>("VBoxContainer/MainMenuButton").Pressed += ()=>GetTree().ChangeSceneToFile("res://scenes/MainMenu.tscn");
 }
}