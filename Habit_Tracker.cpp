// Use standard C++ includes instead of <bits/stdc++.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <stack>
#include <queue>
#include <iomanip>
#include <limits>
using namespace std;

// Utility function to trim whitespace
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\n\r");
    size_t end = s.find_last_not_of(" \t\n\r");
    return (start == string::npos) ? "" : s.substr(start, end - start + 1);
}

struct LogEntry {
    string date;
    bool completed;
};

class Habit {
public:
    string name;
    vector<LogEntry> logs;

    Habit() {}
    Habit(string n) : name(n) {}

    void addLog(const string& date, bool completed) {
        logs.push_back({date, completed});
    }

    double getCompletionRate() const {
        if (logs.empty()) return 0.0;
        int done = 0;
        for (auto& log : logs)
            if (log.completed) done++;
        return (double(done) / logs.size()) * 100.0;
    }

    int getCurrentStreak() const {
        int streak = 0;
        for (int i = logs.size() - 1; i >= 0; i--) {
            if (logs[i].completed) streak++;
            else break;
        }
        return streak;
    }

    void showStats() const {
        cout << "\nHabit: " << name << endl;
        cout << "Total Days Tracked: " << logs.size() << endl;
        cout << "Completion Rate: " << fixed << setprecision(2)
             << getCompletionRate() << "%" << endl;
        cout << "Current Streak: " << getCurrentStreak() << " days" << endl;
    }
};

class HabitTracker {
private:
    unordered_map<string, Habit> habits;
    stack<pair<string, LogEntry>> undoStack;
    const string filename = "habit_data.txt";

public:
    void addHabit(const string& raw_name) {
        string name = trim(raw_name);
        if (name.empty()) {
            cout << "Habit name cannot be empty!\n";
            return;
        }
        if (habits.find(name) != habits.end()) {
            cout << "Habit already exists!\n";
            return;
        }
        habits[name] = Habit(name);
        cout << "Habit '" << name << "' added successfully!\n";
    }

    void logProgress(const string& raw_name, const string& date, bool done) {
        string name = trim(raw_name);
        if (habits.find(name) == habits.end()) {
            cout << "Habit not found!\n";
            return;
        }
        habits[name].addLog(date, done);
        undoStack.push({name, {date, done}});
        cout << "Progress logged successfully!\n";
    }

    void undoLast() {
        if (undoStack.empty()) {
            cout << "Nothing to undo!\n";
            return;
        }
        auto last = undoStack.top();
        undoStack.pop();
        string habitName = last.first;
        if (!habits[habitName].logs.empty())
            habits[habitName].logs.pop_back();
        cout << "Last log for '" << habitName << "' undone.\n";
    }

    void showStats(const string& raw_name) {
        string name = trim(raw_name);
        if (habits.find(name) == habits.end()) {
            cout << "Habit not found!\n";
            return;
        }
        habits[name].showStats();
    }

    void rankHabits() {
        if (habits.empty()) {
            cout << "No habits to rank!\n";
            return;
        }

        priority_queue<pair<double, string>> pq;
        for (auto it = habits.begin(); it != habits.end(); ++it)
            pq.push({it->second.getCompletionRate(), it->first});

        cout << "\n=== Top Habits ===\n";
        int rank = 1;
        while (!pq.empty()) {
            auto top = pq.top();
            pq.pop();
            cout << rank++ << ". " << top.second << " ("
                 << fixed << setprecision(1) << top.first << "%)\n";
        }
    }

    void saveToFile() {
        ofstream fout(filename);
        if (!fout) {
            cout << "Error: Could not open file for saving!\n";
            return;
        }
        for (auto it = habits.begin(); it != habits.end(); ++it) {
            fout << it->first << "\n";
            fout << it->second.logs.size() << "\n";
            for (size_t i = 0; i < it->second.logs.size(); ++i)
                fout << it->second.logs[i].date << " " << it->second.logs[i].completed << "\n";
        }
        fout.close();
        cout << "Data saved successfully!\n";
    }

    void loadFromFile() {
        ifstream fin(filename);
        if (!fin) {
            cout << "No saved data found. Starting fresh.\n";
            return;
        }
        string name;
        while (getline(fin, name)) {
            name = trim(name);
            int n;
            fin >> n;
            fin.ignore(numeric_limits<streamsize>::max(), '\n');
            Habit h(name);
            for (int i = 0; i < n; i++) {
                LogEntry log;
                fin >> log.date >> log.completed;
                fin.ignore(numeric_limits<streamsize>::max(), '\n');
                h.logs.push_back(log);
            }
            habits[name] = h;
        }
        fin.close();
        cout << "Data loaded successfully!\n";
    }
};

int main() {
    HabitTracker tracker;
    tracker.loadFromFile();

    while (true) {
        cout << "\n==============================\n";
        cout << "  Personal Habit Tracker Menu\n";
        cout << "==============================\n";
        cout << "1. Add Habit\n";
        cout << "2. Log Progress\n";
        cout << "3. Show Habit Stats\n";
        cout << "4. Rank Habits\n";
        cout << "5. Undo Last Entry\n";
        cout << "6. Save and Exit\n";
        cout << "Enter choice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear rest of line

        if (choice == 1) {
                string name;
                cout << "Enter habit name (e.g., Exercise): ";
                getline(cin, name);
                tracker.addHabit(name);
        } else if (choice == 2) {
                string name, date;
                bool done;
                cout << "Enter habit name (e.g., Exercise): ";
                getline(cin, name);
                cout << "Enter date (YYYY-MM-DD, e.g., 2025-10-16): ";
                getline(cin, date);
                cout << "Completed today? (Type 1 for Yes or 0 for No): ";
                string input;
                getline(cin, input);
                if (input == "1" || input == "yes" || input == "Yes")
                    done = true;
                else if (input == "0" || input == "no" || input == "No")
                    done = false;
                else {
                    cout << "Invalid input for completion. Enter 1/yes or 0/no.\n";
                    continue;
                }
                tracker.logProgress(name, date, done);
        } else if (choice == 3) {
                string name;
                cout << "Enter habit name (e.g., Exercise): ";
                getline(cin, name);
                tracker.showStats(name);
        } else if (choice == 4) {
            tracker.rankHabits();
        } else if (choice == 5) {
            tracker.undoLast();
        } else if (choice == 6) {
            tracker.saveToFile();
            cout << "Exiting... Goodbye!\n";
            break;
        } else {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}