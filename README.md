# 🐍 Snake Game (C++ / SFML)

A simple yet fully functional **Snake game** made entirely with **C++ and SFML**, built from scratch using **only official documentation** — no tutorials.  
The project uses **object-oriented design**, a linked-list structure for the snake body, and includes **multiple food types**, **dynamic speed increase**, and a **wraparound world**.

---

## 🚀 Features

- 🎮 **Classic snake gameplay**
- 🧱 **Grid-based movement system**
- 🍎 **3 food types** (Normal, Red, Special) — each with unique point values
- ⚡ **Increasing speed** as you grow
- 🌍 **World wrap-around** (go off one edge, appear on the other)
- 💀 **Self-collision detection**
- 🧩 **Object-oriented design** (separate Snake, Food, and Helper modules)
- ⏱️ **Custom timing system** using SFML clocks

---

## 🧠 Built With

- **Language:** C++17 
- **Library:** [SFML](https://www.sfml-dev.org/)
- **IDE:** Visual Studio
- **Tested on:** Windows 10 / SFML 2.6 and SFML 3 preview

---

## 🕹️ Controls

| Key | Action |
|-----|---------|
| ⬆️ / ⬇️ / ⬅️ / ➡️ | Move the snake |
| Space | Add a new segment (debug/test feature) |
| Esc / Close | Quit the game |

---

### 1️⃣ Clone the Repository
```bash
git clone https://github.com/YOUR_USERNAME/Snake-SFML.git
cd Snake-SFML

# On Windows (vcpkg)
vcpkg install sfml

# On Linux
sudo apt install libsfml-dev

cmake .
make
./Snake
Or open your .sln or .vcxproj in Visual Studio and run it.
