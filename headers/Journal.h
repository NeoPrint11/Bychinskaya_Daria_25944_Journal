#ifndef JOURNAL_H
#define JOURNAL_H

#include <iostream>
#include <string>
#include <vector>

class Student{
    int id;
    std::string name;
    std::string group;

    public:
    Student(int id, const std::string& name, const std::string& group);
    int get_id() const;
    std::string get_name() const;
    std::string get_group() const;
    void print() const;
};

class Subject{
    int id;
    std::string name;

    public:
    Subject(int id, const std::string& name);
    int get_id() const;
    std::string get_name() const;
};

class Grade{
    int student_id;
    int subject_id;
    int value;

    public:
    Grade(int student_id, int subject_id, int value);
    int get_student_id() const;
    int get_subject_id() const;
    int get_value() const;
    void set_value(int value);
};

class Journal{
    std::vector<Student> students;
    std::vector<Subject> subjects;
    std::vector<Grade> grades;
    int next_student_id = 1;
    int next_subject_id = 1;

    int find_student(int id) const;
    int find_subject(int id) const;
    void add_student();
    void remove_student();
    void show_students() const;
    void add_subject();
    void remove_subject();
    void show_subjects() const;
    void add_grade();
    void change_grade();
    void show_grades() const;
    void general_report() const;

    public:
    void run();
    void add_student(const std::string& name, const std::string& group);
    void remove_student(int id);
    void add_subject(const std::string& name);
    void remove_subject(int id);
    void add_grade(int student_id, int subject_id, int value);
    void change_grade(int number, int value);
    const std::vector<Student>& get_students() const;
    const std::vector<Subject>& get_subjects() const;
    const std::vector<Grade>& get_grades() const;
    std::string get_report() const;
    bool save() const;
    void load();
};

#endif
