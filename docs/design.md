# Thiết kế Grainfall

## Mục đích

Game mô phỏng hạt cát bằng C++20 và raylib, làm để học C++. Khi phải chọn giữa
code ngắn, code nhanh và code dễ đọc, ưu tiên dễ đọc. Tối ưu chỉ làm ở giai đoạn
4 và phải có số liệu trước và sau.

## Cấu trúc

| Target       | Vai trò                                             | Phụ thuộc       |
|--------------|-----------------------------------------------------|-----------------|
| `sim`        | Vật liệu, lưới, luật, số ngẫu nhiên, nhịp mô phỏng  | không           |
| `grainfall`  | Cửa sổ, vẽ, nhập liệu                               | `sim`, raylib   |
| `sim_tests`  | Test phần mô phỏng                                  | `sim`, doctest  |
| `sim_bench`  | Đo hiệu năng không cần cửa sổ                       | `sim`           |

`sim` không được include raylib. Nhờ vậy test chạy được mà không mở cửa sổ.

## Cách cập nhật lưới

Các cách đã cân nhắc:

1. **Một lưới, sửa tại chỗ (đã chọn).** Quét từ hàng dưới lên hàng trên. Mỗi lần
   di chuyển là một phép đổi chỗ hai ô, nên số hạt không thể tăng hay giảm.
2. **Hai lưới luân phiên.** Đọc lưới cũ, ghi lưới mới. Hai hạt có thể cùng chọn
   một ô trống, phải thêm bước phân xử nếu không sẽ mất hạt.
3. **Lân cận Margolus (khối 2 x 2).** Dễ chạy song song nhưng luật khó đọc.

Quy tắc chung:

- Mỗi hạt di chuyển hoặc biến đổi tối đa một lần trong mỗi bước. Mỗi ô có dấu `updated`,
  xóa ở đầu bước. Hạt bị đẩy đi cũng tính là đã di chuyển, nên hai hạt cát chồng nhau
  không thể đẩy cùng một ô nước lên hai lần. Ô gỗ vừa bắt lửa cũng được đánh dấu, nên
  lửa lan tối đa một ô mỗi bước.
- Nếu ô dưới đi vào được nhưng hạt ở đó vừa di chuyển, hạt bên trên chờ bước sau. Nó
  không trượt, vì không thật sự bị chặn.
- Không thiên lệch trái hoặc phải: hướng quét của mỗi hàng và hướng trượt của mỗi
  hạt đều chọn ngẫu nhiên.
- Mọi số ngẫu nhiên lấy từ một bộ sinh có seed. Cùng seed thì cùng kết quả.

## Luật vật liệu

- **Cát:** rơi một ô. Bị chặn thì trượt chéo xuống. Chỉ trượt khi ô bên cạnh cũng
  trống, để cát không lọt qua khe chéo của vách đá mỏng. Đổi chỗ với nước.
- **Nước:** rơi một ô. Bị chặn thì chảy ngang, tối đa `World::kWaterSpread` ô trong
  một lần di chuyển, và dừng lại ngay khi phía dưới có hố.
- **Đá:** đứng yên.
- **Gỗ:** đứng yên. Mỗi bước, mỗi ô lửa kề bên (trên, dưới, trái, phải) đốt cháy nó với
  xác suất 1/`kIgniteOneIn`.
- **Lửa:** đứng yên, hết tuổi thọ thì biến mất. Chạm nước thì ô lửa thành khói, ô nước
  giữ nguyên. Lửa chạm nước không đốt gỗ nữa.
- **Khói:** mỗi bước bay lên với xác suất 1/`kSmokeRiseOneIn`, khoảng một nửa số lần bay
  chéo. Bị trần chặn thì sang ngang. Hết tuổi thọ thì biến mất. Cát và nước rơi xuyên qua
  khói bằng cách đổi chỗ.
- **Tuổi thọ** của lửa và khói chọn ngẫu nhiên khi ô được tạo, nên chúng tắt và tan dần
  chứ không biến mất cùng lúc.

