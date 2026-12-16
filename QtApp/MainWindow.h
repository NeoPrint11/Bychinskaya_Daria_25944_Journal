#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "Journal.h"
#include <QMainWindow>

class QTableWidget;
class QLineEdit;
class QComboBox;
class QSpinBox;
class QTextEdit;

class MainWindow : public QMainWindow{
    Journal& journal;
    QTableWidget* students;
    QTableWidget* subjects;
    QTableWidget* grades;
    QLineEdit* name;
    QLineEdit* group;
    QLineEdit* subject_name;
    QComboBox* student;
    QComboBox* subject;
    QSpinBox* value;
    QTextEdit* report;

    void refresh();
    void closeEvent(QCloseEvent* event) override;

    public:
    MainWindow(Journal& journal);
};

#endif
