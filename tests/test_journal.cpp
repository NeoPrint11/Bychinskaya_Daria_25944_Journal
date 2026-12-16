#include "Journal.h"
#include <gtest/gtest.h>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

class FileTest : public testing::Test{
    fs::path original;
    fs::path directory;

    protected:
    void SetUp() override {
        original = fs::current_path();
        std::string number = std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        directory = fs::temp_directory_path() / ("journal-test-" + number);
        fs::create_directory(directory);
        fs::current_path(directory);
    }
    void TearDown() override {
        fs::current_path(original);
        fs::remove_all(directory);
    }
};

// Подмена потоков для проверки консольного меню.
class ConsoleInput{
    std::istringstream input;
    std::ostringstream output;
    std::streambuf* old_input;
    std::streambuf* old_output;

    public:
    ConsoleInput(const std::string& text) : input(text) {
        old_input = std::cin.rdbuf(input.rdbuf());
        old_output = std::cout.rdbuf(output.rdbuf());
        std::cin.clear();
    }
    ~ConsoleInput() {
        std::cin.rdbuf(old_input);
        std::cout.rdbuf(old_output);
        std::cin.clear();
    }
    std::string get_output() const {
        return output.str();
    }
};

TEST(Entities, StudentAndSubject) {
    Student student(1, "Иванова Анна", "25944");
    Subject subject(2, "ООП");
    EXPECT_EQ(student.get_id(), 1);
    EXPECT_EQ(student.get_name(), "Иванова Анна");
    EXPECT_EQ(student.get_group(), "25944");
    EXPECT_EQ(subject.get_id(), 2);
    EXPECT_EQ(subject.get_name(), "ООП");
}

TEST(Entities, ChangeGrade) {
    Grade grade(1, 2, 5);
    EXPECT_EQ(grade.get_student_id(), 1);
    EXPECT_EQ(grade.get_subject_id(), 2);
    EXPECT_EQ(grade.get_value(), 5);
    grade.set_value(2);
    EXPECT_EQ(grade.get_value(), 2);
    grade.set_value(1);
    EXPECT_EQ(grade.get_value(), 2);
    grade.set_value(6);
    EXPECT_EQ(grade.get_value(), 2);
}

TEST(JournalTest, AddRecords) {
    Journal journal;
    EXPECT_TRUE(journal.get_students().empty());
    EXPECT_TRUE(journal.get_subjects().empty());
    EXPECT_TRUE(journal.get_grades().empty());
    journal.add_student("Анна", "25944");
    journal.add_student("Иван", "25945");
    journal.add_subject("ООП");
    journal.add_subject("Математика");
    ASSERT_EQ(journal.get_students().size(), 2u);
    EXPECT_EQ(journal.get_students()[1].get_id(), 2);
    EXPECT_EQ(journal.get_students()[1].get_group(), "25945");
    ASSERT_EQ(journal.get_subjects().size(), 2u);
    EXPECT_EQ(journal.get_subjects()[1].get_id(), 2);
    journal.add_subject("ООП");
    EXPECT_EQ(journal.get_subjects().size(), 2u);
}

TEST(JournalTest, GradesAndChangeByNumber) {
    Journal journal;
    journal.add_student("Анна", "25944");
    journal.add_subject("ООП");
    for (int value = 2; value <= 5; value++) journal.add_grade(1, 1, value);
    ASSERT_EQ(journal.get_grades().size(), 4u);
    journal.change_grade(1, 5);
    EXPECT_EQ(journal.get_grades()[0].get_value(), 5);
    journal.change_grade(0, 3);
    journal.change_grade(5, 3);
    journal.change_grade(1, 6);
    EXPECT_EQ(journal.get_grades()[0].get_value(), 5);
    journal.add_grade(99, 1, 5);
    journal.add_grade(1, 99, 5);
    journal.add_grade(1, 1, 1);
    journal.add_grade(1, 1, 6);
    EXPECT_EQ(journal.get_grades().size(), 4u);
}

TEST(JournalTest, RemoveStudentAndHisGrades) {
    Journal journal;
    journal.add_student("Анна", "25944");
    journal.add_student("Иван", "25944");
    journal.add_subject("ООП");
    journal.add_grade(1, 1, 2);
    journal.add_grade(2, 1, 5);
    journal.remove_student(1);
    ASSERT_EQ(journal.get_students().size(), 1u);
    EXPECT_EQ(journal.get_students()[0].get_id(), 2);
    ASSERT_EQ(journal.get_grades().size(), 1u);
    EXPECT_EQ(journal.get_grades()[0].get_student_id(), 2);
    journal.remove_student(99);
    EXPECT_EQ(journal.get_students().size(), 1u);
    journal.add_student("Мария", "25944");
    EXPECT_EQ(journal.get_students()[1].get_id(), 3);
}

