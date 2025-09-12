@echo off
echo Compiling project...

REM Compile and link all source files into myprogram.exe
g++ -std=c++17 -Wall -O2 main.cpp file.cpp treenode.cpp -o myprogram.exe -mconsole

IF %ERRORLEVEL% NEQ 0 (
    echo Build failed!
    exit /b %ERRORLEVEL%
)

echo Run the program with: myprogram.exe
