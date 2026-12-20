local RunService = game:GetService("RunService")
assert(not RunService:IsRunning(), "Stop Playtest before building the scene.")
local W = game:GetService("Workspace")
local RS = game:GetService("ReplicatedStorage")
local SS = game:GetService("ServerScriptService")
local SPS = game:GetService("StarterPlayer"):WaitForChild("StarterPlayerScripts")
local Lighting = game:GetService("Lighting")
local reserved = {{W,"Level"},{W,"ColorBlock"},{W,"ColorBlock2"},{RS,"GameConfig"},{RS,"ChangeColor"},{RS,"ChangeColor2"},{SS,"ColorLogic"},{SS,"ColorServer"},{SPS,"ColorClient"}}
for _, entry in ipairs(reserved) do assert(not entry[1]:FindFirstChild(entry[2]), "Already exists: " .. entry[2] .. ". Stop; use a fresh Baseplate.") end
local function newScript(kind, name, source)
    local object = Instance.new(kind)
    object.Name = name
    object.Source = source
    return object
end
local config=newScript("ModuleScript","GameConfig","--!strict\nlocal GameConfig = {}\n\nGameConfig.PICKUP_VALUE = 10\nGameConfig.MAX_COINS = 9999\nGameConfig.COLOR_CHANGE_COOLDOWN = 0.5\nGameConfig.COLORS = {\n    Color3.fromRGB(239, 68, 68),\n    Color3.fromRGB(34, 197, 94),\n    Color3.fromRGB(59, 130, 246),\n    Color3.fromRGB(168, 85, 247),\n    Color3.fromRGB(250, 204, 21),\n}\n\nfunction GameConfig.formatCoins(amount: number): string\n    return \"Монеты: \" .. tostring(amount)\nend\n\nfunction GameConfig.isValidColor(color: Color3): boolean\n    return color.R >= 0 and color.R <= 1\n        and color.G >= 0 and color.G <= 1\n        and color.B >= 0 and color.B <= 1\nend\n\nreturn GameConfig\n")
local logic=newScript("ModuleScript","ColorLogic","--!strict\nlocal ReplicatedStorage = game:GetService(\"ReplicatedStorage\")\nlocal Players = game:GetService(\"Players\")\nlocal GameConfig = require(ReplicatedStorage:WaitForChild(\"GameConfig\") :: ModuleScript)\n\nlocal ColorLogic = {}\nlocal lastUse: { [Player]: number } = {}\n\nfunction ColorLogic.bind(event: RemoteEvent, block: BasePart, startIndex: number)\n    local currentIndex = startIndex\n    block.Color = GameConfig.COLORS[currentIndex]\n\n    event.OnServerEvent:Connect(function(player: Player, ...)\n        -- The client requests an action, never supplies the target or color.\n        if player.Parent ~= Players or select(\"#\", ...) ~= 0 then\n            return\n        end\n\n        local now = os.clock()\n        local previous = lastUse[player]\n        if previous ~= nil and now - previous < GameConfig.COLOR_CHANGE_COOLDOWN then\n            warn((\"[Cooldown] %s: %s rejected (0.5 s)\"):format(player.Name, event.Name))\n            return\n        end\n        lastUse[player] = now\n\n        currentIndex = currentIndex % #GameConfig.COLORS + 1\n        local color = GameConfig.COLORS[currentIndex]\n        if GameConfig.isValidColor(color) then\n            block.Color = color\n            print((\"[ColorServer] %s changed %s; index=%d\"):format(player.Name, block.Name, currentIndex))\n        end\n    end)\nend\n\nPlayers.PlayerRemoving:Connect(function(player: Player)\n    lastUse[player] = nil\nend)\n\nreturn ColorLogic\n")
local server=newScript("Script","ColorServer","--!strict\nlocal ReplicatedStorage = game:GetService(\"ReplicatedStorage\")\nlocal Workspace = game:GetService(\"Workspace\")\nlocal ColorLogic = require(script.Parent:WaitForChild(\"ColorLogic\") :: ModuleScript)\n\nlocal changeColor = ReplicatedStorage:WaitForChild(\"ChangeColor\") :: RemoteEvent\nlocal changeColor2 = ReplicatedStorage:WaitForChild(\"ChangeColor2\") :: RemoteEvent\nlocal colorBlock = Workspace:WaitForChild(\"ColorBlock\") :: BasePart\nlocal colorBlock2 = Workspace:WaitForChild(\"ColorBlock2\") :: BasePart\n\nColorLogic.bind(changeColor, colorBlock, 1)\nColorLogic.bind(changeColor2, colorBlock2, 3)\n\nprint(\"[ColorServer] Ready: ChangeColor / ChangeColor2\")\n")
local client=newScript("LocalScript","ColorClient","--!strict\nlocal ReplicatedStorage = game:GetService(\"ReplicatedStorage\")\nlocal UserInputService = game:GetService(\"UserInputService\")\n\nlocal changeColor = ReplicatedStorage:WaitForChild(\"ChangeColor\") :: RemoteEvent\nlocal changeColor2 = ReplicatedStorage:WaitForChild(\"ChangeColor2\") :: RemoteEvent\n\nUserInputService.InputBegan:Connect(function(input: InputObject, gameProcessed: boolean)\n    if gameProcessed then\n        return\n    end\n    if input.KeyCode == Enum.KeyCode.E then\n        changeColor:FireServer()\n    elseif input.KeyCode == Enum.KeyCode.Q then\n        changeColor2:FireServer()\n    end\nend)\n\nprint(\"[ColorClient] E: ColorBlock | Q: ColorBlock2\")\n")
local function part(parent,name,size,position,color,material)
    local p=Instance.new("Part")
    p.Name=name
    p.Size=size
    p.Position=position
    p.Anchored=true
    p.CanCollide=true
    p.TopSurface=Enum.SurfaceType.Smooth
    p.BottomSurface=Enum.SurfaceType.Smooth
    p.Material=material or Enum.Material.SmoothPlastic
    p.Color=color
    p.Parent=parent
    return p
