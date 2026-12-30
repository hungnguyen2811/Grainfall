# Grainfall

Game mô phỏng hạt cát (falling sand) viết bằng C++20 và raylib.

Có sáu vật liệu: cát, nước, đá, gỗ, lửa và khói. Thiết kế và luật mô phỏng nằm trong
[docs/design.md](docs/design.md).

## Cần có

- Trình biên dịch C++20. Trên Windows: Visual Studio hoặc Visual Studio Build Tools
  với phần "Desktop development with C++".
- CMake 3.25 trở lên (đã có sẵn trong Visual Studio).
- Git và mạng Internet ở lần build đầu, để CMake tải raylib 6.2 và doctest 2.5.3.

## Build và chạy trên Windows

Mở **Developer PowerShell for VS** từ Start Menu. Dùng cửa sổ này vì `cmake` thường
không có trong PATH của PowerShell thông thường. Sau đó:

```powershell
cd D:\Project\Grainfall
cmake --preset default                      # cấu hình, chỉ cần chạy lần đầu
cmake --build --preset release --parallel   # build
.\build\Release\grainfall.exe               # chạy
```

Khi sửa code, chỉ cần chạy lại hai lệnh cuối.

## Chạy test

```powershell
ctest --preset release
```

Lệnh này không tự build lại, nên hãy build trước.

## Đo hiệu năng

```powershell
.\build\Release\sim_bench.exe
```

Chương trình in số mili giây của một bước mô phỏng ở ba cỡ lưới. Số liệu trước và sau khi
tối ưu nằm trong [docs/design.md](docs/design.md).

## Build để tìm lỗi

| Mục đích                                 | Lệnh                                                       | Kết quả nằm ở        |
|------------------------------------------|------------------------------------------------------------|----------------------|
| Debug, có kiểm tra `assert`              | `cmake --build --preset debug --parallel`                  | `build\Debug`        |
| AddressSanitizer, bắt lỗi truy cập bộ nhớ | `cmake --preset asan` rồi `cmake --build --preset asan --parallel` | `build-asan\Debug`   |

Chạy test tương ứng bằng `ctest --preset debug` và `ctest --preset asan`. Hai bản này
chậm hơn bản Release nhiều. Để chơi, hãy dùng bản Release.

## Điều khiển

| Phím hoặc chuột | Tác dụng                                      |
|-----------------|-----------------------------------------------|
| Chuột trái      | Vẽ vật liệu đang chọn                         |
| Chuột phải      | Xóa                                           |
| Lăn chuột       | Đổi cỡ cọ                                     |
| 1               | Cát                                           |
| 2               | Nước                                          |
| 3               | Đá                                            |
| 4               | Gỗ                                            |
| 5               | Lửa                                           |
| 6               | Khói                                          |
| Space           | Tạm dừng hoặc chạy tiếp                       |
| N               | Chạy một bước khi đang tạm dừng (giữ để lặp)  |
| C               | Xóa hết                                       |
| Esc             | Thoát                                         |

## Cấu trúc

- `src/sim/`: phần mô phỏng, không phụ thuộc raylib.
- `src/app/`: cửa sổ, vẽ và nhập liệu.
- `tests/`: test cho phần mô phỏng.
- `bench/`: chương trình đo hiệu năng.

Kích thước lưới, cỡ ô và tốc độ mô phỏng nằm trong `src/app/Config.h`. Tốc độ
chảy, cháy và bay nằm trong `src/sim/World.h`, tuổi thọ của lửa và khói nằm trong
`src/sim/Material.h`.
