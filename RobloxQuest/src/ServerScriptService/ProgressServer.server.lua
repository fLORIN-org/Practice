--!strict
local Players=game:GetService("Players")
local DSS=game:GetService("DataStoreService")
local RS=game:GetService("ReplicatedStorage")
local Config=require(RS:WaitForChild("GameConfig"))
local store=DSS:GetDataStore(Config.DATASTORE_NAME or "RobloxQuest_v1")
local remotes=RS:FindFirstChild("RobloxQuestRemotes") or Instance.new("Folder",RS); remotes.Name="RobloxQuestRemotes"
local dash=remotes:FindFirstChild("BuyDash") or Instance.new("RemoteEvent",remotes); dash.Name="BuyDash"
local toast=remotes:FindFirstChild("Toast") or Instance.new("RemoteEvent",remotes); toast.Name="Toast"
local defaults={Coins=0,Score=0,Time=0,Dash=0}
local function setup(p)
 local folder=p:FindFirstChild("leaderstats")
 if not folder then folder=Instance.new("Folder");folder.Name="leaderstats";folder.Parent=p end
 for _,n in ipairs({"Coins","Score","Time"}) do
  local v=folder:FindFirstChild(n) or Instance.new("IntValue")
  v.Name=n;v.Value=v.Value or defaults[n];v.Parent=folder
 end
 if p:FindFirstChild("DashOwned") then return folder end
 local dashOwned=Instance.new("BoolValue");dashOwned.Name="DashOwned";dashOwned.Value=false;dashOwned.Parent=p
 local ok,data=pcall(function() return store:GetAsync("u_"..p.UserId) end)
 if ok and type(data)=="table" then for _,n in ipairs({"Coins","Score","Time"}) do folder[n].Value=tonumber(data[n]) or 0 end;dashOwned.Value=data.Dash==1 end end
 local t=0
 task.spawn(function() while p.Parent do task.wait(1);t+=1;folder.Time.Value+=1 end end)
end
local function save(p)
 local f=p:FindFirstChild("leaderstats");if not f then return end
 local d={Coins=f.Coins.Value,Score=f.Score.Value,Time=f.Time.Value,Dash=(p:FindFirstChild("DashOwned") and p.DashOwned.Value) and 1 or 0}
 local ok,err=pcall(function() store:UpdateAsync("u_"..p.UserId,function() return d end) end)
 if not ok then warn("Save failed",p.Name,err) end
end
Players.PlayerAdded:Connect(setup)
-- Studio can start this script after the player already exists.
for _,p in ipairs(Players:GetPlayers()) do
 task.spawn(setup,p)
end
Players.PlayerRemoving:Connect(save)
game:BindToClose(function() for _,p in ipairs(Players:GetPlayers()) do save(p) end end)
 dash.OnServerEvent:Connect(function(p)
 local f=p:FindFirstChild("leaderstats");local owned=p:FindFirstChild("DashOwned");local cost=Config.DASH_COST or 50
 if f and owned and not owned.Value and f.Coins.Value>=cost then f.Coins.Value-=cost;owned.Value=true;toast:FireClient(p,"Рывок куплен! Нажми Q");else toast:FireClient(p,owned and owned.Value and "Рывок уже куплен" or ("Нужно "..cost.." монет")) end
end)
