@echo off
setlocal
cd /d "%~dp0"

echo ==================================================
echo   CattleGuard - Smart Livestock IoT Launcher
echo ==================================================
echo.

where node >nul 2>nul
if errorlevel 1 (
  echo [ERROR] Node.js is not installed or not in PATH.
  echo Please install Node.js v18+ from https://nodejs.org/
  pause
  exit /b 1
)

where npm.cmd >nul 2>nul
if errorlevel 1 (
  echo [ERROR] npm.cmd was not found in PATH.
  pause
  exit /b 1
)

if not exist ".env" (
  if exist ".env.example" (
    echo [INFO] Creating .env from .env.example...
    copy /Y ".env.example" ".env" >nul
  )
)

if not exist "node_modules" (
  echo [INFO] Installing dependencies ^(first-time setup^)...
  call npm.cmd install
  if errorlevel 1 (
    echo [ERROR] npm install failed.
    pause
    exit /b 1
  )
)

echo [INFO] Starting CattleGuard on http://localhost:5173/ ...
echo [INFO] Browser will open automatically once ready. Press Ctrl+C to stop.
echo.

start "" /b powershell -NoProfile -Command "for($i=0;$i -lt 40;$i++){try{$r=Invoke-WebRequest -Uri 'http://localhost:5173/' -UseBasicParsing -TimeoutSec 1;if($r.StatusCode -eq 200){Start-Process 'http://localhost:5173/';break}}catch{};Start-Sleep -Milliseconds 500}"

call npm.cmd run dev -- --host
endlocal
