#include "MainWindow.h"
#include <QCloseEvent>
#include <QComboBox>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QTabWidget>
#include <QTextEdit>
#include <QVBoxLayout>

QTableWidget* create_table(const QStringList& headings, const QString& name) {
    QTableWidget* table = new QTableWidget(0, headings.size());
    table->setObjectName(name);
    table->setHorizontalHeaderLabels(headings);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    table->verticalHeader()->hide();
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    return table;
}

void add_row(QTableWidget* table, const QStringList& values) {
    int row = table->rowCount();
    table->insertRow(row);
    for (int i = 0; i < values.size(); i++) {
        QTableWidgetItem* item = new QTableWidgetItem(values[i]);
        item->setToolTip(values[i]);
        table->setItem(row, i, item);
    }
}

MainWindow::MainWindow(Journal& journal) : journal(journal) {
    setWindowTitle("Электронный журнал успеваемости");
    resize(900, 600);
    QWidget* central = new QWidget;
    setCentralWidget(central);
    QVBoxLayout* layout = new QVBoxLayout(central);
    QTabWidget* tabs = new QTabWidget;
    layout->addWidget(tabs);

    QWidget* students_page = new QWidget;
    QVBoxLayout* students_layout = new QVBoxLayout(students_page);
    students = create_table({"ID", "ФИО", "Группа"}, "students");
    students_layout->addWidget(students);
    QHBoxLayout* student_fields = new QHBoxLayout;
    name = new QLineEdit;
    name->setObjectName("name");
    name->setPlaceholderText("ФИО");
    group = new QLineEdit;
    group->setObjectName("group");
    group->setPlaceholderText("Группа");
    QPushButton* add_student = new QPushButton("Добавить студента");
    add_student->setObjectName("add_student");
    QPushButton* remove_student = new QPushButton("Удалить выбранного");
    remove_student->setObjectName("remove_student");
    student_fields->addWidget(name);
    student_fields->addWidget(group);
    student_fields->addWidget(add_student);
    student_fields->addWidget(remove_student);
    students_layout->addLayout(student_fields);
    tabs->addTab(students_page, "Студенты");
    connect(add_student, &QPushButton::clicked, this, [this] {
        if (name->text().trimmed().isEmpty() || group->text().trimmed().isEmpty()) return;
        this->journal.add_student(name->text().toStdString(), group->text().toStdString());
        name->clear();
        group->clear();
        refresh();
    });
    connect(remove_student, &QPushButton::clicked, this, [this] {
        int row = students->currentRow();
        if (row == -1) return;
        this->journal.remove_student(students->item(row, 0)->text().toInt());
        refresh();
    });

    QWidget* subjects_page = new QWidget;
    QVBoxLayout* subjects_layout = new QVBoxLayout(subjects_page);
    subjects = create_table({"ID", "Дисциплина"}, "subjects");
    subjects_layout->addWidget(subjects);
    QHBoxLayout* subject_fields = new QHBoxLayout;
    subject_name = new QLineEdit;
    subject_name->setObjectName("subject_name");
    subject_name->setPlaceholderText("Название дисциплины");
    QPushButton* add_subject = new QPushButton("Добавить дисциплину");
    add_subject->setObjectName("add_subject");
    QPushButton* remove_subject = new QPushButton("Удалить выбранную");
    remove_subject->setObjectName("remove_subject");
    subject_fields->addWidget(subject_name);
    subject_fields->addWidget(add_subject);
    subject_fields->addWidget(remove_subject);
    subjects_layout->addLayout(subject_fields);
    tabs->addTab(subjects_page, "Дисциплины");
    connect(add_subject, &QPushButton::clicked, this, [this] {
        if (subject_name->text().trimmed().isEmpty()) return;
        int count = (int)this->journal.get_subjects().size();
        this->journal.add_subject(subject_name->text().toStdString());
        if ((int)this->journal.get_subjects().size() == count) {
            QMessageBox::information(this, "Дисциплина", "Такая дисциплина уже есть.");
            return;
        }
        subject_name->clear();
        refresh();
    });
    connect(remove_subject, &QPushButton::clicked, this, [this] {
        int row = subjects->currentRow();
        if (row == -1) return;
        this->journal.remove_subject(subjects->item(row, 0)->text().toInt());
        refresh();
    });

    QWidget* grades_page = new QWidget;
    QVBoxLayout* grades_layout = new QVBoxLayout(grades_page);
    grades = create_table({"№", "Студент", "Дисциплина", "Оценка"}, "grades");
    grades_layout->addWidget(grades);
    QHBoxLayout* grade_fields = new QHBoxLayout;
    student = new QComboBox;
    student->setObjectName("student");
    subject = new QComboBox;
    subject->setObjectName("subject");
    value = new QSpinBox;
    value->setObjectName("value");
    value->setRange(2, 5);
    value->setValue(5);
    QPushButton* add_grade = new QPushButton("Добавить оценку");
    add_grade->setObjectName("add_grade");
    QPushButton* change_grade = new QPushButton("Изменить выбранную");
    change_grade->setObjectName("change_grade");
    grade_fields->addWidget(student);
    grade_fields->addWidget(subject);
    grade_fields->addWidget(value);
    grade_fields->addWidget(add_grade);
    grade_fields->addWidget(change_grade);
    grades_layout->addLayout(grade_fields);
    tabs->addTab(grades_page, "Оценки");
    connect(add_grade, &QPushButton::clicked, this, [this] {
        if (student->currentIndex() == -1 || subject->currentIndex() == -1) return;
        this->journal.add_grade(student->currentData().toInt(), subject->currentData().toInt(), value->value());
        refresh();
    });
    connect(change_grade, &QPushButton::clicked, this, [this] {
        int row = grades->currentRow();
        if (row == -1) return;
        this->journal.change_grade(row + 1, value->value());
        refresh();
    });

    report = new QTextEdit;
    report->setObjectName("report");
    report->setReadOnly(true);
    tabs->addTab(report, "Общий отчёт");
    QPushButton* save = new QPushButton("Сохранить");
    save->setObjectName("save");
    layout->addWidget(save);
    connect(save, &QPushButton::clicked, this, [this] {
        if (this->journal.save()) QMessageBox::information(this, "Сохранение", "Данные сохранены.");
        else QMessageBox::warning(this, "Сохранение", "Не удалось сохранить journal.txt.");
    });
    refresh();
}

