local p=game.Players.LocalPlayer
local gui=Instance.new("ScreenGui");gui.Name="RobloxQuestHUD";gui.ResetOnSpawn=false;gui.Parent=p:WaitForChild("PlayerGui")
local frame=Instance.new("Frame");frame.Size=UDim2.fromOffset(280,125);frame.Position=UDim2.fromOffset(16,16);frame.BackgroundColor3=Color3.fromRGB(16,29,45);frame.BackgroundTransparency=.12;frame.Parent=gui
local function label(y,text,size) local l=Instance.new("TextLabel");l.Size=UDim2.new(1,-20,0,26);l.Position=UDim2.fromOffset(10,y);l.BackgroundTransparency=1;l.TextColor3=Color3.new(1,1,1);l.TextXAlignment=Enum.TextXAlignment.Left;l.Font=Enum.Font.GothamBold;l.TextSize=size or 18;l.Text=text;l.Parent=frame;return l end
local title=label(8,"ROBLOXQUEST",20);local coins=label(42,"Монеты: 0",18);local score=label(70,"Счёт: 0   Время: 0",16);local hint=label(98,"B купить рывок • Q рывок",12)
local f=p:WaitForChild("leaderstats",15)
if not f then
 warn("[RobloxQuestHUD] leaderstats не созданы сервером")
 return
end
local function update() coins.Text="Монеты: "..f.Coins.Value;score.Text="Счёт: "..f.Score.Value.."   Время: "..f.Time.Value end
for _,v in ipairs({f.Coins,f.Score,f.Time}) do v.Changed:Connect(update) end;update()
