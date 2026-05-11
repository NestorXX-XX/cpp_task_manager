#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// Task class represents one task in the task manager
class Task {
private:
    string description;
    bool completed;

public:
    // constructor
    Task(string desc, bool isCompleted = false) {
        description = desc;
        completed = isCompleted;
    }

    // gets the task description
    string getDescription() const {
        return description;
    }

    // checks if the task is completed
    bool isCompleted() const {
        return completed;
    }

    // marks the task as completed
    void markCompleted() {
        completed = true;
    }

    // displays the task
    void displayTask(int index) const {
        cout << index + 1 << ". ";
        if (completed) {
            cout << "[X] ";
        } else {
            cout << "[ ] ";
        }
        cout << description << endl;
    }
};

// shows the main menu to the user
void displayMenu() {
    cout << "\n===== Task Manager =====" << endl;
    cout << "1. Add task" << endl;
    cout << "2. View tasks" << endl;
    cout << "3. Mark task as completed" << endl;
    cout << "4. Save tasks" << endl;
    cout << "5. Load tasks" << endl;
    cout << "6. Exit" << endl;
    cout << "Choose an option: ";
}

// adds a new task to the vector
void addTask(vector<Task>& tasks) {
    string description;

    cout << "Enter the task description: ";
    cin.ignore();
    getline(cin, description);

    if (description.empty()) {
        cout << "Task cannot be empty." << endl;
    } else {
        tasks.push_back(Task(description));
        cout << "Task added successfully." << endl;
    }
}

// displays all tasks
void viewTasks(const vector<Task>& tasks) {
    if (tasks.empty()) {
        cout << "No tasks available." << endl;
        return;
    }

    cout << "\nYour Tasks:" << endl;
    for (int i = 0; i < tasks.size(); i++) {
        tasks[i].displayTask(i);
    }
}

// marks a selected task as completed
void completeTask(vector<Task>& tasks) {
    int taskNumber;

    if (tasks.empty()) {
        cout << "No tasks to complete." << endl;
        return;
    }

    viewTasks(tasks);

    cout << "Enter the task number to mark as completed: ";
    cin >> taskNumber;

    if (taskNumber < 1 || taskNumber > tasks.size()) {
        cout << "Invalid task number." << endl;
    } else {
        tasks[taskNumber - 1].markCompleted();
        cout << "Task marked as completed." << endl;
    }
}

// saves tasks to a text file
void saveTasks(const vector<Task>& tasks) {
    ofstream file("tasks.txt");

    if (!file) {
        cout << "Error opening file for saving." << endl;
        return;
    }

    for (const Task& task : tasks) {
        file << task.isCompleted() << "|" << task.getDescription() << endl;
    }

    file.close();
    cout << "Tasks saved to tasks.txt." << endl;
}

// loads tasks from a text file
void loadTasks(vector<Task>& tasks) {
    ifstream file("tasks.txt");
    string line;

    if (!file) {
        cout << "No saved task file found." << endl;
        return;
    }

    tasks.clear();

    while (getline(file, line)) {
        if (line.length() > 2) {
            bool completed = line[0] == '1';
            string description = line.substr(2);
            tasks.push_back(Task(description, completed));
        }
    }

    file.close();
    cout << "Tasks loaded successfully." << endl;
}

// main program
int main() {
    vector<Task> tasks;
    int choice = 0;

    cout << "Welcome to the C++ Task Manager!" << endl;

    while (choice != 6) {
        displayMenu();
        cin >> choice;

        if (choice == 1) {
            addTask(tasks);
        } else if (choice == 2) {
            viewTasks(tasks);
        } else if (choice == 3) {
            completeTask(tasks);
        } else if (choice == 4) {
            saveTasks(tasks);
        } else if (choice == 5) {
            loadTasks(tasks);
        } else if (choice == 6) {
            saveTasks(tasks);
            cout << "Goodbye!" << endl;
        } else {
            cout << "Invalid option. Please try again." << endl;
        }
    }

    return 0;
}