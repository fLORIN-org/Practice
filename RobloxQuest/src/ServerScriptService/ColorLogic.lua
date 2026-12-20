--!strict
local ReplicatedStorage = game:GetService("ReplicatedStorage")
local Players = game:GetService("Players")
local GameConfig = require(ReplicatedStorage:WaitForChild("GameConfig") :: ModuleScript)

local ColorLogic = {}
local lastUse: { [Player]: number } = {}

function ColorLogic.bind(event: RemoteEvent, block: BasePart, startIndex: number)
    local currentIndex = startIndex
    block.Color = GameConfig.COLORS[currentIndex]

    event.OnServerEvent:Connect(function(player: Player, ...)
        -- The client requests an action, never supplies the target or color.
        if player.Parent ~= Players or select("#", ...) ~= 0 then
            return
        end

        local now = os.clock()
        local previous = lastUse[player]
        if previous ~= nil and now - previous < GameConfig.COLOR_CHANGE_COOLDOWN then
            warn(("[Cooldown] %s: %s rejected (0.5 s)"):format(player.Name, event.Name))
            return
        end
        lastUse[player] = now

        currentIndex = currentIndex % #GameConfig.COLORS + 1
        local color = GameConfig.COLORS[currentIndex]
        if GameConfig.isValidColor(color) then
            block.Color = color
            print(("[ColorServer] %s changed %s; index=%d"):format(player.Name, block.Name, currentIndex))
        end
    end)
end

Players.PlayerRemoving:Connect(function(player: Player)
    lastUse[player] = nil
end)

return ColorLogic
