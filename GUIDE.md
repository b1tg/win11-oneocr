# Simple Guide: How to Use the Windows 11 OCR Tool

This guide is designed for people who want to use the high-quality text recognition (OCR) from Windows 11 in their own projects or for personal use, even if they aren't professional programmers.

---

## 1. What You Need
*   **A Windows 11 Computer**: This tool uses features built into Windows 11.
*   **Visual Studio**: The free "Community" version with "Desktop development with C++" checked.
*   **OpenCV**: Download and extract it from [opencv.org](https://opencv.org/releases/).

---

## 2. Fast Installation (The Easy Way)
We have made it very easy to get started. If you have the Snipping Tool installed on your Windows 11 computer, the build script can do most of the work for you.

1.  **Prepare OpenCV**: Extract OpenCV to a folder (e.g., `C:\opencv`).
2.  **Edit `build.bat`**: Right-click `build.bat`, choose **Edit**, and set `set OPENCV_DIR=C:\opencv\build`.
3.  **Run the Build**:
    *   Open the **"Developer Command Prompt for VS"** from your Start Menu.
    *   `cd` into your project folder.
    *   Type `build.bat` and press Enter.

The script will automatically find `oneocr.dll`, `oneocr.onemodel`, and `onnxruntime.dll` from your system and copy them to your folder!

---

## 3. Manual Installation (If the Easy Way Fails)
If the automatic script cannot find the files, you need to copy them manually:

1.  Go to [https://store.rg-adguard.net](https://store.rg-adguard.net).
2.  Paste: `https://apps.microsoft.com/detail/9mz95kl8mr0l`.
3.  Download the newest `.msixbundle` file.
4.  Rename it to `.zip`, open it, and find the `SnippingToolApp_..._x64.msix`.
5.  Rename that `.msix` to `.zip`, open it, and go into the `SnippingTool` folder.
6.  Copy `oneocr.dll`, `oneocr.onemodel`, and `onnxruntime.dll` into your project folder.

---

## 4. How to Use the Tool
1.  Open a normal **Command Prompt** (`cmd`).
2.  Go to your folder.
3.  Type:
    ```cmd
    ocr.exe "C:\Path\To\Your\Image.jpg"
    ```

---

## 5. Troubleshooting
*   **Permissions Error**: If the automatic setup fails, try running the "Developer Command Prompt" as **Administrator**.
*   **"Failed to load oneocr.dll"**: Check if the 3 files are actually in your folder.
*   **"Can't read image!"**: Ensure your image path is correct and in "quotes" if it has spaces.
