# Simple Guide: How to Use the Windows 11 OCR Tool

This guide is designed for people who want to use the high-quality text recognition (OCR) from Windows 11 in their own projects or for personal use, even if they aren't professional programmers.

---

## 1. What You Need
*   **A Windows 11 Computer**: This tool uses features built into Windows 11.
*   **The Tool Itself**: The `ocr.exe` file (which you will create/build).
*   **3 Special Files**: These are the "brains" of the operation, taken from the Windows 11 Snipping Tool.

---

## 2. Getting the "Brains" (The OCR Files)
The OCR engine is owned by Microsoft. To use it, you need to copy 3 files from the official Snipping Tool.

1.  Open your web browser and go to [https://store.rg-adguard.net](https://store.rg-adguard.net).
2.  In the box, paste this link: `https://apps.microsoft.com/detail/9mz95kl8mr0l`.
3.  Click the checkmark button.
4.  Look for a file that ends in `.msixbundle` (it usually starts with `Microsoft.ScreenSketch`). Download the newest one (the one at the bottom of the list is usually the newest).
5.  Find the file you just downloaded. Right-click it and choose **Rename**. Add `.zip` to the end of the filename (e.g., `filename.msixbundle.zip`).
6.  Open that "zip" file and find another file inside called `SnippingToolApp_..._x64.msix`.
7.  Copy that `.msix` file to your desktop and rename it by adding `.zip` to the end as well.
8.  Open this new zip file and go into the `SnippingTool` folder.
9.  Find these **3 files** and copy them to where you plan to keep your OCR tool:
    *   `oneocr.dll`
    *   `oneocr.onemodel`
    *   `onnxruntime.dll`

---

## 3. How to Build the Tool (For Beginners)
If you only have the code and need to turn it into a program (`ocr.exe`):

1.  **Install Visual Studio**: Download the free "Community" version from Microsoft. During installation, check the box that says **"Desktop development with C++"**.
2.  **Get OpenCV**:
    *   Go to [opencv.org](https://opencv.org/releases/) and download the Windows version.
    *   Run the downloaded file to extract it (for example, to `C:\opencv`).
3.  **Prepare the Build**:
    *   Open the folder containing the code files (`ocr.cpp`, `build.bat`).
    *   Right-click `build.bat` and select **Edit**.
    *   Change the line `set OPENCV_DIR=...` to where you extracted OpenCV (e.g., `set OPENCV_DIR=C:\opencv\build`). Save and close.
4.  **Run the Build**:
    *   Search for **"Developer Command Prompt for VS"** in your Start Menu and open it.
    *   Type `cd` followed by a space, then drag the folder containing your code into the window. Press Enter.
    *   Type `build.bat` and press Enter.
    *   If everything went well, you will now see `ocr.exe` in your folder!

---

## 4. How to Use the Tool
Now that you have `ocr.exe` and the **3 special files** in the same folder:

1.  Open a normal **Command Prompt** (search for `cmd` in the Start Menu).
2.  Go to your folder using the `cd` command (just like in the build step).
3.  Type this and press Enter:
    ```cmd
    ocr.exe "C:\Path\To\Your\Image.jpg"
    ```
    *(Replace the path with the actual location of the image you want to read)*.

### What the results mean:
*   The tool will list every line of text it found.
*   The `BBox` (Bounding Box) numbers tell you exactly where on the image that text is located (helpful if you are a developer!).

---

## 5. Troubleshooting
*   **"Failed to load oneocr.dll"**: Make sure the 3 files you copied in Step 2 are in the same folder as `ocr.exe`.
*   **"Can't read image!"**: Check if the path to your image is correct. If the path has spaces, make sure to put it in "quotes".
*   **"OCR model loaded... then it crashes"**: This usually happens if `oneocr.onemodel` is missing or corrupted. Re-copy it from the Snipping Tool folder.
