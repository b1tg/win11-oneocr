# Hướng dẫn đơn giản: Cách sử dụng công cụ OCR Windows 11

Hướng dẫn này dành cho những người muốn sử dụng tính năng nhận dạng văn bản (OCR) chất lượng cao của Windows 11 trong các dự án cá nhân, ngay cả khi bạn không phải là lập trình viên chuyên nghiệp.

---

## 1. Bạn cần chuẩn bị những gì?
*   **Máy tính chạy Windows 11**: Công cụ này sử dụng các tính năng được xây dựng sẵn trong Windows 11.
*   **Công cụ chính**: Tệp `ocr.exe` (bạn sẽ tạo/biên dịch tệp này).
*   **3 tệp đặc biệt**: Đây là "bộ não" của ứng dụng, được lấy từ công cụ Snipping Tool của Windows 11.

---

## 2. Cách lấy "bộ não" (Các tệp OCR)
Công cụ OCR này thuộc bản quyền của Microsoft. Để sử dụng, bạn cần sao chép 3 tệp từ Snipping Tool chính thức.

1.  Mở trình duyệt web và truy cập [https://store.rg-adguard.net](https://store.rg-adguard.net).
2.  Trong ô nhập liệu, dán liên kết này: `https://apps.microsoft.com/detail/9mz95kl8mr0l`.
3.  Nhấn nút có dấu tích (check).
4.  Tìm tệp có đuôi `.msixbundle` (thường bắt đầu bằng `Microsoft.ScreenSketch`). Tải xuống bản mới nhất (thường nằm ở cuối danh sách).
5.  Tìm tệp bạn vừa tải về. Chuột phải vào tệp và chọn **Rename** (Đổi tên). Thêm `.zip` vào cuối tên tệp (ví dụ: `ten_tep.msixbundle.zip`).
6.  Mở tệp "zip" đó ra và tìm một tệp khác có tên `SnippingToolApp_..._x64.msix`.
7.  Sao chép tệp `.msix` đó ra màn hình chính (Desktop) và cũng đổi tên nó bằng cách thêm `.zip` vào cuối.
8.  Mở tệp zip mới này và vào thư mục `SnippingTool`.
9.  Tìm **3 tệp sau** và sao chép chúng vào thư mục bạn dự định đặt công cụ OCR:
    *   `oneocr.dll`
    *   `oneocr.onemodel`
    *   `onnxruntime.dll`

---

## 3. Cách biên dịch công cụ (Dành cho người mới bắt đầu)
Nếu bạn chỉ có mã nguồn và cần biến nó thành một chương trình chạy được (`ocr.exe`):

1.  **Cài đặt Visual Studio**: Tải xuống phiên bản "Community" miễn phí từ Microsoft. Trong quá trình cài đặt, hãy tích vào ô **"Desktop development with C++"**.
2.  **Tải OpenCV**:
    *   Truy cập [opencv.org](https://opencv.org/releases/) và tải phiên bản dành cho Windows.
    *   Chạy tệp vừa tải để giải nén (ví dụ: giải nén vào `C:\opencv`).
3.  **Chuẩn bị biên dịch**:
    *   Mở thư mục chứa các tệp mã nguồn (`ocr.cpp`, `build.bat`).
    *   Chuột phải vào tệp `build.bat` và chọn **Edit** (Chỉnh sửa).
    *   Thay đổi dòng `set OPENCV_DIR=...` thành đường dẫn nơi bạn đã giải nén OpenCV (ví dụ: `set OPENCV_DIR=C:\opencv\build`). Lưu và đóng lại.
4.  **Chạy lệnh biên dịch**:
    *   Tìm kiếm **"Developer Command Prompt for VS"** trong Start Menu và mở nó lên.
    *   Gõ `cd` kèm một dấu cách, sau đó kéo thư mục chứa mã nguồn của bạn vào cửa sổ đó. Nhấn Enter.
    *   Gõ `build.bat` và nhấn Enter.
    *   Nếu mọi việc suôn sẻ, bạn sẽ thấy tệp `ocr.exe` xuất hiện trong thư mục!

---

## 4. Cách sử dụng công cụ
Sau khi bạn đã có `ocr.exe` và **3 tệp đặc biệt** trong cùng một thư mục:

1.  Mở **Command Prompt** (tìm `cmd` trong Start Menu).
2.  Di chuyển đến thư mục của bạn bằng lệnh `cd` (giống như bước biên dịch ở trên).
3.  Gõ lệnh sau và nhấn Enter:
    ```cmd
    ocr.exe "C:\Duong\Dan\Den\Anh\Cua\Ban.jpg"
    ```
    *(Thay thế đường dẫn bằng vị trí thực tế của bức ảnh bạn muốn đọc)*.

### Kết quả có ý nghĩa gì?
*   Công cụ sẽ liệt kê từng dòng văn bản mà nó tìm thấy.
*   Các con số `BBox` (Bounding Box) cho bạn biết chính xác vị trí của văn bản đó trên ảnh (rất hữu ích nếu bạn là người phát triển ứng dụng!).

---

## 5. Xử lý lỗi thường gặp
*   **"Failed to load oneocr.dll"**: Đảm bảo 3 tệp bạn đã sao chép ở Bước 2 nằm cùng thư mục với `ocr.exe`.
*   **"Can't read image!"**: Kiểm tra xem đường dẫn ảnh có đúng không. Nếu đường dẫn có khoảng trắng, hãy nhớ đặt nó trong dấu "ngoặc kép".
*   **"OCR model loaded... sau đó bị văng"**: Lỗi này thường xảy ra nếu tệp `oneocr.onemodel` bị thiếu hoặc bị hỏng. Hãy thử sao chép lại tệp đó từ thư mục Snipping Tool.
