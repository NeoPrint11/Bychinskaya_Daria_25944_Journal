#include "Journal.h"
#include <fstream>
#include <iomanip>
#include <sstream>

// Читаем целую строку, чтобы ошибочный ввод не ломал меню.
int read_number(const std::string& prompt, int minimum, int maximum) {
    std::string line;
    int number;
    char extra;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            // Конец ввода обрабатывается в run().
            return minimum;
        }
        std::istringstream input(line);
        if (input >> number && !(input >> extra)
            && number >= minimum && number <= maximum) {
            return number;
        }
        std::cout << "Введите целое число от " << minimum << " до " << maximum << "." << std::endl;
    }
}

std::string read_text(const std::string& prompt) {
    std::string text;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, text)) {
            return "";
        }
        if (text.find_first_not_of(" \t\r") != std::string::npos) {
            return text;
        }
        std::cout << "Строка не должна быть пустой." << std::endl;
    }
}

Student::Student(int id, const std::string& name, const std::string& group) {
    this->id = id;
    this->name = name;
    this->group = group;
}
int Student::get_id() const {
    return id;
}
std::string Student::get_name() const {
    return name;
}
std::string Student::get_group() const {
    return group;
}
void Student::print() const {
    std::cout << id << ". " << get_name() << ", группа " << group << std::endl;
}

Subject::Subject(int id, const std::string& name) {
    this->id = id;
    this->name = name;
}
int Subject::get_id() const {
    return id;
}
std::string Subject::get_name() const {
    return name;
}

Grade::Grade(int student_id, int subject_id, int value) {
    this->student_id = student_id;
    this->subject_id = subject_id;
    this->value = value;
}
int Grade::get_student_id() const {
    return student_id;
}
int Grade::get_subject_id() const {
    return subject_id;
}
int Grade::get_value() const {
    return value;
}
void Grade::set_value(int value) {
    if (value >= 2 && value <= 5) {
        this->value = value;
    }
}

// Поиск возвращает индекс в векторе, а -1 означает, что записи нет.
int Journal::find_student(int id) const {
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].get_id() == id) return i;
    }
    return -1;
}

int Journal::find_subject(int id) const {
    for (int i = 0; i < (int)subjects.size(); i++) {
        if (subjects[i].get_id() == id) return i;
    }
    return -1;
}

void Journal::add_student() {
    std::string name = read_text("ФИО: ");
    std::string group = read_text("Группа: ");
    if (!std::cin) return;
    add_student(name, group);
}

void Journal::add_student(const std::string& name, const std::string& group) {
    students.push_back(Student(next_student_id, name, group));
    next_student_id++;
    std::cout << "Студент добавлен." << std::endl;
}

void Journal::show_students() const {
    if (students.empty()) std::cout << "Список студентов пуст." << std::endl;
    for (const Student& student : students) {
        student.print();
    }
}

void Journal::remove_student() {
    show_students();
    if (students.empty()) return;
    int id = read_number("ID студента: ", 1, next_student_id - 1);
    if (!std::cin) return;
    remove_student(id);
}

void Journal::remove_student(int id) {
    int index = find_student(id);
    if (index == -1) {
        std::cout << "Студент не найден." << std::endl;
        return;
    }
    students.erase(students.begin() + index);
    // Вместе со студентом удаляются его оценки.
    for (int i = (int)grades.size() - 1; i >= 0; i--) {
        if (grades[i].get_student_id() == id) grades.erase(grades.begin() + i);
    }
    std::cout << "Студент и его оценки удалены." << std::endl;
}

void Journal::add_subject() {
    std::string name = read_text("Название дисциплины: ");
    if (!std::cin) return;
    add_subject(name);
}

void Journal::add_subject(const std::string& name) {
    for (const Subject& subject : subjects) {
        if (subject.get_name() == name) {
            std::cout << "Такая дисциплина уже есть." << std::endl;
            return;
        }
    }
    subjects.push_back(Subject(next_subject_id, name));
    next_subject_id++;
    std::cout << "Дисциплина добавлена." << std::endl;
}