## Các quyết định khác

- Mô phỏng chạy 180 bước mỗi giây, độc lập với FPS. Khi máy chậm, số bước mỗi
  khung hình bị giới hạn: game chạy chậm lại thay vì bị treo.
- Cọ vẽ đè lên vật liệu cũ. Hai vị trí chuột liên tiếp được nối bằng một đoạn thẳng.
- Phím 1-6 cố định theo thứ tự: cát, nước, đá, gỗ, lửa, khói.

## Hiệu năng

Đo bằng `sim_bench` bản Release trên Intel Core i7-8665U. Đơn vị là mili giây, mỗi số là
trung bình của hai lượt đo xen kẽ. Hai lượt lệch nhau tới khoảng 40%, nên chỉ những chênh
lệch lớn mới có ý nghĩa.

| Một bước mô phỏng       | Lưới        | Trước | Sau  |
|-------------------------|-------------|-------|------|
| Lưới trống              | 400 x 250   | 0,50  | 0,01 |
|                         | 800 x 500   | 1,80  | 0,04 |
|                         | 1600 x 1000 | 8,10  | 0,14 |
| Cát và nước đã lắng     | 400 x 250   | 2,24  | 0,07 |
|                         | 800 x 500   | 7,26  | 0,41 |
|                         | 1600 x 1000 | 27,5  | 1,04 |
| Cảnh giống lúc chơi     | 400 x 250   | 1,51  | 0,51 |
|                         | 800 x 500   | 4,94  | 2,07 |
|                         | 1600 x 1000 | 22,7  | 5,17 |
| Trộn ngẫu nhiên cả lưới | 400 x 250   | 4,40  | 4,46 |
|                         | 800 x 500   | 14,6  | 18,0 |
|                         | 1600 x 1000 | 59,8  | 62,5 |

| Vẽ một khung hình, mọi vật liệu | Trước | Sau  |
|---------------------------------|-------|------|
| 400 x 250                       | 2,08  | 0,57 |
| 800 x 500                       | 6,69  | 1,51 |
| 1600 x 1000                     | 26,6  | 4,68 |

Ba thay đổi:

1. **Vùng ngủ** (`ActivityMap`). Lưới chia thành khối 32 x 32. Khối không có gì thay đổi
   thì bước sau không cần quét. Đây là phần lợi lớn nhất.
2. **Bớt số ngẫu nhiên.** Thay `std::mt19937` bằng SplitMix64, và chỉ tung đồng xu khi hạt
   thật sự có hai lựa chọn. Nhờ vậy hạt bị kẹt không dùng số ngẫu nhiên nào, và bỏ qua
   khối ngủ cho kết quả giống hệt khi quét cả lưới. Có test kiểm tra điều này.
3. **Bảng màu tính sẵn** (`Renderer`). Tra bảng thay vì trộn màu cho từng ô mỗi khung hình.

Trường hợp trộn ngẫu nhiên cả lưới không nhanh hơn, vì ô nào cũng hoạt động nên không
khối nào ngủ được. Muốn cải thiện thì phải chạy nhiều luồng, đổi lại luật khó đọc hơn.

Lưới mặc định là 800 x 500, ô 2 pixel, 180 bước mỗi giây, tức 3 bước mỗi khung hình. Tính
từ bảng trên, cảnh giống lúc chơi cần khoảng 3 x 2,07 + 1,51 = 7,7 ms mỗi khung hình, dưới
mức 16,7 ms của 60 FPS. Trước khi tối ưu, con số đó là khoảng 21,5 ms. Lưới 1600 x 1000 với
ô 1 pixel cần 6 bước mỗi khung hình để cát rơi nhanh như cũ trên màn hình, tức khoảng 36 ms,
nên chưa đạt 60 FPS.

## Giai đoạn

1. Cửa sổ, lưới, vẽ bằng chuột, cát và đá.
2. Nước và tương tác giữa cát với nước.
3. Gỗ, lửa, khói.
4. Đo hiệu năng, tối ưu, tăng dần kích thước lưới.
