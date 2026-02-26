# Windows 11 Snipping Tool OCR (OneOCR)

This project provides a C++ command-line interface to the powerful OCR engine embedded in the Windows 11 Snipping Tool (`oneocr.dll`). It allows you to perform high-quality text recognition on images offline.

## Requirements

- **Operating System**: Windows 11 (Tested on 23H2).
- **Compiler**: MSVC with C++20 support (e.g., Visual Studio 2022).
- **Dependencies**: OpenCV (Tested with 4.6.0).
- **OCR Assets**: Proprietary files from the Snipping Tool (Automated setup available).

## Quick Start (Installation)

### 1. Install OpenCV
Download and extract OpenCV. Set the `OPENCV_DIR` environment variable to the `build` directory of your OpenCV installation.

### 2. Automatic Setup & Build
The project includes a script to automatically find and copy the necessary OCR files from your Windows 11 system if you have the Snipping Tool installed.

Simply run:
```batch
build.bat
```
This will:
1. Automatically locate and copy `oneocr.dll`, `oneocr.onemodel`, and `onnxruntime.dll` from the Snipping Tool folder in `WindowsApps`.
2. Compile the `ocr.exe` tool.

**Note**: If the automatic setup fails (e.g., due to permissions or a different version), please refer to [GUIDE.md](GUIDE.md) for manual installation instructions.

## Usage

Run the executable from the command line, providing the path to an image:

```batch
ocr.exe <path_to_image>
```

### Example Output
```text
OCR model loaded...
Running OCR pipeline...
Recognized 2 lines
00: Hello World
    BBox: (10.0, 10.0), (100.0, 10.0), (100.0, 30.0), (10.0, 30.0)
01: This is a test.
    BBox: (10.0, 40.0), (120.0, 40.0), (120.0, 60.0), (10.0, 60.0)
```

## Features
- **Zero Configuration**: Automatically pulls required assets from the system.
- **Offline OCR**: No internet connection required.
- **High Accuracy**: Uses the same engine as Windows 11's Snipping Tool.
- **Bounding Boxes**: Provides spatial coordinates for each recognized line.
- **Modern C++**: Clean implementation using RAII and exceptions.

## License
This code is provided for educational and research purposes. The required DLLs and model files are property of Microsoft.