void Journal::show_subjects() const {
    if (subjects.empty()) std::cout << "Список дисциплин пуст." << std::endl;
    for (const Subject& subject : subjects) {
        std::cout << subject.get_id() << ". " << subject.get_name() << std::endl;
    }
}

void Journal::remove_subject() {
    show_subjects();
    if (subjects.empty()) return;
    int id = read_number("ID дисциплины: ", 1, next_subject_id - 1);
    if (!std::cin) return;
    remove_subject(id);
}

void Journal::remove_subject(int id) {
    int index = find_subject(id);
    if (index == -1) {
        std::cout << "Дисциплина не найдена." << std::endl;
        return;
    }
    subjects.erase(subjects.begin() + index);
    for (int i = (int)grades.size() - 1; i >= 0; i--) {
        if (grades[i].get_subject_id() == id) grades.erase(grades.begin() + i);
    }
    std::cout << "Дисциплина и оценки по ней удалены." << std::endl;
}

void Journal::add_grade() {
    if (students.empty() || subjects.empty()) {
        std::cout << "Сначала добавьте студента и дисциплину." << std::endl;
        return;
    }
    show_students();
    int student_id = read_number("ID студента: ", 1, next_student_id - 1);
    show_subjects();
    int subject_id = read_number("ID дисциплины: ", 1, next_subject_id - 1);
    if (!std::cin) return;
    if (find_student(student_id) == -1 || find_subject(subject_id) == -1) {
        std::cout << "Студент или дисциплина не найдены." << std::endl;
        return;
    }
    int value = read_number("Оценка (2–5): ", 2, 5);
    if (!std::cin) return;
    add_grade(student_id, subject_id, value);
}

void Journal::add_grade(int student_id, int subject_id, int value) {
    if (find_student(student_id) == -1 || find_subject(subject_id) == -1) {
        std::cout << "Студент или дисциплина не найдены." << std::endl;
        return;
    }
    if (value < 2 || value > 5) return;
    grades.push_back(Grade(student_id, subject_id, value));
    std::cout << "Оценка добавлена." << std::endl;
}

void Journal::show_grades() const {
    if (grades.empty()) std::cout << "Оценок пока нет." << std::endl;
    for (int i = 0; i < (int)grades.size(); i++) {
        const Grade& grade = grades[i];
        int student = find_student(grade.get_student_id());
        int subject = find_subject(grade.get_subject_id());
        std::cout << i + 1 << ". " << students[student].get_name()
             << " (" << students[student].get_group() << ") | "
             << subjects[subject].get_name() << " | " << grade.get_value() << std::endl;
    }
}

void Journal::change_grade() {
    show_grades();
    if (grades.empty()) return;
    int number = read_number("Номер записи с оценкой: ", 1, (int)grades.size());
    int value = read_number("Новая оценка (2–5): ", 2, 5);
    if (!std::cin) return;
    change_grade(number, value);
}

void Journal::change_grade(int number, int value) {
    if (number < 1 || number > (int)grades.size()) return;
    grades[number - 1].set_value(value);
    std::cout << "Оценка изменена." << std::endl;
}

void Journal::general_report() const {
    std::cout << get_report();
}

std::string Journal::get_report() const {
    std::ostringstream report;
    if (students.empty()) {
        report << "Список студентов пуст." << std::endl;
        return report.str();
    }
    report << "\nОбщий отчёт об успеваемости" << std::endl;
    for (const Student& student : students) {
        report << student.get_id() << ". " << student.get_name() << ", группа "
             << student.get_group() << std::endl;
        int sum = 0;
        int count = 0;
        bool has_two = false;
        for (const Grade& grade : grades) {
            if (grade.get_student_id() == student.get_id()) {
                sum += grade.get_value();
                count++;
                if (grade.get_value() == 2) has_two = true;
            }
        }
        if (count == 0) report << "  Нет оценок." << std::endl;
        else {
            report << "  Оценок: " << count << ", средний балл: "
                 << std::fixed << std::setprecision(2) << (double)sum / count;
            if (has_two) report << ", есть неудовлетворительные оценки";
            report << std::endl;
        }
    }
    return report.str();
}

