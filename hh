local Players = game:GetService("Players")
local UserInputService = game:GetService("UserInputService")
local Workspace = game:GetService("Workspace")
local RunService = game:GetService("RunService")
local LocalPlayer = Players.LocalPlayer

UserInputService.InputBegan:Connect(function(input, gameProcessed)
    if gameProcessed then return end
    
    if input.UserInputType == Enum.UserInputType.MouseButton1 then
        local character = LocalPlayer.Character
        if not character then return end
        
        local rootPart = character:FindFirstChild("HumanoidRootPart")
        local tool = character:FindFirstChildOfClass("Tool")
        
        -- Kiểm tra nếu đang cầm Bomb
        if tool and (tool.Name:lower():find("bomb") or tool.Name:lower():find("gold") or tool.Name:lower():find("c4")) then
            
            -- Vòng lặp liên tục trong 0.2 giây để "bắt" quả Bomb ngay khi nó vừa xuất hiện
            local startTime = tick()
            local connection
            
            connection = RunService.Heartbeat:Connect(function()
                if tick() - startTime > 0.25 then
                    connection:Disconnect()
                    return
                end
                
                if rootPart then
                    -- Quét tất cả vật thể gần nhân vật
                    for _, obj in pairs(Workspace:GetChildren()) do
                        if obj:IsA("BasePart") or obj:IsA("Model") then
                            local name = obj.Name:lower()
                            -- Nhận diện Bomb đã thả ra Workspace
                            if (name:find("bomb") or name:find("gold") or name:find("handle")) and not obj:IsDescendantOf(character) then
                                local part = obj:IsA("BasePart") and obj or obj:FindFirstChildWhichIsA("BasePart")
                                if part then
                                    -- Ép dính chặt vào dưới lòng bàn chân 100%
                                    part.CFrame = CFrame.new(rootPart.Position - Vector3.new(0, 2.8, 0))
                                    part.Velocity = Vector3.new(0, -150, 0) -- Hút thẳng xuống mặt đất
                                    connection:Disconnect()
                                    break
                                end
                            end
                        end
                    end
                end
            end)
            
        end
    end
end)
