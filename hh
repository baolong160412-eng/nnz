local Players = game:GetService("Players")
local UserInputService = game:GetService("UserInputService")
local LocalPlayer = Players.LocalPlayer
local Mouse = LocalPlayer:GetMouse()

-- Hook hoặc can thiệp vào vị trí bấm của chuột
UserInputService.InputBegan:Connect(function(input, gameProcessed)
    if gameProcessed then return end
    
    if input.UserInputType == Enum.UserInputType.MouseButton1 then
        local character = LocalPlayer.Character
        if not character then return end
        
        local rootPart = character:FindFirstChild("HumanoidRootPart")
        local tool = character:FindFirstChildOfClass("Tool")
        
        -- Kiểm tra nếu đang cầm Bomb
        if tool and (tool.Name:lower():find("bomb") or tool.Name:lower():find("gold") or tool.Name:lower():find("c4")) then
            if rootPart then
                -- 1. Bẻ khớp tay xuống đất (Tạo animation thả dưới chân)
                local rightShoulder = character:FindFirstChild("Right Shoulder", true) or character:FindFirstChild("RightShoulder", true)
                if rightShoulder then
                    rightShoulder.C0 = CFrame.new(1, -0.5, 0) * CFrame.Angles(-math.rad(120), 0, 0)
                end
                
                -- 2. Đẩy gia tốc rơi của Bomb ngay dưới chân (Không đụng đến Camera/Shiftlock)
                task.spawn(function()
                    local handle = tool:FindFirstChild("Handle")
                    if handle then
                        handle.CFrame = CFrame.new(rootPart.Position - Vector3.new(0, 3, 0))
                    end
                end)
                
                -- 3. Trả lại tư thế tay ban đầu (Màn hình mượt 100%, không bị rung)
                task.delay(0.08, function()
                    if rightShoulder then
                        rightShoulder.C0 = CFrame.new(1, 0.5, 0) * CFrame.Angles(0, 0, 0)
                    end
                end)
            end
        end
    end
end)
