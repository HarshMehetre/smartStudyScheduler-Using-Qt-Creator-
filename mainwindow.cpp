#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QDate>
#include <QHBoxLayout>
#include <QPushButton>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    ui->priorityCombo->addItem("Select Priority");
    ui->priorityCombo->addItems({"High", "Medium", "Low"});
    ui->difficultyCombo->addItem("Select Difficulty");
    ui->difficultyCombo->addItems({"Easy", "Medium", "Hard"});
    ui->sortCombo->addItems({"Sort by...", "Deadline", "Priority", "Difficulty", "Name"});
    ui->filterCombo->addItems({"All Tasks", "Not Done", "Only Done", "High Priority", "Medium Priority", "Low Priority", "Easy", "Medium", "Hard"});

    QModelIndex idx1 = ui->priorityCombo->model()->index(0, 0);
    ui->priorityCombo->model()->setData(idx1, 0, Qt::UserRole - 1);

    QModelIndex idx2 = ui->difficultyCombo->model()->index(0, 0);
    ui->difficultyCombo->model()->setData(idx2, 0, Qt::UserRole - 1);

    connect(ui->applySortButton, &QPushButton::clicked, this, &MainWindow::applySorting);
    connect(ui->applyFilterButton, &QPushButton::clicked, this, &MainWindow::applyFiltering);
    connect(ui->addTaskButton, &QPushButton::clicked, this, &MainWindow::openAddTaskPage);
    connect(ui->submitTaskButton, &QPushButton::clicked, this, &MainWindow::submitTask);
    connect(ui->cancelTaskButton, &QPushButton::clicked, this, &MainWindow::cancelTask);

    loadTasksFromFile();
    filteredTasks = tasks;
    showTasks();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::openAddTaskPage() {
    ui->stackedWidget->setCurrentWidget(ui->addTaskPage);
}

void MainWindow::cancelTask() {
    ui->stackedWidget->setCurrentWidget(ui->taskListPage);
}

void MainWindow::submitTask() {
    if (ui->priorityCombo->currentIndex() == 0 || ui->difficultyCombo->currentIndex() == 0) {
        QMessageBox::warning(this, "Input Error", "Please select priority and difficulty.");
        return;
    }

    Task newTask;
    newTask.name = ui->taskNameInput->text();
    newTask.subject = ui->subjectInput->text();
    newTask.priority = ui->priorityCombo->currentText();
    newTask.deadline = ui->deadlineInput->text();
    newTask.difficulty = ui->difficultyCombo->currentText();
    newTask.isDone = false;

    if (newTask.name.isEmpty() || newTask.subject.isEmpty() || newTask.deadline.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please fill all fields.");
        return;
    }

    tasks.append(newTask);
    saveTasksToFile();
    filteredTasks = tasks;
    showTasks();
    ui->stackedWidget->setCurrentWidget(ui->taskListPage);
}

