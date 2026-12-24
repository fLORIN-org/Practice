local ReplicatedStorage = game:GetService("ReplicatedStorage")
local remotes = ReplicatedStorage:WaitForChild("Day09Remotes")
local actionEvent = remotes:WaitForChild("ActionEvent")
local getState = remotes:WaitForChild("GetState")

actionEvent:FireServer("dash", 1)
local ok, state = pcall(function() return getState:InvokeServer() end)
if ok then print("[Day09] state", state.state) end
actionEvent.OnClientEvent:Connect(function(result, action)
    print("[Day09]", result, action)
end)
