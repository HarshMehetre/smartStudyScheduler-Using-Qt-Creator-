An advanced GUI-based task scheduler using Qt (C++ GUI Framework).


Key Features
    Multi-page GUI layout
    Task addition and visualization using QTableWidget
    Sorting: By name, deadline, priority, difficulty
    Filtering: Done/Undone, Priority-based, Difficulty-based
    Mark tasks as done with strike-through UI
    Persistent storage using tasks.txt

🛠️ Installation

Prerequisites:
    Install Qt Creator from https://www.qt.io/download

Steps:
    Open Qt Creator and select File > New Project > Qt Widgets Application
    Set project name: SmartStudyScheduler   
    Choose build kit (Desktop Qt x.x.x GCC or MSVC)
    Replace generated mainwindow.h, mainwindow.cpp, and UI (mainwindow.ui) with project files
    Build and run the project

📚 How to Use

Task List Page (Main Page):
    Shows all your tasks
    Use Sort and Filter dropdowns to organize view
    Press ✔ Done to mark a task as completed
    Press 🗑 to delete a task
    
Add Task Page:
    Press ➕ to open the add task page
    Fill in task name, subject, deadline, priority, and difficulty
    Press Submit to add it to your list
    All data is stored in tasks.txt for persistence.

🧠 DSA Concepts Used

    QVector for dynamic task list
    Sorting algorithms (std::sort) with custom comparators
    Lambda expressions for filtering
    File I/O for persistent storage

🔮 Future Improvements
    Deadline reminders / notifications
    Calendar integration
    Pomodoro timer (optional)
    Export tasks to CSV or PDF

👨‍💻 Author
Harshwardhan Mehetre
B.Tech Student(DSA0325)

🏁 Final Notes
This project is ideal for demonstrating practical application of C++, GUI design with Qt, and fundamental DSA usage in real-world scenarios.