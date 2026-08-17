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
        
        if tool and (tool.Name:lower():find("bomb") or tool.Name:lower():find("gold") or tool.Name:lower():find("c4")) then
            
            -- Lắng nghe ngay lập tức ở cấp độ RenderFrame để triệt tiêu độ trễ
            local connection
            connection = RunService.RenderStepped:Connect(function()
                for _, obj in pairs(Workspace:GetChildren()) do
                    if (obj.Name:lower():find("bomb") or obj.Name:lower():find("gold")) and not obj:IsDescendantOf(character) then
                        local bombPart = obj:IsA("BasePart") and obj or obj:FindFirstChildWhichIsA("BasePart")
                        
                        if bombPart and rootPart then
                            -- Khóa CFrame Bomb dính sát tâm lòng bàn chân (-2.6 unit)
                            bombPart.CFrame = rootPart.CFrame * CFrame.new(0, -2.6, 0)
                            bombPart.Velocity = Vector3.new(rootPart.Velocity.X, -50, rootPart.Velocity.Z)
                            
                            connection:Disconnect()
                            break
                        end
                    end
                end
            end)
            
            -- Tự hủy sự kiện sau 0.2s nếu không thả bomb
            task.delay(0.2, function()
                if connection then connection:Disconnect() end
            end)
            
        end
    end
end)
