# 📊 Personal Habit Tracker with Data Insights
> A console-based Habit Tracker built in C++ using core Data Structures & Algorithms for real-world habit monitoring and analysis.

---

## 🎯 Problem Statement
In today's fast-paced world, people struggle to stay consistent with daily habits like studying, exercising, or sleeping on time. Existing apps need internet or paid subscriptions.

This project solves that with a **lightweight, offline habit tracking system** that:
- Records daily habit completion
- Provides statistical insights (streaks, completion rate)
- Stores data locally for persistence
- Demonstrates real-world DSA application

---

## ✨ Features
| Feature | Description |
|---|---|
| ➕ Add Habit | Create and track any personal habit |
| 📝 Log Progress | Log daily completion status with date |
| 📈 Show Stats | View total days, completion rate & current streak |
| 🏆 Rank Habits | See your most consistent habits ranked by performance |
| ↩️ Undo Last Entry | Reverse the most recent log entry |
| 💾 Save & Load | Data persists between sessions via file handling |

---

## 🧠 Data Structures Used

| Data Structure | Purpose | Time Complexity |
|---|---|---|
| `unordered_map` (Hash Map) | Store and access habits by name | O(1) average |
| `vector` | Store daily log entries per habit | O(1) amortized |
| `stack` | Undo last log entry (LIFO) | O(1) |
| `priority_queue` (Max-Heap) | Rank habits by completion rate | O(n log n) |
| File I/O | Persistent data storage | O(n) |

---

## 🖥️ System Flow
```
Start → Load Data File → Display Menu → Perform Task → Save & Exit
```

**Menu Options:**
```
==============================
  Personal Habit Tracker Menu
==============================
1. Add Habit
2. Log Progress
3. Show Habit Stats
4. Rank Habits
5. Undo Last Entry
6. Save and Exit
```

---

## 🚀 How to Run

### Prerequisites
- C++ compiler (g++ recommended)

### Steps
```bash
# Clone the repository
git clone https://github.com/Sharvil1509/Habit-Tracker.git

# Navigate to the project folder
cd Habit-Tracker

# Compile the code
g++ -o habit_tracker main.cpp

# Run the application
./habit_tracker
```

---

## 📂 Project Structure
```
Habit-Tracker/
│
├── main.cpp          # Main source code
├── habit_data.txt    # Auto-generated data file (created on first save)
└── README.md         # Project documentation
```

---

## 🔍 OOP Concepts Applied
- **Encapsulation** — Habit data and functions grouped in `Habit` class
- **Abstraction** — Internal DSA implementation hidden from user
- **Modularity** — Separate `Habit` and `HabitTracker` classes
- **Reusability** — Class structure works for any number of habits

---

## 📚 Tech Stack
- **Language:** C++
- **Concepts:** Data Structures & Algorithms, OOP, File Handling
- **STL Used:** `unordered_map`, `vector`, `stack`, `priority_queue`

---

## 👨‍💻 Author
**Sharvil Ganesh Nikam**  
B.Tech IT Student | AISSMS IOIT, Pune  
[LinkedIn](https://www.linkedin.com/in/sharvil-nikam) • [GitHub](https://github.com/Sharvil1509)