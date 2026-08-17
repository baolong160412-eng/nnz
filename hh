local Players = game:GetService("Players")
local UserInputService = game:GetService("UserInputService")
local Workspace = game:GetService("Workspace")
local LocalPlayer = Players.LocalPlayer

UserInputService.InputBegan:Connect(function(input, gameProcessed)
    if gameProcessed then return end
    
    if input.UserInputType == Enum.UserInputType.MouseButton1 then
        local character = LocalPlayer.Character
        if not character then return end
        
        local rootPart = character:FindFirstChild("HumanoidRootPart")
        local tool = character:FindFirstChildOfClass("Tool")
        
        -- Chỉ chạy khi cầm Bomb
        if tool and (tool.Name:lower():find("bomb") or tool.Name:lower():find("gold") or tool.Name:lower():find("c4")) then
            
            if rootPart then
                -- Lưu lại hướng cũ
                local oldCFrame = rootPart.CFrame
                
                -- 1. Ép nhân vật quay thẳng xuống chân (Qua mặt Shiftlock hoàn toàn)
                rootPart.CFrame = CFrame.new(rootPart.Position, rootPart.Position - Vector3.new(0, 10, 0))
                
                -- 2. Đập thẳng tay xuống đất
                local rightShoulder = character:FindFirstChild("Right Shoulder", true) or character:FindFirstChild("RightShoulder", true)
                if rightShoulder then
                    rightShoulder.C0 = CFrame.new(1, -0.5, 0) * CFrame.Angles(-math.rad(120), 0, 0)
                end
                
                -- 3. Trả lại tư thế ban đầu sau 1 Frame (Màn hình hoàn toàn không giật)
                task.delay(0.03, function()
                    if rootPart then
                        rootPart.CFrame = oldCFrame
                    end
                    if rightShoulder then
                        rightShoulder.C0 = CFrame.new(1, 0.5, 0) * CFrame.Angles(0, 0, 0)
                    end
                end)
            end
            
        end
    end
end)
