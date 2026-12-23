using Godot;

/// Минимальный State-паттерн, который можно подключить к любому Node.
public interface IDay8State
{
    void Enter();
    void Exit();
    void Update(double delta);
}

public sealed class Day8IdleState : IDay8State
{
    private readonly Node _owner;
    public Day8IdleState(Node owner) => _owner = owner;
    public void Enter() => GD.Print($"[Day8State] {_owner.Name}: Idle");
    public void Exit() { }
    public void Update(double delta) { }
}

public sealed class Day8PlayingState : IDay8State
{
    private readonly Node _owner;
    public Day8PlayingState(Node owner) => _owner = owner;
    public void Enter() => GD.Print($"[Day8State] {_owner.Name}: Playing");
    public void Exit() { }
    public void Update(double delta) { }
}
