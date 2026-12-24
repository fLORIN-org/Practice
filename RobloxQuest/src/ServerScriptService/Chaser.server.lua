local Players=game:GetService("Players")
local PathfindingService=game:GetService("PathfindingService")
local npc=workspace:FindFirstChild("PathfindingNPC") or Instance.new("Model")
npc.Name="PathfindingNPC";npc.Parent=workspace
local root=npc:FindFirstChild("HumanoidRootPart") or Instance.new("Part")
root.Name="HumanoidRootPart";root.Size=Vector3.new(2,2,1);root.Position=Vector3.new(8,3,0);root.Color=Color3.fromRGB(220,70,80);root.CanCollide=false;root.Parent=npc
local head=npc:FindFirstChild("Head") or Instance.new("Part")
head.Name="Head";head.Shape=Enum.PartType.Ball;head.Size=Vector3.new(1.5,1.5,1.5);head.Position=root.Position+Vector3.new(0,1.7,0);head.Color=Color3.fromRGB(120,25,35);head.CanCollide=false;head.Parent=npc
if not head:FindFirstChildOfClass("WeldConstraint") then local weld=Instance.new("WeldConstraint");weld.Part0=root;weld.Part1=head;weld.Parent=head end
local hum=npc:FindFirstChildOfClass("Humanoid") or Instance.new("Humanoid");hum.WalkSpeed=12;hum.DisplayName="Охотник";hum.Parent=npc;npc.PrimaryPart=root
pcall(function() root:SetNetworkOwner(nil) end)
local lastHit={}
local function damageNearby()
 for _,p in ipairs(Players:GetPlayers()) do
  local c=p.Character;local r=c and c:FindFirstChild("HumanoidRootPart");local h=c and c:FindFirstChildOfClass("Humanoid")
  if r and h and h.Health>0 and (r.Position-root.Position).Magnitude<=4 then
   local now=os.clock()
   if (lastHit[p] or 0)+1<=now then lastHit[p]=now;h:TakeDamage(15) end
  end
 end
end
task.spawn(function()
 while npc.Parent do
  local best,dist=nil,math.huge
  for _,p in ipairs(Players:GetPlayers()) do local c=p.Character;local r=c and c:FindFirstChild("HumanoidRootPart");if r and (r.Position-root.Position).Magnitude<dist then best=r;dist=(r.Position-root.Position).Magnitude end end
  if best then
   local path=PathfindingService:CreatePath();local ok=pcall(function() path:ComputeAsync(root.Position,best.Position) end)
   if ok and path.Status==Enum.PathStatus.Success then
    local points=path:GetWaypoints();if points[2] then hum:MoveTo(points[2].Position) end
   else hum:MoveTo(best.Position) end
  end
  damageNearby();task.wait(.2)
 end
end)
