# 🎮 Quantum Merge 2048

A fully functional **2048-style sliding puzzle game** developed in **C++** using **SDL2** for graphics and audio. This project was developed as part of the **Data Structures & Algorithms (CSC-200L)** course at the **Department of Computer Science, University of Engineering & Technology (UET), Lahore – Faisalabad Campus**.

---

# 📖 About the Game

Quantum Merge 2048 is a **4×4 sliding puzzle game** where players combine tiles with the same value to create larger numbers. Each move generates a new tile, requiring strategic planning to achieve the highest possible score. The game ends when no more valid moves are available.

---

# ✨ Features

- 🎯 Real-time tile merging
- 📊 Live score tracking
- ↩️ Undo last move (**U**)
- 🏆 High score system using **score.txt**
- 🔊 Sound effects for tile merge and game over
- 🖥️ Interactive welcome screen
- 🔄 Reset and replay functionality
- 🎮 Smooth keyboard controls

---

# 🖼️ Screenshots

## Splash Screen

<img width="1185" height="733" alt="Welcome" src="https://github.com/user-attachments/assets/0bf8c7ea-00a3-4deb-a4bb-966b709cb37c" />


---

## Gameplay

<img width="1185" height="733" alt="grid tilles" src="https://github.com/user-attachments/assets/568ee897-57e8-4588-80e6-5fe118628bfd" />


---

# 🧠 Data Structures Used

| **Data Structure** | **Purpose** |
|--------------------|-------------|
| **Array** | 4×4 game board |
| **Queue** | Keyboard event handling |
| **Linked List** | Undo move functionality |
| **Tree** | Game state tracking |
| **Graph** | State transitions |

---

# 🛠️ Tech Stack

- **Language:** C++
- **Graphics:** SDL2 / cppgraphics
- **Audio:** SDL2_mixer
- **IDE:** Microsoft Visual Studio 2022
- **Version Control:** Git & GitHub
- **Platform:** Windows

---

# 📂 Project Structure

```text
Quantum-Merge-2048/
│
├── assets/
│   ├── merge_tile.wav
│   ├── score.wav
│   └── gameover.mp3
│
├── screenshots/
│   ├── welcome-screen.png
│   └── gameplay-score.png
│
├── main.cpp
├── score.txt
└── README.md
```

---

# 🚀 Getting Started

## Prerequisites

- **Visual Studio 2022**
- **SDL2**
- **SDL2_mixer**

## Installation

### **1. Clone the Repository**

```bash
git clone https://github.com/your-username/Quantum-Merge-2048.git
```

### **2. Open the Project**

Open the solution in **Visual Studio 2022**.

### **3. Configure SDL2**

Link **SDL2** and **SDL2_mixer** libraries in the project settings.

### **4. Build & Run**

Press **F5** to build and run the project.

---

# 🎮 Controls

| **Key** | **Action** |
|----------|------------|
| **Arrow Keys** | Move tiles |
| **U** | Undo last move |
| **Backspace** | Reset game |
| **Enter** | Start game |
| **Escape** | Exit and save score |
| **Up Arrow (Welcome Screen)** | View high scores |

---

# 📜 Game Rules

- Merge tiles with the same value.
- Every move creates a new tile.
- Plan your moves carefully.
- The game ends when no valid moves remain.

---

# 👩‍💻 Developer

**Asima Ashraf**

**BS Computer Science**

**Department of Computer Science**

**University of Engineering & Technology (UET), Lahore – Faisalabad Campus**

---

# ⭐ Support

If you like this project, don't forget to **⭐ Star** this repository!
