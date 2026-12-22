@echo off
cd /d "%~dp0"
py -3.12 -B gui.py
if errorlevel 1 (
    echo.
    echo The Python player could not start. See the error above.
    pause
)
