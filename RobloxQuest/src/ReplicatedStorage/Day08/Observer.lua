-- День 8: Observer/события без привязки к конкретному HUD.
local Observer = {}
Observer.__index = Observer

function Observer.new()
    return setmetatable({ listeners = {} }, Observer)
end

function Observer:subscribe(listener)
    assert(type(listener) == "function", "listener must be a function")
    table.insert(self.listeners, listener)
    local active = true
    return function()
        if not active then return end
        active = false
        for index, value in ipairs(self.listeners) do
            if value == listener then
                table.remove(self.listeners, index)
                break
            end
        end
    end
end

function Observer:emit(...)
    for _, listener in ipairs(self.listeners) do
        listener(...)
    end
end

return Observer