TEST(JournalTest, RemoveSubjectAndItsGrades) {
    Journal journal;
    journal.add_student("Анна", "25944");
    journal.add_subject("ООП");
    journal.add_subject("Математика");
    journal.add_grade(1, 1, 2);
    journal.add_grade(1, 2, 5);
    journal.remove_subject(1);
    ASSERT_EQ(journal.get_subjects().size(), 1u);
    EXPECT_EQ(journal.get_subjects()[0].get_id(), 2);
    ASSERT_EQ(journal.get_grades().size(), 1u);
    EXPECT_EQ(journal.get_grades()[0].get_subject_id(), 2);
    journal.remove_subject(99);
    EXPECT_EQ(journal.get_subjects().size(), 1u);
}

TEST(JournalTest, Report) {
    Journal journal;
    EXPECT_EQ(journal.get_report(), "Список студентов пуст.\n");
    journal.add_student("Анна", "25944");
    journal.add_student("Иван", "25945");
    journal.add_subject("ООП");
    journal.add_grade(1, 1, 5);
    journal.add_grade(1, 1, 4);
    journal.add_grade(1, 1, 2);
    std::string report = journal.get_report();
    EXPECT_NE(report.find("1. Анна, группа 25944"), std::string::npos);
    EXPECT_NE(report.find("Оценок: 3, средний балл: 3.67"), std::string::npos);
    EXPECT_NE(report.find("есть неудовлетворительные оценки"), std::string::npos);
    EXPECT_NE(report.find("2. Иван, группа 25945\n  Нет оценок."), std::string::npos);
    journal.change_grade(3, 3);
    EXPECT_EQ(journal.get_report().find("есть неудовлетворительные оценки"), std::string::npos);
}

TEST_F(FileTest, SaveAndLoad) {
    Journal journal;
    journal.add_student("Анна \"А\"", "25944");
    journal.add_subject("ООП");
    journal.add_grade(1, 1, 4);
    ASSERT_TRUE(journal.save());
    Journal restored;
    restored.load();
    ASSERT_EQ(restored.get_students().size(), 1u);
    EXPECT_EQ(restored.get_students()[0].get_name(), "Анна \"А\"");
    ASSERT_EQ(restored.get_subjects().size(), 1u);
    EXPECT_EQ(restored.get_subjects()[0].get_name(), "ООП");
    ASSERT_EQ(restored.get_grades().size(), 1u);
    EXPECT_EQ(restored.get_grades()[0].get_value(), 4);
    EXPECT_EQ(restored.get_report(), journal.get_report());
}

TEST_F(FileTest, MissingFileAndSkippedRecords) {
    Journal journal;
    journal.load();
    EXPECT_TRUE(journal.get_students().empty());
    std::ofstream file("journal.txt");
    file << "\nS 7 \"Анна\" \"25944\"\nD 8 \"ООП\"\nG 7 8 5\n"
         << "S 7 \"Дубль\" \"25944\"\nD 8 \"Дубль\"\n"
         << "S 0 \"Имя\" \"1\"\nS 9 \" \" \"1\"\nD -1 \"Имя\"\n"
         << "D 9 \" \"\nG 7 8 6\nG 99 8 4\nG 7 99 4\nX 1\n";
    file.close();
    journal.load();
    EXPECT_EQ(journal.get_students().size(), 1u);
    EXPECT_EQ(journal.get_subjects().size(), 1u);
    EXPECT_EQ(journal.get_grades().size(), 1u);
    journal.add_student("Иван", "25944");
    journal.add_subject("Математика");
    EXPECT_EQ(journal.get_students()[1].get_id(), 8);
    EXPECT_EQ(journal.get_subjects()[1].get_id(), 9);
}

TEST_F(FileTest, SaveError) {
    fs::create_directory("journal.txt");
    Journal journal;
    EXPECT_FALSE(journal.save());
}

TEST_F(FileTest, ConsoleOperations) {
    Journal journal;
    ConsoleInput console("1\nАнна\n25944\n4\nООП\n7\n1\n1\n5\n2\n5\n8\n9\n1\n2\n10\n3\n1\n6\n1\n0\n");
    journal.run();
    EXPECT_TRUE(journal.get_students().empty());
    EXPECT_TRUE(journal.get_subjects().empty());
    EXPECT_TRUE(journal.get_grades().empty());
    EXPECT_NE(console.get_output().find("средний балл: 2.00"), std::string::npos);
    EXPECT_TRUE(fs::exists("journal.txt"));
}

TEST_F(FileTest, ConsoleEmptyListsAndInput) {
    Journal journal;
    ConsoleInput console("abc\n99\n3\n6\n7\n9\n2\n5\n8\n10\n1\n\nАнна\n \n25944\n0\n");
    journal.run();
    ASSERT_EQ(journal.get_students().size(), 1u);
    EXPECT_EQ(journal.get_students()[0].get_name(), "Анна");
    EXPECT_NE(console.get_output().find("Введите целое число"), std::string::npos);
    EXPECT_NE(console.get_output().find("Строка не должна быть пустой"), std::string::npos);
}

TEST_F(FileTest, ConsoleEndOfInput) {
    Journal journal;
    ConsoleInput console("1\nАнна\n");
    journal.run();
    EXPECT_TRUE(journal.get_students().empty());
    EXPECT_TRUE(fs::exists("journal.txt"));
}
