@echo off
setlocal

echo Checking for OCR assets...
set MISSING=0
if not exist "oneocr.dll" set MISSING=1
if not exist "oneocr.onemodel" set MISSING=1
if not exist "onnxruntime.dll" set MISSING=1

if "%MISSING%"=="1" (
    echo Some assets are missing. Attempting automatic discovery...
    powershell -ExecutionPolicy Bypass -File setup_assets.ps1
)

REM Set OPENCV_DIR to your OpenCV build directory
if "%OPENCV_DIR%"=="" (
    set OPENCV_DIR=Q:\dev-project\libs\opencv\build
)

if not exist "%OPENCV_DIR%\include" (
    echo.
    echo WARNING: OpenCV directory not found at %OPENCV_DIR%
    echo Please set the OPENCV_DIR environment variable to your OpenCV build folder.
    echo Example: set OPENCV_DIR=C:\opencv\build
    echo.
)

echo Using OpenCV from: %OPENCV_DIR%

cl /std:c++20 /I"%OPENCV_DIR%\include" ocr.cpp /link /LIBPATH:"%OPENCV_DIR%\x64\vc15\lib" opencv_world460.lib
