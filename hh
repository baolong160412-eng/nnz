local Players = game:GetService("Players")
local UserInputService = game:GetService("UserInputService")
local LocalPlayer = Players.LocalPlayer

-- Bắt sự kiện khi bạn bấm Chuột Trái (Mouse1)
UserInputService.InputBegan:Connect(function(input, gameProcessed)
    if gameProcessed then return end
    
    if input.UserInputType == Enum.UserInputType.MouseButton1 then
        local character = LocalPlayer.Character
        if not character then return end
        
        local tool = character:FindFirstChildOfClass("Tool")
        
        -- Chỉ kích hoạt Silent Aim khi đang cầm Bomb/Gold Bomb/C4
        if tool and (tool.Name:lower():find("bomb") or tool.Name:lower():find("gold") or tool.Name:lower():find("c4")) then
            
            -- Tìm khớp nối cánh tay phải của nhân vật
            local rightShoulder = character:FindFirstChild("Right Shoulder", true) or character:FindFirstChild("RightShoulder", true)
            
            if rightShoulder then
                -- 1. SILENT AIM: Bẻ cánh tay cầm bomb chĩa thẳng xuống chân (-90 độ)
                rightShoulder.C0 = CFrame.new(1, 0.5, 0) * CFrame.Angles(-math.rad(90), 0, 0)
                
                -- 2. Trả cánh tay về tư thế bình thường sau 0.1 giây (Màn hình/Camera hoàn toàn không bị ảnh hưởng)
                task.delay(0.1, function()
                    if rightShoulder then
                        rightShoulder.C0 = CFrame.new(1, 0.5, 0) * CFrame.Angles(0, 0, 0)
                    end
                end)
            end
            
        end
    end
end)
