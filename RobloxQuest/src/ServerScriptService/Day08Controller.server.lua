-- День 8: реальное использование State, Observer, ObjectPool и Profiler.
-- Установите этот Script в ServerScriptService рядом с остальными серверными скриптами.
local ReplicatedStorage = game:GetService("ReplicatedStorage")
local Day08 = ReplicatedStorage:WaitForChild("Day08")

local State = require(Day08:WaitForChild("State"))
local Observer = require(Day08:WaitForChild("Observer"))
local ObjectPool = require(Day08:WaitForChild("ObjectPool"))
local MathUtils = require(Day08:WaitForChild("MathUtils"))
local Profiler = require(Day08:WaitForChild("Profiler"))

local context = { mode = "idle", updates = 0 }
local states = {
    idle = State.new("Idle", function(ctx) ctx.mode = "idle" end),
    playing = State.new("Playing", function(ctx) ctx.mode = "playing" end),
}
local activeState = states.idle
activeState:enter(context)

local scoreChanged = Observer.new()
local observedScore = 0
local unsubscribe = scoreChanged:subscribe(function(score) observedScore = score end)

local pool = ObjectPool.new(
    function() return { active = false, value = 0 } end,
    function(item) item.active = false; item.value = 0 end
)
local pooledItem = pool:acquire()
pooledItem.active = true
pooledItem.value = 10
pool:release(pooledItem)

local sample = Profiler.measure("day08_self_check", function()
    scoreChanged:emit(10)
    activeState = states.playing
    activeState:enter(context)
    context.updates += 1
    return MathUtils.dot2D(Vector3.xAxis, Vector3.zAxis), MathUtils.lerp(0, 100, 0.25)
end)
unsubscribe()

print(string.format("[Day08] State=%s ObserverScore=%d PoolReused=%s Lerp=%.1f ProfileMs=%.3f", context.mode, observedScore, tostring(not pooledItem.active), sample.results[2] or 0, sample.milliseconds))