bool Journal::save() const {
    std::ofstream file("journal.txt");
    if (!file) {
        std::cout << "Не удалось открыть journal.txt для сохранения." << std::endl;
        return false;
    }
    // quoted сохраняет строки в кавычках, включая пробелы в ФИО.
    for (const Student& student : students) {
        file << "S " << student.get_id() << ' ' << std::quoted(student.get_name())
             << ' ' << std::quoted(student.get_group()) << '\n';
    }
    for (const Subject& subject : subjects) {
        file << "D " << subject.get_id() << ' ' << std::quoted(subject.get_name()) << '\n';
    }
    for (const Grade& grade : grades) {
        file << "G " << grade.get_student_id() << ' ' << grade.get_subject_id()
             << ' ' << grade.get_value() << '\n';
    }
    file.close();
    if (!file) {
        std::cout << "Ошибка записи journal.txt." << std::endl;
        return false;
    }
    std::cout << "Данные сохранены в journal.txt." << std::endl;
    return true;
}

void Journal::load() {
    std::ifstream file("journal.txt");
    if (!file) return; // При первом запуске файла ещё нет.
    std::string line;
    int skipped = 0;
    while (std::getline(file, line)) {
        std::istringstream row(line);
        char type;
        int id, second_id, value;
        std::string name, group;
        if (!(row >> type)) continue;
        if (type == 'S' && row >> id >> std::quoted(name) >> std::quoted(group)) {
            if (id > 0 && id < 1000000 && find_student(id) == -1
                && name.find_first_not_of(" \t\r") != std::string::npos
                && group.find_first_not_of(" \t\r") != std::string::npos) {
                students.push_back(Student(id, name, group));
                if (id >= next_student_id) next_student_id = id + 1;
                continue;
            }
        } else if (type == 'D' && row >> id >> std::quoted(name)) {
            if (id > 0 && id < 1000000 && find_subject(id) == -1
                && name.find_first_not_of(" \t\r") != std::string::npos) {
                subjects.push_back(Subject(id, name));
                if (id >= next_subject_id) next_subject_id = id + 1;
                continue;
            }
        } else if (type == 'G' && row >> id >> second_id >> value) {
            if (find_student(id) != -1 && find_subject(second_id) != -1
                && value >= 2 && value <= 5) {
                grades.push_back(Grade(id, second_id, value));
                continue;
            }
        }
        skipped++;
    }
    if (skipped > 0) std::cout << "Пропущено некорректных строк файла: " << skipped << std::endl;
}

const std::vector<Student>& Journal::get_students() const {
    return students;
}
const std::vector<Subject>& Journal::get_subjects() const {
    return subjects;
}
const std::vector<Grade>& Journal::get_grades() const {
    return grades;
}

void Journal::run() {
    load();
    while (true) {
        std::cout << "\nЭлектронный журнал успеваемости\n"
             << "1. Добавить студента\n2. Список студентов\n3. Удалить студента\n"
             << "4. Добавить дисциплину\n5. Список дисциплин\n6. Удалить дисциплину\n"
             << "7. Добавить оценку\n8. Список оценок\n9. Изменить оценку\n"
             << "10. Общий отчёт\n0. Сохранить и выйти" << std::endl;
        int choice = read_number("Ваш выбор: ", 0, 10);
        if (!std::cin) {
            save();
            return;
        }
        switch (choice) {
            case 1: add_student(); break;
            case 2: show_students(); break;
            case 3: remove_student(); break;
            case 4: add_subject(); break;
            case 5: show_subjects(); break;
            case 6: remove_subject(); break;
            case 7: add_grade(); break;
            case 8: show_grades(); break;
            case 9: change_grade(); break;
            case 10: general_report(); break;
            case 0: if (save()) return; break;
        }
    }
}
