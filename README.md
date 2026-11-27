# 🌹 FirstProject: Flowers – 3rd-Person Cozy Game

![Gameplay Screenshot](Media/screenshot.png)
*(Tipp: Ersetze das mit einem schönen Screenshot aus deinem Spiel)*

## 🌿 Description
Light up the currupted flowers to escape the forest.


## 🎮 About This Project
My first ever game! A small, 3rd-person cozy game prototype built in **Unreal Engine 5** using **C++**. I created this as a personal passion and learning project to transform what I have learned into my first own project and not get stuck in tutorial hell.

* **Engine:** Unreal Engine 5.4
* **Language:** C++
* **Playtime:** ~5 minutes


## 🛠️ What I Built & Learned   TODO
* **Character & Gameplay Logic:** Implemented triggers, projectiles, moving actors and environment interactions in C++.
* **Audio & VFX Effects:** Programmatically triggered sound effects and particle systems directly from C++.
* **UI & State Management:** Built simple UI feedback triggers and interactive world elements.
* **Log-Based Debugging:** Used temporary custom `UE_LOG` outputs throughout the C++ code to isolate game logic bugs, audio triggers, and null-pointer crashes during playtesting.


## ✅ Final Playtest Checklist
Before uploading this repository, I ran a manual playtest pass focusing on gameplay mechanics and edge cases:
* [x] Projectiles spawn correctly, travel along expected trajectories, and cleanly destroy on impact without lingering in memory.
* [x] Moving actors follow their defined paths without clipping into static level geometry or pushing the player out of bounds.
* [x] Interactive triggers fire reliably and do not double-trigger when rapidly entered and exited.
* [x] Sound effects and particle systems trigger in sync with gameplay actions without overlapping or cutting off abruptly.
* [x] Zero fatal errors or null-pointer warnings in the Unreal Output Log during a complete playthrough.


## 📂 What's Inside This Repo
* `/Source` – The C++ source files (`.h` and `.cpp`) I wrote for this prototype.
* `/Config` – Project, engine, and input configuration files.
* `/Media` – Screenshots of the prototype.
* *(Note: Heavy asset folders like `/Content`, `/Binaries`, and `/Intermediate` are excluded via `.gitignore` to keep the repo clean and lightweight.)*

## 🎨 Free Assets Used
* "Paragon: Yin" by Epic Games
* "Low Poly Nature" by Vertex Rage Studio
* "Korean Traditional Pattern Effect" by kcisa
* "FREE Fantasy Music Pack" by Fictium Sound Design
* "Interface & Item Sounds Pack" by Daydream Sound
* "Small Sound Kit" by Sound Works 12

