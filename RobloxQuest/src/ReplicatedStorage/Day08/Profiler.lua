-- День 8: простой замер времени участка кода.
local Profiler = {}

function Profiler.measure(label, callback, ...)
    assert(type(callback) == "function", "callback must be a function")
    local started = os.clock()
    local results = table.pack(callback(...))
    local elapsed = os.clock() - started
    return {
        label = label or "unnamed",
        seconds = elapsed,
        milliseconds = elapsed * 1000,
        results = results,
    }
end

return Profiler
