@echo off
REM Set OPENCV_DIR to your OpenCV build directory
if "%OPENCV_DIR%"=="" (
    set OPENCV_DIR=Q:\dev-project\libs\opencv\build
)

echo Using OpenCV from: %OPENCV_DIR%

cl /std:c++20 /I"%OPENCV_DIR%\include" ocr.cpp /link /LIBPATH:"%OPENCV_DIR%\x64\vc15\lib" opencv_world460.lib
