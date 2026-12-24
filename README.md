# Ultra Geometry Dash Game

A 2D geometry-themed arcade shooter built from scratch in **C++** and **SFML** using a custom **Entity-Component-System (ECS)** architecture.

## Features

* **Custom ECS Architecture:** Clean separation of data and logic via `Entity`, `EntityManager`, and modular components (`CTransform`, `CShape`, `CCollision`, `CInput`, `CLifespan`).
* **Config-Driven Setup:** Window dimensions, framerate, font, player, enemy, and bullet parameters are loaded dynamically from `config.txt` without recompiling.
* **Core Arcade Gameplay:**
  * Smooth 8-directional movement and cursor-aimed projectile shooting.
  * Randomized polygon enemies (varying vertices, colors, and velocities) that bounce off screen boundaries.
  * **Enemy Splitting:** Destroying an enemy bursts it into `N` smaller polygons (matching its vertex count) that radiate outward and fade away.
  * **Lifespan & Alpha Blending:** Projectiles and mini-enemies smoothly decay over time.
* **Special Weapon (Water Wave):** Right-click to unleash a sweeping wall of overlapping cyan squares moving right-to-left with a decreasing-alpha trail (10-second cooldown).

## Controls

| Input | Action |
| :--- | :--- |
| **W / A / S / D** | Move Player |
| **Left Click** | Shoot bullet toward cursor |
| **Right Click** | Trigger Special Weapon (Water Wave) |
| **P** | Pause / Resume |
| **Esc** | Quit |

## Project Structure

* `main.cpp` – Entry point
* `Game.h` / `Game.cpp` – Main loop and systems (`sInput`, `sMovement`, `sEnemySpawn`, `sCollision`, `sLifespan`, `sRender`)
* `Entity.h` / `Entity.cpp` – Entity wrapper with component pointers
* `EntityManager.h` / `EntityManager.cpp` – Deferred entity creation, destruction, and tag-based lookup
* `Components.h` / `Components.cpp` – ECS data components
* `Vec2.h` / `Vec2.cpp` – 2D vector math utility
* `config.txt` – Runtime configuration file
* `ARIAL.TTF` – Font asset

## Build & Run (Windows / MSVC)

1. Open `Ultra_Geometry_Dash_Game.vcxproj` in Visual Studio (`x64`).
2. Ensure SFML include/lib directories are linked properly:
   * **Debug:** `sfml-graphics-d.lib`, `sfml-window-d.lib`, `sfml-system-d.lib`
   * **Release:** `sfml-graphics.lib`, `sfml-window.lib`, `sfml-system.lib`
3. Make sure the matching SFML `.dll` files, `config.txt`, and `ARIAL.TTF` are accessible from the working directory.
4. Build (`Ctrl + Shift + B`) and Run (`F5`).

## Roadmap

* [x] Custom ECS & deferred entity management
* [x] Config parser (`config.txt`)
* [x] Player movement, shooting & bullet lifespan fading
* [x] Enemy spawning, wall bouncing & splitting mechanics
* [x] Special Weapon: overlapping wave with fading alpha trail
* [ ] On-screen Score & Special Weapon cooldown UI
