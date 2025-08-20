/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QStackedWidget *stackedWidget;
    QWidget *addTaskPage;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QLineEdit *taskNameInput;
    QLineEdit *subjectInput;
    QLineEdit *deadlineInput;
    QComboBox *priorityCombo;
    QComboBox *difficultyCombo;
    QPushButton *submitTaskButton;
    QPushButton *cancelTaskButton;
    QWidget *taskListPage;
    QTableWidget *taskTable;
    QPushButton *addTaskButton;
    QPushButton *applySortButton;
    QComboBox *filterCombo;
    QComboBox *sortCombo;
    QPushButton *applyFilterButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(794, 648);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName("gridLayout");
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        addTaskPage = new QWidget();
        addTaskPage->setObjectName("addTaskPage");
        verticalLayoutWidget = new QWidget(addTaskPage);
        verticalLayoutWidget->setObjectName("verticalLayoutWidget");
        verticalLayoutWidget->setGeometry(QRect(170, 80, 431, 231));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        taskNameInput = new QLineEdit(verticalLayoutWidget);
        taskNameInput->setObjectName("taskNameInput");

        verticalLayout->addWidget(taskNameInput);

        subjectInput = new QLineEdit(verticalLayoutWidget);
        subjectInput->setObjectName("subjectInput");

        verticalLayout->addWidget(subjectInput);

        deadlineInput = new QLineEdit(verticalLayoutWidget);
        deadlineInput->setObjectName("deadlineInput");

        verticalLayout->addWidget(deadlineInput);

        priorityCombo = new QComboBox(verticalLayoutWidget);
        priorityCombo->setObjectName("priorityCombo");

        verticalLayout->addWidget(priorityCombo);

        difficultyCombo = new QComboBox(verticalLayoutWidget);
        difficultyCombo->setObjectName("difficultyCombo");

        verticalLayout->addWidget(difficultyCombo);

        submitTaskButton = new QPushButton(addTaskPage);
        submitTaskButton->setObjectName("submitTaskButton");
        submitTaskButton->setGeometry(QRect(329, 320, 131, 29));
        cancelTaskButton = new QPushButton(addTaskPage);
        cancelTaskButton->setObjectName("cancelTaskButton");
        cancelTaskButton->setGeometry(QRect(350, 360, 90, 29));
        stackedWidget->addWidget(addTaskPage);
        taskListPage = new QWidget();
        taskListPage->setObjectName("taskListPage");
        taskTable = new QTableWidget(taskListPage);
        taskTable->setObjectName("taskTable");
        taskTable->setGeometry(QRect(0, 70, 771, 411));
        addTaskButton = new QPushButton(taskListPage);
        addTaskButton->setObjectName("addTaskButton");
        addTaskButton->setGeometry(QRect(340, 490, 90, 29));
        applySortButton = new QPushButton(taskListPage);
        applySortButton->setObjectName("applySortButton");
        applySortButton->setGeometry(QRect(400, 40, 111, 29));
        filterCombo = new QComboBox(taskListPage);
        filterCombo->setObjectName("filterCombo");
        filterCombo->setGeometry(QRect(0, 40, 121, 28));
        sortCombo = new QComboBox(taskListPage);
        sortCombo->setObjectName("sortCombo");
        sortCombo->setGeometry(QRect(270, 40, 121, 28));
        applyFilterButton = new QPushButton(taskListPage);
        applyFilterButton->setObjectName("applyFilterButton");
        applyFilterButton->setGeometry(QRect(130, 40, 111, 29));
        stackedWidget->addWidget(taskListPage);

        gridLayout->addWidget(stackedWidget, 1, 0, 1, 1);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 794, 25));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);
        QWidget::setTabOrder(filterCombo, applyFilterButton);
        QWidget::setTabOrder(applyFilterButton, sortCombo);
        QWidget::setTabOrder(sortCombo, applySortButton);
        QWidget::setTabOrder(applySortButton, taskTable);
        QWidget::setTabOrder(taskTable, addTaskButton);

        retranslateUi(MainWindow);

        stackedWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        taskNameInput->setText(QCoreApplication::translate("MainWindow", "Enter Task Name ", nullptr));
        subjectInput->setText(QCoreApplication::translate("MainWindow", "Enter Subject Name ", nullptr));
        deadlineInput->setText(QCoreApplication::translate("MainWindow", "Deadline (YYYY-MM-DD)", nullptr));
        submitTaskButton->setText(QCoreApplication::translate("MainWindow", "Submit Task", nullptr));
        cancelTaskButton->setText(QCoreApplication::translate("MainWindow", "Cancle Task", nullptr));
        addTaskButton->setText(QCoreApplication::translate("MainWindow", "Add Task", nullptr));
        applySortButton->setText(QCoreApplication::translate("MainWindow", "Apply Sort", nullptr));
        applyFilterButton->setText(QCoreApplication::translate("MainWindow", "Apply Filter", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
