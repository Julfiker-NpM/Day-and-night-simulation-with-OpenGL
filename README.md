# Day & Night Landscape (OpenGL)

A **computer graphics** coursework-style project: a **static grayscale** landscape shown as a **vertical split screen** — **left = daytime**, **right = nighttime** — matching the reference sketch layout (`Day Night simulation.jpg`). Built with **OpenGL 1.x** (immediate mode: triangles, quads, lines, points).

---

## Preview (what it shows)

- **Left half:** Light sky, sun (top-left) with rays, three clouds, mountains with snow caps, forest line, tree, cottage, river with ripples, grass, small flowers, corner bush. Windows and door are **dark** (unlit).
- **Right half:** Dark sky, stars, crescent moon (top-right), silhouetted landscape, same house with **bright** windows and door (interior lights on).

No animation — one still frame. **Esc** closes the window (GLUT / Win32).

---

## Tech stack

| Item | Details |
|------|---------|
| Language | **C** (C99) |
| Graphics | **OpenGL** fixed pipeline (`glBegin` / `glEnd`) |
| Windows (default) | **Native Win32** + WGL — **no GLUT DLL** required |
| Optional | **GLUT / freeglut** — define `USE_GLUT` when linking GLUT (e.g. Linux or Code::Blocks with GLUT) |

---

## Repository layout

| File / folder | Purpose |
|---------------|---------|
| `main.c` | Full source (scene + split viewports + Win32 or GLUT entry) |
| `DayNight_Landscape.cbp` | Code::Blocks project (Win32 OpenGL, no GLUT) |
| `build_mingw.bat` | Build with **MinGW gcc** → `day_night.exe` |
| `build_glut.bat` | Optional: build with **GLUT** (`-DUSE_GLUT`, `-lglut32` or `-lfreeglut`) |
| `Day Night simulation.jpg` | Reference artwork (sketch) |
| `COMPUTER GRAPHICS PROJECT REPORT.docx` | Project report (if included) |

---

## Prerequisites

### Windows (recommended path — no GLUT)

- **MinGW** with `gcc` on `PATH`
- OpenGL / Win32 libs (usually shipped with MinGW): `opengl32`, `glu32`, `gdi32`, `user32`, `kernel32`

### Optional: GLUT / freeglut

- Headers + import library (`glut32` / `freeglut`) and `glut32.dll` / `freeglut.dll` next to the `.exe` if linking dynamically.

### Linux

- `gcc`, OpenGL, **GLUT** (or freeglut): e.g. `sudo apt install freeglut3-dev`  
- Compile with `-DUSE_GLUT` and link `-lglut -lGL -lGLU -lm` (adjust for your distro).

---

## Build

### Option A — MinGW batch (Windows, no GLUT)

```bat
build_mingw.bat
```

Output: `day_night.exe` (same folder).

Manual command (equivalent):

```bat
gcc -O2 -std=c99 -Wall main.c -o day_night.exe -lopengl32 -lglu32 -lgdi32 -luser32 -lkernel32 -mwindows
```

### Option B — Code::Blocks

1. Open `DayNight_Landscape.cbp`.
2. **Build** → **Build** (F9).
3. Run; place the generated `.exe` where the linker expects it (often `bin/Debug` or `bin/Release`).

Linker settings in the `.cbp`: `-mwindows`, `opengl32`, `glu32`, `gdi32`, `user32`, `kernel32`.  
Do **not** define `USE_GLUT` for the default Win32 build.

### Option C — GLUT build (optional)

```bat
build_glut.bat
```

Requires a working `glut32` (or edit the script for `-lfreeglut` and `freeglut.dll`).  
Sources must be compiled with **`-DUSE_GLUT`** so the GLUT code path is used on Windows.

---

## Run

- **Windows:** double-click `day_night.exe` or run from a terminal.
- Resize the window — the split layout scales with the aspect ratio per half-viewport.

---

## GitHub upload

1. Create a new repository on GitHub (empty, no README if you will push this one).
2. In the project folder:

   ```bash
   git init
   git add main.c README.md DayNight_Landscape.cbp build_mingw.bat build_glut.bat
   git add "Day Night simulation.jpg"
   # optional: add report docx
   git commit -m "Initial commit: Day/Night OpenGL landscape"
   git branch -M main
   git remote add origin https://github.com/YOUR_USERNAME/YOUR_REPO.git
   git push -u origin main
   ```

3. Add a **screenshot** of the running app: capture the window, save as `docs/screenshot.png` (or similar), commit, and embed in this README with `![Screenshot](docs/screenshot.png)` if you like.

4. A **`.gitignore`** is included so `*.exe`, Code::Blocks `bin/` / `obj/`, and `*.depend` / `*.layout` are not committed by mistake. Adjust if you want to track the `.cbp` only and ignore other IDEs.

---

## Author / course

Computer Graphics project — OpenGL primitives, 2D composition, day vs night visual states.

---

## License

Specify your license here (e.g. MIT) or your institution’s rules for coursework submissions.
