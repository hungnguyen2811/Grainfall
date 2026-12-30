#pragma once

// Các con số có thể chỉnh. Sửa ở đây rồi build lại.
namespace config {

inline constexpr int kGridWidth = 400;   // số ô theo chiều ngang
inline constexpr int kGridHeight = 250;  // số ô theo chiều dọc
inline constexpr int kCellSize = 3;      // mỗi ô vẽ thành 3 x 3 pixel

inline constexpr int kTargetFps = 60;
inline constexpr double kStepsPerSecond = 120.0;  // tốc độ mô phỏng
inline constexpr int kMaxStepsPerFrame = 8;       // giới hạn khi máy chạy chậm

inline constexpr float kMaxBrushRadius = 40.0f;  // tính bằng ô

}  // namespace config
