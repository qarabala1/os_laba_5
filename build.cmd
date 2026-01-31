@echo off
rmdir /s /q build 2>nul
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
mingw32-make
echo Build done. Run example:
echo    lab5.exe
pause
