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
| `sim_bench`  | Đo hiệu năng không cần cửa sổ (giai đoạn 4)         | `sim`           |

`sim` không được include raylib. Nhờ vậy test chạy được mà không mở cửa sổ.

## Cách cập nhật lưới

Các cách đã cân nhắc:

1. **Một lưới, sửa tại chỗ (đã chọn).** Quét từ hàng dưới lên hàng trên. Mỗi lần
   di chuyển là một phép đổi chỗ hai ô, nên số hạt không thể tăng hay giảm.
2. **Hai lưới luân phiên.** Đọc lưới cũ, ghi lưới mới. Hai hạt có thể cùng chọn
   một ô trống, phải thêm bước phân xử nếu không sẽ mất hạt.
3. **Lân cận Margolus (khối 2 x 2).** Dễ chạy song song nhưng luật khó đọc.

Quy tắc chung:

- Mỗi hạt di chuyển tối đa một lần trong mỗi bước. Mỗi ô có dấu "đã di chuyển trong
  bước này", xóa ở đầu bước. Hạt bị đẩy đi cũng tính là đã di chuyển, nên hai hạt cát
  chồng nhau không thể đẩy cùng một ô nước lên hai lần trong một bước.
- Không thiên lệch trái hoặc phải: hướng quét của mỗi hàng và hướng trượt của mỗi
  hạt đều chọn ngẫu nhiên.
- Mọi số ngẫu nhiên lấy từ một bộ sinh có seed. Cùng seed thì cùng kết quả.

## Luật vật liệu

- **Cát:** rơi một ô. Bị chặn thì trượt chéo xuống. Chỉ trượt khi ô bên cạnh cũng
  trống, để cát không lọt qua khe chéo của vách đá mỏng. Đổi chỗ với nước.
- **Nước:** rơi một ô. Bị chặn thì chảy ngang, tối đa `World::kWaterSpread` ô trong
  một lần di chuyển, và dừng lại ngay khi phía dưới có hố.
- **Đá:** đứng yên.
- **Gỗ:** đứng yên, bắt lửa từ ô lửa kề bên.
- **Lửa:** đứng yên, cháy hết thì biến mất. Chạm nước thì ô lửa thành khói, ô nước
  giữ nguyên.
- **Khói:** bay lên rồi tan dần. Cát và nước rơi xuyên qua khói bằng cách đổi chỗ.

## Các quyết định khác

- Mô phỏng chạy 120 bước mỗi giây, độc lập với FPS. Khi máy chậm, số bước mỗi
  khung hình bị giới hạn: game chạy chậm lại thay vì bị treo.
- Cọ vẽ đè lên vật liệu cũ. Hai vị trí chuột liên tiếp được nối bằng một đoạn thẳng.
- Phím 1-6 cố định theo thứ tự: cát, nước, đá, gỗ, lửa, khói. Phím của vật liệu
  chưa làm thì chưa có tác dụng.

## Giai đoạn

1. Cửa sổ, lưới, vẽ bằng chuột, cát và đá.
2. Nước và tương tác giữa cát với nước.
3. Gỗ, lửa, khói.
4. Đo hiệu năng, tối ưu, tăng dần kích thước lưới. Lưới 800 x 500 với ô 3 pixel
   cao 1500 pixel, lớn hơn màn hình 1440 pixel, nên lúc đó phải giảm cỡ ô.
