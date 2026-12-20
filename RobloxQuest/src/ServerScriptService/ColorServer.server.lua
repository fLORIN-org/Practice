--!strict
local ReplicatedStorage = game:GetService("ReplicatedStorage")
local Workspace = game:GetService("Workspace")
local ColorLogic = require(script.Parent:WaitForChild("ColorLogic") :: ModuleScript)

local changeColor = ReplicatedStorage:WaitForChild("ChangeColor") :: RemoteEvent
local changeColor2 = ReplicatedStorage:WaitForChild("ChangeColor2") :: RemoteEvent
local colorBlock = Workspace:WaitForChild("ColorBlock") :: BasePart
local colorBlock2 = Workspace:WaitForChild("ColorBlock2") :: BasePart

ColorLogic.bind(changeColor, colorBlock, 1)
ColorLogic.bind(changeColor2, colorBlock2, 3)

print("[ColorServer] Ready: ChangeColor / ChangeColor2")
