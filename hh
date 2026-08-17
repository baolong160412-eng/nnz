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
        
        if tool and (tool.Name:lower():find("bomb") or tool.Name:lower():find("gold") or tool.Name:lower():find("c4")) then
            
            -- Lắng nghe ngay khoảnh khắc Bomb rơi ra Workspace
            local connection
            connection = Workspace.ChildAdded:Connect(function(child)
                -- Kiểm tra xem vật thể mới xuất hiện có phải là quả Bomb vừa thả không
                if child.Name:lower():find("bomb") or child.Name:lower():find("gold") or child:FindFirstChild("Handle") then
                    local handle = child:FindFirstChild("Handle") or child
                    if handle:IsA("BasePart") then
                        task.wait() -- Đợi 1 tick chuẩn của engine
                        
                        -- Ép Bomb Teleport về chính xác dưới chân 100% bất chấp Shiftlock
                        if rootPart then
                            handle.CFrame = CFrame.new(rootPart.Position - Vector3.new(0, 2.5, 0))
                            handle.Velocity = Vector3.new(0, -100, 0) -- Hút thẳng xuống đất
                        end
                    end
                    connection:Disconnect() -- Hủy sự kiện sau khi xử lý xong
                end
            end)
            
            -- Tự ngắt kết nối sau 0.5s để tránh rác RAM nếu không thả bomb
            task.delay(0.5, function()
                if connection then connection:Disconnect() end
            end)
            
        end
    end
end)
