local Players=game:GetService("Players")
local PathfindingService=game:GetService("PathfindingService")
local npc=Instance.new("Model");npc.Name="PathfindingNPC";npc.Parent=workspace
local root=Instance.new("Part");root.Name="HumanoidRootPart";root.Size=Vector3.new(2,2,1);root.Position=Vector3.new(8,4,0);root.Color=Color3.fromRGB(220,70,80);root.Parent=npc
local hum=Instance.new("Humanoid");hum.WalkSpeed=10;hum.Parent=npc;npc.PrimaryPart=root
task.spawn(function()
 while npc.Parent do
  local best,dist=nil,math.huge
  for _,p in ipairs(Players:GetPlayers()) do local c=p.Character;local r=c and c:FindFirstChild("HumanoidRootPart");if r and (r.Position-root.Position).Magnitude<dist then best=r;dist=(r.Position-root.Position).Magnitude end end
  if best then local path=PathfindingService:CreatePath();local ok=pcall(function() path:ComputeAsync(root.Position,best.Position) end);if ok and path.Status==Enum.PathStatus.Success then for _,wp in ipairs(path:GetWaypoints()) do hum:MoveTo(wp.Position);hum.MoveToFinished:Wait() end end end
  task.wait(.3)
 end
end)
