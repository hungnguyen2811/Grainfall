#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace sim {

// Chia lưới thành các khối vuông và nhớ khối nào còn hoạt động. Khối không có gì
// thay đổi thì "ngủ", và bước sau không cần quét khối đó.
class ActivityMap {
public:
    static constexpr int kChunkSize = 32;

    ActivityMap(int gridWidth, int gridHeight)
        : gridWidth_(gridWidth),
          gridHeight_(gridHeight),
          columns_((gridWidth + kChunkSize - 1) / kChunkSize),  // chia làm tròn lên
          rows_((gridHeight + kChunkSize - 1) / kChunkSize),
          awake_(static_cast<std::size_t>(columns_) * static_cast<std::size_t>(rows_)),
          awakeNextStep_(awake_.size()) {}

    int columns() const { return columns_; }
    int rows() const { return rows_; }
    bool isAwake(int column, int row) const { return awake_[indexOf(column, row)] != 0; }

    // Bắt đầu một bước mới. Khối nào không được đánh thức ở bước trước sẽ ngủ.
    void beginStep() {
        std::swap(awake_, awakeNextStep_);
        std::ranges::fill(awakeNextStep_, std::uint8_t{0});
    }

    // Báo rằng ô (x, y) vừa thay đổi. Tám ô xung quanh có thể di chuyển được nhờ thay
    // đổi này, nên khối chứa chúng cũng phải thức, ngay trong bước này và cả bước sau.
    void wake(int x, int y) {
        const int firstColumn = std::max(x - 1, 0) / kChunkSize;
        const int lastColumn = std::min(x + 1, gridWidth_ - 1) / kChunkSize;
        const int firstRow = std::max(y - 1, 0) / kChunkSize;
        const int lastRow = std::min(y + 1, gridHeight_ - 1) / kChunkSize;
        for (int row = firstRow; row <= lastRow; ++row) {
            for (int column = firstColumn; column <= lastColumn; ++column) {
                awake_[indexOf(column, row)] = 1;
                awakeNextStep_[indexOf(column, row)] = 1;
            }
        }
    }

    // Chỉ giữ khối chứa ô (x, y) thức thêm một bước, không động tới khối bên cạnh.
    // Dùng khi ô chưa thay đổi gì mà hàng xóm cần biết, nhưng vẫn còn việc để làm.
    void keepAwake(int x, int y) {
        awakeNextStep_[indexOf(x / kChunkSize, y / kChunkSize)] = 1;
    }

private:
    std::size_t indexOf(int column, int row) const {
        return static_cast<std::size_t>(row * columns_ + column);
    }

    int gridWidth_;
    int gridHeight_;
    int columns_;
    int rows_;
    // Dùng std::uint8_t thay cho bool, vì std::vector<bool> nén 8 giá trị vào
    // một byte nên đọc và ghi chậm hơn.
    std::vector<std::uint8_t> awake_;
    std::vector<std::uint8_t> awakeNextStep_;
};

}  // namespace sim
