#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

struct Task {
    QString name, subject, priority, deadline, difficulty;
    bool isDone = false;
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void showTasks();
    void saveTasksToFile();
    void loadTasksFromFile();
    void applySorting();
    void applyFiltering();
    void openAddTaskPage();
    void submitTask();
    void cancelTask();

private:
    Ui::MainWindow *ui;
    QVector<Task> tasks;
    QVector<Task> filteredTasks;
};

#endif // MAINWINDOW_H
