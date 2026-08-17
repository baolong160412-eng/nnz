local Players = game:GetService("Players")
local Workspace = game:GetService("Workspace")
local UserInputService = game:GetService("UserInputService")
local RunService = game:GetService("RunService")
local LocalPlayer = Players.LocalPlayer

UserInputService.InputBegan:Connect(function(input, gameProcessed)
    if gameProcessed then return end
    
    if input.UserInputType == Enum.UserInputType.MouseButton1 then
        local character = LocalPlayer.Character
        if not character then return end
        
        local rootPart = character:FindFirstChild("HumanoidRootPart")
        local tool = character:FindFirstChildOfClass("Tool")
        
        -- Chỉ xử lý khi cầm Bomb
        if tool and (tool.Name:lower():find("bomb") or tool.Name:lower():find("gold") or tool.Name:lower():find("c4")) then
            
            -- Lắng nghe ngay khi Bomb văng ra Workspace
            task.spawn(function()
                local bombPart = nil
                local timer = 0
                
                -- Tìm quả Bomb trong 0.2s đầu
                while timer < 0.2 and not bombPart do
                    for _, obj in pairs(Workspace:GetChildren()) do
                        if (obj.Name:lower():find("bomb") or obj.Name:lower():find("gold")) and not obj:IsDescendantOf(character) then
                            bombPart = obj:IsA("BasePart") and obj or obj:FindFirstChildWhichIsA("BasePart")
                            break
                        end
                    end
                    timer = timer + task.wait()
                end
                
                -- NẾU TÌM THẤY BOMB: DÁN CHẶT VÀO CHÂN
                if bombPart and rootPart then
                    -- 1. Tạo mối nối vật lý dán cứng Bomb vào dưới chân
                    local weld = Instance.new("WeldConstraint")
                    weld.Part0 = rootPart
                    weld.Part1 = bombPart
                    weld.Parent = bombPart
                    
                    -- 2. Ép vị trí Bomb nằm cố định ngay dưới chân
                    bombPart.CFrame = rootPart.CFrame * CFrame.new(0, -3, 0)
                    
                    -- 3. Hủy mối nối sau 0.3s (để bomb nổ/hoạt động bình thường)
                    task.delay(0.3, function()
                        if weld then weld:Destroy() end
                    end)
                end
            end)
            
        end
    end
end)
