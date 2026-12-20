--!strict
local GameConfig = {}

GameConfig.PICKUP_VALUE = 10
GameConfig.MAX_COINS = 9999
GameConfig.COLOR_CHANGE_COOLDOWN = 0.5
GameConfig.COLORS = {
    Color3.fromRGB(239, 68, 68),
    Color3.fromRGB(34, 197, 94),
    Color3.fromRGB(59, 130, 246),
    Color3.fromRGB(168, 85, 247),
    Color3.fromRGB(250, 204, 21),
}

function GameConfig.formatCoins(amount: number): string
    return "Монеты: " .. tostring(amount)
end

function GameConfig.isValidColor(color: Color3): boolean
    return color.R >= 0 and color.R <= 1
        and color.G >= 0 and color.G <= 1
        and color.B >= 0 and color.B <= 1
end

return GameConfig