void MainWindow::refresh() {
    students->setRowCount(0);
    subjects->setRowCount(0);
    grades->setRowCount(0);
    student->clear();
    subject->clear();
    for (const Student& s : journal.get_students()) {
        QString id = QString::number(s.get_id());
        QString name = QString::fromStdString(s.get_name());
        QString group = QString::fromStdString(s.get_group());
        add_row(students, {id, name, group});
        student->addItem(id + " | " + name + " | " + group, s.get_id());
    }
    for (const Subject& s : journal.get_subjects()) {
        QString id = QString::number(s.get_id());
        QString name = QString::fromStdString(s.get_name());
        add_row(subjects, {id, name});
        subject->addItem(id + " | " + name, s.get_id());
    }
    for (int i = 0; i < (int)journal.get_grades().size(); i++) {
        const Grade& g = journal.get_grades()[i];
        QString name;
        QString discipline;
        for (const Student& s : journal.get_students()) {
            if (s.get_id() == g.get_student_id()) name = QString::fromStdString(s.get_name());
        }
        for (const Subject& s : journal.get_subjects()) {
            if (s.get_id() == g.get_subject_id()) discipline = QString::fromStdString(s.get_name());
        }
        add_row(grades, {QString::number(i + 1), name, discipline, QString::number(g.get_value())});
    }
    report->setPlainText(QString::fromStdString(journal.get_report()));
}

void MainWindow::closeEvent(QCloseEvent* event) {
    if (journal.save()) event->accept();
    else {
        QMessageBox::warning(this, "Сохранение", "Не удалось сохранить journal.txt.");
        event->ignore();
    }
}
