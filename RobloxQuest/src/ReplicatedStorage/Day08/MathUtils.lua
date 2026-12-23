-- День 8: векторы, dot/cross и интерполяция.
local MathUtils = {}

function MathUtils.lerp(a, b, t)
    return a + (b - a) * math.clamp(t, 0, 1)
end

function MathUtils.lerpVector3(a, b, t)
    return a:Lerp(b, math.clamp(t, 0, 1))
end

function MathUtils.dot2D(a, b)
    return a.X * b.X + a.Z * b.Z
end

function MathUtils.cross2D(a, b)
    return a.X * b.Z - a.Z * b.X
end

return MathUtils
