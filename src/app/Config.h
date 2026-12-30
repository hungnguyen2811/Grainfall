#pragma once

// Các con số có thể chỉnh. Sửa ở đây rồi build lại.
namespace config {

inline constexpr int kGridWidth = 800;   // số ô theo chiều ngang
inline constexpr int kGridHeight = 500;  // số ô theo chiều dọc
inline constexpr int kCellSize = 2;      // mỗi ô vẽ thành 2 x 2 pixel

inline constexpr int kTargetFps = 60;
inline constexpr double kStepsPerSecond = 180.0;  // tốc độ mô phỏng
inline constexpr int kMaxStepsPerFrame = 4;       // giới hạn khi máy chạy chậm

inline constexpr float kStartBrushRadius = 6.0f;  // tính bằng ô
inline constexpr float kMaxBrushRadius = 60.0f;

}  // namespace config
