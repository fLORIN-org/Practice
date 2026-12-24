-- День 9: сервер авторитетен. Создаёт общий RemoteEvent и RemoteFunction,
-- проверяет типы, диапазон и частоту запросов до изменения состояния.
local ReplicatedStorage = game:GetService("ReplicatedStorage")
local Players = game:GetService("Players")
local remotes = ReplicatedStorage:FindFirstChild("Day09Remotes") or Instance.new("Folder")
remotes.Name = "Day09Remotes"
remotes.Parent = ReplicatedStorage

local actionEvent = remotes:FindFirstChild("ActionEvent") or Instance.new("RemoteEvent")
actionEvent.Name = "ActionEvent"
actionEvent.Parent = remotes
local getState = remotes:FindFirstChild("GetState") or Instance.new("RemoteFunction")
getState.Name = "GetState"
getState.Parent = remotes

local lastAction = {}
actionEvent.OnServerEvent:Connect(function(player, action, value)
    if typeof(action) ~= "string" or #action > 32 then return end
    if typeof(value) ~= "number" or value ~= value or value < 0 or value > 100 then return end
    local now = os.clock()
    if (lastAction[player.UserId] or 0) + 0.25 > now then return end
    lastAction[player.UserId] = now
    if not player.Character then return end
    actionEvent:FireClient(player, "accepted", action, value)
end)

getState.OnServerInvoke = function(player)
    return { userId = player.UserId, state = player.Character and "alive" or "waiting" }
end

Players.PlayerRemoving:Connect(function(player)
    lastAction[player.UserId] = nil
end)
