local Players=game:GetService("Players")
local RS=game:GetService("ReplicatedStorage")
local Config=require(RS:WaitForChild("GameConfig"))
local folder=workspace:FindFirstChild("Coins") or Instance.new("Folder",workspace);folder.Name="Coins"
local function coin(pos)
 local p=Instance.new("Part");p.Name="Coin";p.Shape=Enum.PartType.Ball;p.Size=Vector3.new(1.2,1.2,1.2);p.Position=pos;p.Anchored=true;p.CanCollide=false;p.Material=Enum.Material.Neon;p.Color=Color3.fromRGB(255,215,60);p.Parent=folder
 local busy=false;p.Touched:Connect(function(hit)
  if busy then return end
  local ch=hit.Parent;local pl=Players:GetPlayerFromCharacter(ch);if not pl then return end
  local f=pl:FindFirstChild("leaderstats") or pl:WaitForChild("leaderstats",5);if not f then return end
  busy=true;f.Coins.Value+=(Config.COIN_VALUE or Config.PICKUP_VALUE or 10);f.Score.Value+=1;p:Destroy()
 end)
end
-- Floor bounds are roughly x=-35..35 and z=-61..25. Coins form a visible perimeter
-- and a short route toward the platforms.
local perimeter={}
for x=-30,30,10 do
 table.insert(perimeter,Vector3.new(x,2,20))
 table.insert(perimeter,Vector3.new(x,2,-56))
end
for z=-46,10,10 do
 table.insert(perimeter,Vector3.new(-30,2,z))
 table.insert(perimeter,Vector3.new(30,2,z))
end
for _,pos in ipairs({Vector3.new(0,3,-12),Vector3.new(0,6,-30),Vector3.new(14,8,-30),Vector3.new(0,3,-22)}) do
 table.insert(perimeter,pos)
end
for _,pos in ipairs(perimeter) do coin(pos) end
