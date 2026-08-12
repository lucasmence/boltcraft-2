# Boltcraft II

Top-down action roguelike in **C++17** with **SFML 2.5+** and **Boost**. The
project builds exclusively with **CMake**: the cache, the solution
(`.slnx`/`.vcxproj`) and the executable all live in the project **root**, next
to the `CMakeLists.txt`.

---

## Building (Windows 11)

This machine uses the libraries already installed in
`D:\Nextcloud\Development\VisualStudio\` (SFML 2.5.1 VC x64 and Boost 1.74).

### Via script (recommended)

Run **`scripts\setup-windows-machine.bat`** (double-click or from `cmd`). The
script:

1. configures CMake **in-source** (`-S . -B .`) — the cache, the solution and
   the project stay in the root, next to `CMakeLists.txt`;
2. builds in **Release** and outputs the game as **`boltcraft-2.exe`** in the
   root, with the SFML DLLs (`sfml-*-2.dll`, `openal32.dll`) copied alongside
   automatically.

Requirements: Visual Studio installed and CMake on the PATH (the script uses
the CMake bundled with Visual Studio if `cmake` is not on the PATH).

### Manual (equivalent to the script)

```bat
cmake -S . -B . -G "Visual Studio 18 2026" -A x64 ^
      -DSFML_DIR="D:\Nextcloud\Development\VisualStudio\SFML-2.5.1-x64\lib\cmake\SFML" ^
      -DBOOST_ROOT="D:\Nextcloud\Development\VisualStudio\boost_1_74_0" ^
      -DBOOST_LIBRARYDIR="D:\Nextcloud\Development\VisualStudio\boost_1_74_0\stage\lib" ^
      -DBoost_USE_STATIC_LIBS=ON
cmake --build . --config Release
```

> Adjust `-G` for your Visual Studio version (e.g. `"Visual Studio 17 2022"`).
> Because the build is **in-source**, the `.exe` ends up in the root — so the
> game finds the `data\` and `resources\` folders even when double-clicked in
> Explorer.

---

## Building (Linux)

```bash
sudo apt install cmake g++ libsfml-dev libboost-dev   # Debian/Ubuntu
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

The binary is output to `build/boltcraft-2`.

---

## Running

The game reads `data/`, `resources/`, `saves/` and `crashlogs/` **relative to
the working directory** — run the executable from the project root:

```bat
:: Windows — the exe already lives in the root
boltcraft-2.exe
```

```bash
# Linux
./build/boltcraft-2
```

> The `resources/` folder (sprites, fonts, sounds) contains large binaries that
> are **not** in the repository — it ships with the release package.
