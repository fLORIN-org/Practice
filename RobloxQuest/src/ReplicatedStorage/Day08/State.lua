-- День 8: минимальный State-паттерн (standalone module).
local State = {}
State.__index = State

function State.new(name, onEnter, onExit, onUpdate)
    return setmetatable({
        name = name or "Unnamed",
        onEnter = onEnter,
        onExit = onExit,
        onUpdate = onUpdate,
    }, State)
end

function State:enter(context)
    if self.onEnter then self.onEnter(context) end
end

function State:exit(context)
    if self.onExit then self.onExit(context) end
end

function State:update(context, deltaTime)
    if self.onUpdate then return self.onUpdate(context, deltaTime) end
end

return State
