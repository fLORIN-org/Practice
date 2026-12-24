using Godot;

/// День 9. Движок независимой серверной проверки для очков и действий.
/// Подключается к RPC/MultiplayerAPI из сцены, но не доверяет значениям клиента.
public sealed class Day9Authority
{
    public const float ActionCooldownSeconds = 0.25f;
    private double _lastActionAt = double.NegativeInfinity;

    public bool CanAcceptAction(double nowSeconds, Vector2 requestedMove, float maxMove)
    {
        if (double.IsNaN(nowSeconds) || double.IsInfinity(nowSeconds) ||
            float.IsNaN(maxMove) || float.IsInfinity(maxMove) || maxMove < 0f)
            return false;
        if (nowSeconds - _lastActionAt < ActionCooldownSeconds)
            return false;
        if (float.IsNaN(requestedMove.X) || float.IsInfinity(requestedMove.X) ||
            float.IsNaN(requestedMove.Y) || float.IsInfinity(requestedMove.Y))
            return false;
        if (requestedMove.Length() > maxMove)
            return false;

        _lastActionAt = nowSeconds;
        return true;
    }
}
