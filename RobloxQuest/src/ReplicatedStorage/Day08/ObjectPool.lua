-- День 8: Object Pool для временных игровых объектов.
local ObjectPool = {}
ObjectPool.__index = ObjectPool

function ObjectPool.new(create, reset)
    assert(type(create) == "function", "create must be a function")
    return setmetatable({
        create = create,
        reset = reset,
        free = {},
        active = {},
    }, ObjectPool)
end

function ObjectPool:acquire(...)
    local object = table.remove(self.free) or self.create(...)
    self.active[object] = true
    return object
end

function ObjectPool:release(object)
    if not self.active[object] then return false end
    self.active[object] = nil
    if self.reset then self.reset(object) end
    table.insert(self.free, object)
    return true
end

return ObjectPool