end
local v=Vector3.new
local rgb=Color3.fromRGB
local base=W:FindFirstChild("Baseplate")
if base and base:IsA("BasePart") then
    base.Size=v(70,1,86)
    base.Position=v(0,-0.5,-18)
    base.Anchored=true
    base.CanCollide=true
    base.Material=Enum.Material.Slate
    base.Color=rgb(78,91,106)
    if base:IsA("Part") then base.TopSurface=Enum.SurfaceType.Smooth end
else
    part(W,"Floor",v(70,1,86),v(0,-0.5,-18),rgb(78,91,106),Enum.Material.Slate)
end
local spawn=W:FindFirstChildWhichIsA("SpawnLocation")
if not spawn then spawn=Instance.new("SpawnLocation") spawn.Parent=W end
spawn.Name="StartSpawn"
spawn.Size=v(7,1,7)
spawn.Position=v(0,0.5,4)
spawn.Anchored=true
spawn.CanCollide=true
spawn.Neutral=true
spawn.Material=Enum.Material.SmoothPlastic
spawn.Color=rgb(173,213,225)
local level=Instance.new("Model")
level.Name="Level"
level.Parent=W
local p1=part(level,"Platform1",v(16,1,16),v(0,1,-12),rgb(52,176,112))
level.PrimaryPart=p1
part(level,"Platform2",v(10,1,10),v(0,4,-30),rgb(246,195,66))
part(level,"Platform3",v(10,1,10),v(14,6,-30),rgb(85,148,220))
part(level,"Stair1",v(6,1,3),v(0,1.8,-21.5),rgb(96,147,143))
part(level,"Stair2",v(6,1,3),v(0,2.7,-23.5),rgb(96,147,143))
part(level,"Stair3",v(6,1,2),v(0,3.55,-25),rgb(96,147,143))
part(W,"ColorBlock",v(4,4,4),v(0,6.5,-30),rgb(239,68,68),Enum.Material.Neon)
part(W,"ColorBlock2",v(4,4,4),v(14,8.5,-30),rgb(59,130,246),Enum.Material.Neon)
for _,data in ipairs({{"ChangeColor"},{"ChangeColor2"}}) do local e=Instance.new("RemoteEvent") e.Name=data[1] e.Parent=RS end
config.Parent=RS
logic.Parent=SS
server.Parent=SS
client.Parent=SPS
Lighting.ClockTime=15
Lighting.Brightness=2
Lighting.Ambient=rgb(105,115,130)
Lighting.OutdoorAmbient=rgb(150,160,175)
local camera=W.CurrentCamera
if camera then camera.CFrame=CFrame.lookAt(v(35,32,25),v(3,3,-15)) end
game:GetService("Selection"):Set({level})
print("ROBLOXQUEST DAY 06 READY | F5: E/Q | F7: two clients")