void MainWindow::showTasks() {
    ui->taskTable->clearContents();
    ui->taskTable->setRowCount(filteredTasks.size());
    ui->taskTable->setColumnCount(7);

    QStringList headers = {"Name", "Subject", "Priority", "Deadline", "Difficulty", "Done", "Delete"};
    ui->taskTable->setHorizontalHeaderLabels(headers);

    for (int i = 0; i < filteredTasks.size(); ++i) {
        const Task &task = filteredTasks[i];

        QTableWidgetItem *nameItem = new QTableWidgetItem(task.name);
        if (task.name.startsWith("[✔]")) {
            nameItem->setForeground(Qt::gray);
            QFont font = nameItem->font();
            font.setStrikeOut(true);
            nameItem->setFont(font);
        }
        ui->taskTable->setItem(i, 0, nameItem);

        ui->taskTable->setItem(i, 1, new QTableWidgetItem(task.subject));
        ui->taskTable->setItem(i, 2, new QTableWidgetItem(task.priority));

        QTableWidgetItem *deadlineItem = new QTableWidgetItem(task.deadline);
        QDate deadlineDate = QDate::fromString(task.deadline, "yyyy-MM-dd");
        if (deadlineDate.isValid() && deadlineDate < QDate::currentDate()) {
            deadlineItem->setForeground(Qt::red);
        }
        ui->taskTable->setItem(i, 3, deadlineItem);

        ui->taskTable->setItem(i, 4, new QTableWidgetItem(task.difficulty));

        QPushButton *doneBtn = new QPushButton("✔ Done");
        doneBtn->setStyleSheet("background-color: #4CAF50; color: white; font-weight: bold;");
        doneBtn->setToolTip("Click to mark this task as done");

        connect(doneBtn, &QPushButton::clicked, [=]() {
            for (Task &t : tasks) {
                if (t.name == task.name && t.subject == task.subject && t.deadline == task.deadline)
                    t.name = "[✔] " + t.name;
            }
            saveTasksToFile();
            applyFiltering(); // Re-apply filter to update list
        });

        QWidget *doneWidget = new QWidget();
        QHBoxLayout *doneLayout = new QHBoxLayout(doneWidget);
        doneLayout->addWidget(doneBtn);
        doneLayout->setContentsMargins(0, 0, 0, 0);
        doneLayout->setAlignment(Qt::AlignCenter);
        ui->taskTable->setCellWidget(i, 5, doneWidget);

        QPushButton *delBtn = new QPushButton("🗑");
        delBtn->setStyleSheet("background-color: #E53935; color: white; font-weight: bold;");
        delBtn->setToolTip("Click to delete this task");

        connect(delBtn, &QPushButton::clicked, [=]() {
            tasks.erase(std::remove_if(tasks.begin(), tasks.end(), [&](Task t) {
                            return t.name == task.name && t.subject == task.subject && t.deadline == task.deadline;
                        }), tasks.end());
            saveTasksToFile();
            applyFiltering(); // Re-apply filter to refresh list
        });

        QWidget *delWidget = new QWidget();
        QHBoxLayout *delLayout = new QHBoxLayout(delWidget);
        delLayout->addWidget(delBtn);
        delLayout->setContentsMargins(0, 0, 0, 0);
        delLayout->setAlignment(Qt::AlignCenter);
        ui->taskTable->setCellWidget(i, 6, delWidget);
    }

    ui->taskTable->resizeColumnsToContents();
}


void MainWindow::saveTasksToFile() {
    QFile file("tasks.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        for (const Task &task : tasks) {
            out << task.name << "," << task.subject << "," << task.priority << ","
                << task.deadline << "," << task.difficulty << "," << (task.isDone ? "1" : "0") << "\n";
        }
        file.close();
    }
}

void MainWindow::loadTasksFromFile() {
    QFile file("tasks.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        tasks.clear();
        while (!in.atEnd()) {
            QStringList fields = in.readLine().split(",");
            if (fields.size() == 6) {
                Task task = {fields[0], fields[1], fields[2], fields[3], fields[4], fields[5] == "1"};
                tasks.append(task);
            }
        }
        file.close();
    }
}

void MainWindow::applySorting() {
    QString option = ui->sortCombo->currentText();
    std::sort(filteredTasks.begin(), filteredTasks.end(), [=](Task a, Task b) {
        if (option == "Deadline") return a.deadline < b.deadline;
        if (option == "Priority") {
            QStringList order = {"High", "Medium", "Low"};
            return order.indexOf(a.priority) < order.indexOf(b.priority);
        }
        if (option == "Difficulty") {
            QStringList order = {"Easy", "Medium", "Hard"};
            return order.indexOf(a.difficulty) < order.indexOf(b.difficulty);
        }
        if (option == "Name") return a.name < b.name;
        return false;
    });
    showTasks();
}

void MainWindow::applyFiltering() {
    QString f = ui->filterCombo->currentText();
    filteredTasks = tasks;

    if (f == "High Priority" || f == "Medium Priority" || f == "Low Priority") {
        QString val = f.split(" ")[0];
        filteredTasks.erase(std::remove_if(filteredTasks.begin(), filteredTasks.end(),
                                           [=](Task t){ return t.priority != val; }), filteredTasks.end());
    } else if (f == "Easy" || f == "Medium" || f == "Hard") {
        filteredTasks.erase(std::remove_if(filteredTasks.begin(), filteredTasks.end(),
                                           [=](Task t){ return t.difficulty != f; }), filteredTasks.end());
    } else if (f == "Only Done") {
        filteredTasks.erase(std::remove_if(filteredTasks.begin(), filteredTasks.end(),
                                           [](Task t){ return !t.isDone; }), filteredTasks.end());
    } else if (f == "Not Done") {
        filteredTasks.erase(std::remove_if(filteredTasks.begin(), filteredTasks.end(),
                                           [](Task t){ return t.isDone; }), filteredTasks.end());
    }

    applySorting();
}
