# Công cụ OCR của Windows 11 Snipping Tool (OneOCR)

Dự án này cung cấp giao diện dòng lệnh C++ cho công cụ OCR mạnh mẽ được tích hợp trong Windows 11 Snipping Tool (`oneocr.dll`). Nó cho phép bạn thực hiện nhận dạng văn bản chất lượng cao trên hình ảnh khi ngoại tuyến (offline).

## Yêu cầu hệ thống

- **Hệ điều hành**: Windows 11 (Đã thử nghiệm trên bản 23H2).
- **Trình biên dịch**: MSVC hỗ trợ C++20 (ví dụ: Visual Studio 2022).
- **Thư viện phụ thuộc**: OpenCV (Đã thử nghiệm với bản 4.6.0).
- **Tệp OCR**: Các tệp bản quyền từ Snipping Tool (xem phần Cài đặt).

## Cài đặt

### 1. Cài đặt OpenCV
Tải xuống và giải nén OpenCV vào máy tính của bạn. Đặt biến môi trường `OPENCV_DIR` trỏ đến thư mục `build` của OpenCV, hoặc chỉnh sửa trực tiếp tệp `build.bat`.

### 2. Lấy các tệp OCR
Công cụ này yêu cầu ba tệp cụ thể từ phiên bản Snipping Tool gần đây của Windows 11:
- `oneocr.dll`
- `oneocr.onemodel`
- `onnxruntime.dll`

#### Cách lấy các tệp này:
1. Truy cập [https://store.rg-adguard.net](https://store.rg-adguard.net).
2. Chọn **URL (link)** và dán: `https://apps.microsoft.com/detail/9mz95kl8mr0l`.
3. Tải xuống tệp `msixbundle` của `Microsoft.ScreenSketch` mới nhất.
4. Đổi tên tệp đã tải xuống thành `.zip` và giải nén.
5. Bên trong, tìm tệp `msix` của `SnippingToolApp` phù hợp với kiến trúc máy tính của bạn (thường là `x64`).
6. Đổi tên tệp `.msix` đó thành `.zip` và giải nén.
7. Các tệp cần thiết nằm trong thư mục `SnippingTool`.
8. **Sao chép 3 tệp này vào cùng thư mục với tệp `ocr.exe` sau khi biên dịch.**

### 3. Biên dịch dự án
Chạy tệp script batch:
```batch
build.bat
```

## Cách sử dụng

Chạy tệp thực thi từ dòng lệnh, cung cấp đường dẫn đến hình ảnh:

```batch
ocr.exe <đường_dẫn_đến_ảnh>
```

### Ví dụ kết quả
```text
OCR model loaded...
Running OCR pipeline...
Recognized 2 lines
00: Xin chào thế giới
    BBox: (10.0, 10.0), (100.0, 10.0), (100.0, 30.0), (10.0, 30.0)
01: Đây là một bài kiểm tra.
    BBox: (10.0, 40.0), (120.0, 40.0), (120.0, 60.0), (10.0, 60.0)
```

## Tính năng
- **OCR Ngoại tuyến**: Không cần kết nối internet.
- **Độ chính xác cao**: Sử dụng cùng một công cụ với Snipping Tool của Windows 11.
- **Bounding Boxes**: Cung cấp tọa độ không gian cho mỗi dòng văn bản được nhận dạng.
- **C++ Hiện đại**: Triển khai sạch sẽ bằng cách sử dụng RAII và ngoại lệ (exceptions).

## Bản quyền
Mã nguồn này được cung cấp cho mục đích giáo dục và nghiên cứu. Các tệp DLL và tệp mô hình yêu cầu là tài sản của Microsoft.
