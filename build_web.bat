@echo off
setlocal enabledelayedexpansion

REM ---- Relative to this .bat (repo root) ----
set SRC=%~dp0Minesweeper
set OUT=%~dp0web

REM ---- Hardcoded for this computer ----
set RAYLIB=C:\Users\brett\Documents\Raylib\raylib\src
set EMSDK=C:\emsdk

call "%EMSDK%\emsdk_env.bat" >nul

if not exist "%OUT%" mkdir "%OUT%"

set FILES=
for %%f in ("%SRC%\*.cpp") do set FILES=!FILES! "%%f"

echo Building...
call emcc %FILES% ^
  -o "%OUT%\index.html" ^
  -std=c++17 -O2 -Wall ^
  -I "%RAYLIB%" ^
  "%RAYLIB%\libraylib.web.a" ^
  -s USE_GLFW=3 -s ASYNCIFY -s ALLOW_MEMORY_GROWTH=1 ^
  --shell-file "%RAYLIB%\minshell.html" ^
  -DPLATFORM_WEB

if errorlevel 1 (
    echo.
    echo BUILD FAILED - read the errors above.
    pause
    exit /b 1
)

echo.
echo Build OK. Starting local server...
cd /d "%OUT%"
emrun index.html