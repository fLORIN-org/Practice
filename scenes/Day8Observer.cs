using Godot;

/// Observer через signal: подписчики получают событие изменения очков.
public partial class Day8ScoreSubject : Node
{
    [Signal]
    public delegate void ScoreChangedEventHandler(int value);

    public int Score { get; private set; }

    public void AddScore(int amount)
    {
        Score += amount;
        EmitSignal(SignalName.ScoreChanged, Score);
    }
}
