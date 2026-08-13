# 🚗💨 Car Dodging Game

<p align="center">
  <img src="https://img.shields.io/badge/Language-C%2B%2B-blue?style=for-the-badge&logo=c%2B%2B" alt="C++">
  <img src="https://img.shields.io/badge/Framework-SFML-green?style=for-the-badge" alt="SFML">
  <img src="https://img.shields.io/badge/Game-2D%20Arcade-orange?style=for-the-badge" alt="2D Arcade Game">
  <img src="https://img.shields.io/badge/Sound-Disabled-red?style=for-the-badge" alt="No Sound">
</p>

<p align="center">
  <b>🏎️ Dodge the traffic • 🚦 Survive longer • 🏆 Beat your high score!</b>
</p>

---

## 🎮 About the Game

**Car Dodging Game** is a 2D arcade-style driving game developed using **C++ and SFML**.

Control your car, dodge incoming vehicles, survive as long as possible, and increase your score as the game becomes progressively faster.

> ⚠️ The game intentionally contains **no sound effects**.

---

## ✨ Features

* 🚘 Player-controlled car
* 🛣️ 4-lane road
* 🚗 Multiple enemy vehicles
* 🎯 Collision detection
* 🏆 Score system
* ⚡ Increasing game speed
* 🎚️ Three difficulty levels
* ⏸️ Pause and resume
* 🔄 Restart after game over
* 🎨 Animated road markings
* 🎲 Random enemy spawning
* 🔇 No sound effects

---

## 🎬 Gameplay

<p align="center">

<!-- Replace this GIF with your own gameplay GIF -->

<img src="https://media.giphy.com/media/26tn33aiTi1jkl6H6/giphy.gif" width="600">

</p>

<p align="center">
  <i>🚗 Dodge the traffic and keep driving!</i>
</p>

---

## 🕹️ Controls

|  Key | Action            |
| :--: | ----------------- |
|  `E` | 🟢 Easy Mode      |
|  `M` | 🟡 Medium Mode    |
|  `H` | 🔴 Hard Mode      |
| `⬅️` | Move Left         |
| `➡️` | Move Right        |
|  `P` | ⏸️ Pause / Resume |
|  `R` | 🔄 Restart        |

---

## 🎚️ Difficulty Levels

### 🟢 Easy

* Lower enemy speed
* Longer spawn interval
* Recommended for beginners

### 🟡 Medium

* Faster enemy cars
* More frequent spawning
* Moderate challenge

### 🔴 Hard

* High enemy speed
* Short spawn interval
* Maximum challenge

---

## 🧠 Game Mechanics

The game demonstrates several core game-development concepts:

```text
             ┌──────────────────┐
             │   Start Game     │
             └────────┬─────────┘
                      ↓
             ┌──────────────────┐
             │ Select Difficulty│
             └────────┬─────────┘
                      ↓
             ┌──────────────────┐
             │  Move Player Car │
             └────────┬─────────┘
                      ↓
             ┌──────────────────┐
             │ Spawn Enemy Cars │
             └────────┬─────────┘
                      ↓
             ┌──────────────────┐
             │ Collision Check  │
             └───────┬─────┬────┘
                     No    Yes
                      ↓      ↓
                Continue   Game Over
                      ↓      ↓
                 Increase    Restart
                   Score
```

---

## 🛠️ Technologies Used

| Technology        | Purpose                        |
| ----------------- | ------------------------------ |
| **C++**           | Game programming               |
| **SFML**          | Graphics and window management |
| **SFML Graphics** | Cars, road and UI              |
| **C++ STL**       | Vectors and algorithms         |

---

## 👨‍💻 Developer

**Suniyan Jana**

Computer Science Engineering
C++ • JavaScript • React • Node.js • Git/GitHub
