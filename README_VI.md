# Công cụ OCR của Windows 11 Snipping Tool (OneOCR)

Dự án này cung cấp giao diện dòng lệnh C++ cho công cụ OCR mạnh mẽ được tích hợp trong Windows 11 Snipping Tool (`oneocr.dll`). Nó cho phép bạn thực hiện nhận dạng văn bản chất lượng cao trên hình ảnh khi ngoại tuyến (offline).

## Yêu cầu hệ thống

- **Hệ điều hành**: Windows 11 (Đã thử nghiệm trên bản 23H2).
- **Trình biên dịch**: MSVC hỗ trợ C++20 (ví dụ: Visual Studio 2022).
- **Thư viện phụ thuộc**: OpenCV (Đã thử nghiệm với bản 4.6.0).
- **Tệp OCR**: Các tệp bản quyền từ Snipping Tool (Có hỗ trợ thiết lập tự động).

## Bắt đầu nhanh (Cài đặt)

### 1. Cài đặt OpenCV
Tải xuống và giải nén OpenCV. Đặt biến môi trường `OPENCV_DIR` trỏ đến thư mục `build` của OpenCV.

### 2. Thiết lập tự động & Biên dịch
Dự án bao gồm một tập lệnh để tự động tìm và sao chép các tệp OCR cần thiết từ hệ thống Windows 11 của bạn (nếu bạn đã cài đặt Snipping Tool).

Chỉ cần chạy:
```batch
build.bat
```
Lệnh này sẽ:
1. Tự động tìm và sao chép `oneocr.dll`, `oneocr.onemodel`, và `onnxruntime.dll` từ thư mục Snipping Tool trong `WindowsApps`.
2. Biên dịch công cụ `ocr.exe`.

**Lưu ý**: Nếu quá trình thiết lập tự động thất bại (ví dụ: do quyền truy cập hoặc phiên bản khác), vui lòng tham khảo [GUIDE_VI.md](GUIDE_VI.md) để biết hướng dẫn cài đặt thủ công.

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
- **Cấu hình bằng 0**: Tự động lấy các tệp cần thiết từ hệ thống.
- **OCR Ngoại tuyến**: Không cần kết nối internet.
- **Độ chính xác cao**: Sử dụng cùng một công cụ với Snipping Tool của Windows 11.
- **Bounding Boxes**: Cung cấp tọa độ không gian cho mỗi dòng văn bản được nhận dạng.
- **C++ Hiện đại**: Triển khai sạch sẽ bằng cách sử dụng RAII và ngoại lệ (exceptions).

## Bản quyền
Mã nguồn này được cung cấp cho mục đích giáo dục và nghiên cứu. Các tệp DLL và tệp mô hình yêu cầu là tài sản của Microsoft.
