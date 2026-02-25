
# Windows 11 SnippingTool OCR

A C++ command-line tool to leverage the OCR engine from the Windows 11 Snipping Tool.

Based on the blog post: https://b1tg.github.io/post/win11-oneocr/

## Requirements

- Windows 11
- OpenCV installed
- OCR files from Snipping Tool (see below)

## How to use

The code depends on three files from the Windows 11 Snipping Tool. You must place them in the same folder as `ocr.exe`:

- `oneocr.dll`
- `oneocr.onemodel`
- `onnxruntime.dll`

### Obtaining the files

The easiest way is to copy them from your system if you have the Snipping Tool installed. They are typically located at:
`C:\Program Files\WindowsApps\Microsoft.ScreenSketch_<version>_x64__8wekyb3d8bbwe\SnippingTool`

Alternatively, you can:
1. Visit https://store.rg-adguard.net.
2. Search for `https://apps.microsoft.com/detail/9mz95kl8mr0l`.
3. Download the most recent `Microsoft.ScreenSketch` `msixbundle`.
4. Rename it to `.zip`, extract it, and find the `SnippingToolApp` `msix` for your architecture.
5. Extract that `msix` (also as a `.zip`) and look in the `SnippingTool` folder.

## Building

Adjust the `OPENCV_DIR` in `build.bat` or set it as an environment variable, then run:

```batch
build.bat
```

## Usage

```batch
ocr.exe <image_path>
```

The tool will output the recognized text lines along with their bounding box coordinates.

## Improvements in this version

- **RAII Implementation**: Proper DLL lifecycle management.
- **Improved Error Handling**: Uses exceptions and provides descriptive error messages.
- **Bounding Boxes**: Now extracts and displays bounding box coordinates for each line.
- **Clean Architecture**: Refactored into a reusable `OneOcrEngine` class.
