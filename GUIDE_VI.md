# Hướng dẫn đơn giản: Cách sử dụng công cụ OCR Windows 11

Hướng dẫn này dành cho những người muốn sử dụng tính năng nhận dạng văn bản (OCR) chất lượng cao của Windows 11 trong các dự án cá nhân, ngay cả khi bạn không phải là lập trình viên chuyên nghiệp.

---

## 1. Bạn cần chuẩn bị những gì?
*   **Máy tính chạy Windows 11**: Công cụ này sử dụng các tính năng có sẵn trong Windows 11.
*   **Visual Studio**: Bản "Community" miễn phí, chọn "Desktop development with C++" khi cài đặt.
*   **OpenCV**: Tải và giải nén từ [opencv.org](https://opencv.org/releases/).

---

## 2. Cài đặt nhanh (Cách dễ nhất)
Chúng tôi đã tự động hóa hầu hết các bước. Nếu máy tính Windows 11 của bạn đã cài Snipping Tool, tập lệnh biên dịch sẽ tự lo mọi việc.

1.  **Chuẩn bị OpenCV**: Giải nén OpenCV vào một thư mục (ví dụ: `C:\opencv`).
2.  **Chỉnh sửa `build.bat`**: Chuột phải vào `build.bat`, chọn **Edit**, và sửa thành `set OPENCV_DIR=C:\opencv\build`.
3.  **Biên dịch**:
    *   Mở **"Developer Command Prompt for VS"** từ Start Menu.
    *   Dùng lệnh `cd` để vào thư mục dự án.
    *   Gõ `build.bat` và nhấn Enter.

Tập lệnh sẽ tự động tìm `oneocr.dll`, `oneocr.onemodel`, và `onnxruntime.dll` từ hệ thống và sao chép chúng vào thư mục của bạn!

---

## 3. Cài đặt thủ công (Nếu cách trên thất bại)
Nếu tập lệnh tự động không tìm thấy tệp, bạn cần sao chép chúng thủ công:

1.  Truy cập [https://store.rg-adguard.net](https://store.rg-adguard.net).
2.  Dán liên kết: `https://apps.microsoft.com/detail/9mz95kl8mr0l`.
3.  Tải về tệp `.msixbundle` mới nhất.
4.  Đổi tên thành `.zip`, mở ra và tìm tệp `SnippingToolApp_..._x64.msix`.
5.  Đổi tên tệp `.msix` đó thành `.zip`, mở ra và vào thư mục `SnippingTool`.
6.  Sao chép `oneocr.dll`, `oneocr.onemodel`, và `onnxruntime.dll` vào thư mục dự án của bạn.

---

## 4. Cách sử dụng
1.  Mở **Command Prompt** (`cmd`).
2.  Di chuyển vào thư mục của bạn.
3.  Gõ lệnh:
    ```cmd
    ocr.exe "C:\Duong\Dan\Den\Anh\Cua\Ban.jpg"
    ```

---

## 5. Xử lý lỗi
*   **Lỗi quyền truy cập (Permissions)**: Nếu việc tự động lấy tệp thất bại, hãy thử chạy "Developer Command Prompt" với quyền **Administrator**.
*   **"Failed to load oneocr.dll"**: Kiểm tra xem 3 tệp cần thiết đã có trong thư mục chưa.
*   **"Can't read image!"**: Đảm bảo đường dẫn ảnh đúng và được đặt trong "ngoặc kép" nếu có khoảng trắng.
