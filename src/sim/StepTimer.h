#pragma once

namespace sim {

// Đổi thời gian thực thành số bước mô phỏng cần chạy.
// Nhờ vậy tốc độ rơi của cát không phụ thuộc vào FPS.
class StepTimer {
public:
    StepTimer(double stepsPerSecond, int maxStepsPerFrame)
        : stepsPerSecond_(stepsPerSecond), maxStepsPerFrame_(maxStepsPerFrame) {}

    // Trả về số bước cần chạy cho khung hình vừa rồi. Phần lẻ để dành cho lần sau.
    int advance(double elapsedSeconds) {
        pendingSteps_ += elapsedSeconds * stepsPerSecond_;
        if (pendingSteps_ >= maxStepsPerFrame_) {
            // Máy không theo kịp: bỏ phần nợ, chấp nhận game chạy chậm lại.
            pendingSteps_ = 0.0;
            return maxStepsPerFrame_;
        }
        const int steps = static_cast<int>(pendingSteps_);
        pendingSteps_ -= steps;
        return steps;
    }

private:
    double stepsPerSecond_;
    int maxStepsPerFrame_;
    double pendingSteps_ = 0.0;
};

}  // namespace sim
