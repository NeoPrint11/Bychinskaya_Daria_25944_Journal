#include "MainWindow.h"
#include <gtest/gtest.h>
#include <QApplication>
#include <QComboBox>
#include <QDir>
#include <QFileInfo>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QTemporaryDir>
#include <QTextEdit>

TEST(QtAppTest, AddStudent) {
    Journal journal;
    MainWindow window(journal);
    window.findChild<QLineEdit*>("name")->setText("Анна");
    window.findChild<QLineEdit*>("group")->setText("25944");
    window.findChild<QPushButton*>("add_student")->click();
    ASSERT_EQ(journal.get_students().size(), 1u);
    QTableWidget* table = window.findChild<QTableWidget*>("students");
    ASSERT_EQ(table->rowCount(), 1);
    EXPECT_EQ(table->item(0, 1)->text(), "Анна");
    EXPECT_EQ(window.findChild<QComboBox*>("student")->currentData().toInt(), 1);
}

TEST(QtAppTest, AddSubject) {
    Journal journal;
    MainWindow window(journal);
    window.findChild<QLineEdit*>("subject_name")->setText("ООП");
    window.findChild<QPushButton*>("add_subject")->click();
    ASSERT_EQ(journal.get_subjects().size(), 1u);
    EXPECT_EQ(window.findChild<QTableWidget*>("subjects")->rowCount(), 1);
    EXPECT_EQ(window.findChild<QComboBox*>("subject")->currentData().toInt(), 1);
}

TEST(QtAppTest, AddAndChangeGrade) {
    Journal journal;
    journal.add_student("Анна", "25944");
    journal.add_student("Иван", "25945");
    journal.add_subject("ООП");
    journal.add_subject("Математика");
    MainWindow window(journal);
    window.findChild<QComboBox*>("student")->setCurrentIndex(1);
    window.findChild<QComboBox*>("subject")->setCurrentIndex(1);
    window.findChild<QSpinBox*>("value")->setValue(4);
    window.findChild<QPushButton*>("add_grade")->click();
    ASSERT_EQ(journal.get_grades().size(), 1u);
    EXPECT_EQ(journal.get_grades()[0].get_student_id(), 2);
    EXPECT_EQ(journal.get_grades()[0].get_subject_id(), 2);
    QTableWidget* table = window.findChild<QTableWidget*>("grades");
    ASSERT_EQ(table->rowCount(), 1);
    EXPECT_EQ(table->item(0, 3)->text(), "4");
    table->selectRow(0);
    window.findChild<QSpinBox*>("value")->setValue(2);
    window.findChild<QPushButton*>("change_grade")->click();
    EXPECT_EQ(journal.get_grades()[0].get_value(), 2);
    EXPECT_EQ(table->item(0, 3)->text(), "2");
    EXPECT_NE(window.findChild<QTextEdit*>("report")->toPlainText().indexOf("средний балл: 2.00"), -1);
}

TEST(QtAppTest, RemoveStudentWithGrades) {
    Journal journal;
    journal.add_student("Анна", "25944");
    journal.add_subject("ООП");
    journal.add_grade(1, 1, 5);
    MainWindow window(journal);
    window.findChild<QTableWidget*>("students")->selectRow(0);
    window.findChild<QPushButton*>("remove_student")->click();
    EXPECT_TRUE(journal.get_students().empty());
    EXPECT_TRUE(journal.get_grades().empty());
    EXPECT_EQ(window.findChild<QTableWidget*>("grades")->rowCount(), 0);
    EXPECT_EQ(window.findChild<QComboBox*>("student")->count(), 0);
}

TEST(QtAppTest, RemoveSubjectWithGrades) {
    Journal journal;
    journal.add_student("Анна", "25944");
    journal.add_subject("ООП");
    journal.add_grade(1, 1, 5);
    MainWindow window(journal);
    window.findChild<QTableWidget*>("subjects")->selectRow(0);
    window.findChild<QPushButton*>("remove_subject")->click();
    EXPECT_TRUE(journal.get_subjects().empty());
    EXPECT_TRUE(journal.get_grades().empty());
    EXPECT_EQ(window.findChild<QTableWidget*>("grades")->rowCount(), 0);
}

TEST(QtAppTest, SaveOnClose) {
    QTemporaryDir directory;
    ASSERT_TRUE(directory.isValid());
    QString original = QDir::currentPath();
    ASSERT_TRUE(QDir::setCurrent(directory.path()));
    Journal journal;
    journal.add_student("Анна", "25944");
    MainWindow window(journal);
    EXPECT_TRUE(window.close());
    EXPECT_TRUE(QFileInfo::exists("journal.txt"));
    Journal restored;
    restored.load();
    EXPECT_EQ(restored.get_students().size(), 1u);
    EXPECT_TRUE(QDir::setCurrent(original));
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
