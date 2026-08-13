# Boltcraft 2

Top-down action roguelike in **C++17** with **SFML 2.5.1** and **Boost 1.7.4**.

---

## Building (Windows 11)

```CMAKE
cmake -B build -DSFML_DIR="<SFML_2.5.1_PATH>" -DBOOST_ROOT="BOOST_1.7.4_PATH"
cmake --build build --config Release
```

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

```bash
# Linux
./build/boltcraft-2
```
