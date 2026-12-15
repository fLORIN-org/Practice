using Godot;
public partial class Main : Node2D {
 public static int FinalScore, FinalCoins;
 public GameState State {get; private set;} = GameState.Playing;
 public void PauseGame(){ State=GameState.Paused; GetTree().Paused=true; }
 public void ResumeGame(){ State=GameState.Playing; GetTree().Paused=false; }
}
