local RS=game:GetService("ReplicatedStorage");local UIS=game:GetService("UserInputService")
local r=RS:WaitForChild("RobloxQuestRemotes");local buy=r:WaitForChild("BuyDash");local toast=r:WaitForChild("Toast")
local function notify(s) game:GetService("StarterGui"):SetCore("SendNotification",{Title="RobloxQuest",Text=s,Duration=3}) end
toast.OnClientEvent:Connect(notify)
UIS.InputBegan:Connect(function(i,g) if g then return end;if i.KeyCode==Enum.KeyCode.B then buy:FireServer() end;if i.KeyCode==Enum.KeyCode.Q then local c=game.Players.LocalPlayer.Character;local root=c and c:FindFirstChild("HumanoidRootPart");local owned=game.Players.LocalPlayer:FindFirstChild("DashOwned");if root and owned and owned.Value then root.AssemblyLinearVelocity=root.CFrame.LookVector*90+Vector3.new(0,8,0) end end end)
