# Boltcraft 2

Top-down action roguelike in built with C++.

[itch.io page](https://lucasmence.itch.io/boltcraft-ii)

## A note from the author

This repository is published as-is, without warranty, as a learning reference.

I started this project in 2019 as a personal study. At the time, my experience
with C++ and game development was still very limited, and Boltcraft grew
alongside my skills — through successive stages, countless mistakes and a lot
of curiosity — until its release in 2022 with ([Boltcraft I - Steam](https://store.steampowered.com/app/2005930/Boltcraft/)) and 2024 (this project). 

Looking back, there are performance issues and design decisions that I would approach very differently today.

I'm publishing it in the hope that it can be useful to someone who is
starting out, just as I once learned by reading other people's code. Take what
you need, question everything you find, and keep in mind that no project
begins as production-grade.

## Requirements

- CMake 3.16 or newer
- A C++17 compiler (GCC, Clang or MinGW-w64)
- Boost 1.74 (filesystem, algorithm/string, lexical_cast)
- SFML 2.5.1 (system, window, graphics, audio, network)
- Candle 1.0.1 (lighting library, vendored under
  `source/engine/external/Candle/`, MIT license)
- nlohmann/json v3.11.3 (single header, vendored under
  `source/engine/external/nlohmann/json.hpp`, MIT license)

## Building (tested with Windows 11)

```CMAKE
cmake -B build -DSFML_DIR="<SFML_2.5.1_PATH>" -DBOOST_ROOT="BOOST_1.7.4_PATH"
cmake --build build --config Release
```

---

## Building (tested with Ubuntu 24)

```bash
sudo apt install cmake g++ libsfml-dev libboost-dev 
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

The binary is output to `build/boltcraft-2`.

---

Enjoy and have fun,

Mence December 15th 2026
