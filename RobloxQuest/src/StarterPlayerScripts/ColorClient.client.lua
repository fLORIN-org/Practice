--!strict
local ReplicatedStorage = game:GetService("ReplicatedStorage")
local UserInputService = game:GetService("UserInputService")

local changeColor = ReplicatedStorage:WaitForChild("ChangeColor") :: RemoteEvent
local changeColor2 = ReplicatedStorage:WaitForChild("ChangeColor2") :: RemoteEvent

UserInputService.InputBegan:Connect(function(input: InputObject, gameProcessed: boolean)
    if gameProcessed then
        return
    end
    if input.KeyCode == Enum.KeyCode.E then
        changeColor:FireServer()
    elseif input.KeyCode == Enum.KeyCode.Q then
        changeColor2:FireServer()
    end
end)

print("[ColorClient] E: ColorBlock | Q: ColorBlock2")
