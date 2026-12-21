local Players=game:GetService("Players")
local RS=game:GetService("ReplicatedStorage")
local Config=require(RS:WaitForChild("GameConfig"))
local folder=workspace:FindFirstChild("Coins") or Instance.new("Folder",workspace);folder.Name="Coins"
local function coin(pos)
 local p=Instance.new("Part");p.Name="Coin";p.Shape=Enum.PartType.Ball;p.Size=Vector3.new(1.2,1.2,1.2);p.Position=pos;p.Anchored=true;p.CanCollide=false;p.Material=Enum.Material.Neon;p.Color=Color3.fromRGB(255,215,60);p.Parent=folder
 local busy=false;p.Touched:Connect(function(hit) if busy then return end;local ch=hit.Parent;local pl=Players:GetPlayerFromCharacter(ch);if not pl then return end;local f=pl:FindFirstChild("leaderstats");if not f then return end;busy=true;f.Coins.Value+=Config.COIN_VALUE;f.Score.Value+=1;p:Destroy() end)
end
for _,pos in ipairs({Vector3.new(-5,3,-12),Vector3.new(3,3,-12),Vector3.new(0,6,-30),Vector3.new(14,8,-30),Vector3.new(8,2, -8),Vector3.new(-10,2,-5)}) do coin(pos) end
