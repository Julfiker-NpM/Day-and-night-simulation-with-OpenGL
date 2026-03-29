@echo off
REM Needs GLUT: classic -lglut32 OR freeglut -lfreeglut (+ freeglut.dll). -DUSE_GLUT picks GLUT code path on Windows.
set SRC=%~dp0main.c
set OUT=%~dp0day_night_glut.exe
gcc -O2 -std=c99 -Wall -DUSE_GLUT "%SRC%" -o "%OUT%" -lopengl32 -lglu32 -lglut32 -lm
if errorlevel 1 exit /b 1
echo Built: %OUT%
