@echo off
set SRC=%~dp0main.c
set OUT=%~dp0day_night.exe
REM Native Win32 OpenGL — no GLUT DLL required (matches report API using same GL calls).
gcc -O2 -std=c99 -Wall "%SRC%" -o "%OUT%" -lopengl32 -lglu32 -lgdi32 -luser32 -lkernel32 -mwindows
if errorlevel 1 exit /b 1
echo Built: %OUT%
