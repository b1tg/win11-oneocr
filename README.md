# Windows 11 Snipping Tool OCR (OneOCR)

This project provides a C++ command-line interface to the powerful OCR engine embedded in the Windows 11 Snipping Tool (`oneocr.dll`). It allows you to perform high-quality text recognition on images offline.

## Requirements

- **Operating System**: Windows 11 (Tested on 23H2).
- **Compiler**: MSVC with C++20 support (e.g., Visual Studio 2022).
- **Dependencies**: OpenCV (Tested with 4.6.0).
- **OCR Assets**: Proprietary files from the Snipping Tool (see Installation).

## Installation

### 1. Install OpenCV
Download and extract OpenCV to your machine. Set the `OPENCV_DIR` environment variable to the `build` directory of your OpenCV installation, or edit `build.bat` directly.

### 2. Obtain OCR Files
The engine requires three specific files from a recent Windows 11 version of the Snipping Tool:
- `oneocr.dll`
- `oneocr.onemodel`
- `onnxruntime.dll`

#### How to get them:
1. Go to [https://store.rg-adguard.net](https://store.rg-adguard.net).
2. Select **URL (link)** and paste: `https://apps.microsoft.com/detail/9mz95kl8mr0l`.
3. Download the most recent `Microsoft.ScreenSketch` `msixbundle` file.
4. Rename the downloaded file to `.zip` and extract it.
5. Inside, find the `SnippingToolApp` `msix` file corresponding to your architecture (usually `x64`).
6. Rename that `.msix` to `.zip` and extract it.
7. The required files are located in the `SnippingTool` folder.
8. **Copy these 3 files into the same directory as your compiled `ocr.exe`.**

### 3. Build the Project
Run the provided batch script:
```batch
build.bat
```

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
- **Offline OCR**: No internet connection required.
- **High Accuracy**: Uses the same engine as Windows 11's Snipping Tool.
- **Bounding Boxes**: Provides spatial coordinates for each recognized line.
- **Modern C++**: Clean implementation using RAII and exceptions.

## License
This code is provided for educational and research purposes. The required DLLs and model files are property of Microsoft.
