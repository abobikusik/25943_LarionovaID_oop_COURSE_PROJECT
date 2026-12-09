/**
 * @file JournalManager.h
 * @brief Header file for the JournalManager class
 */

#pragma once

#include <string>
#include <vector>

#include <models/Grade.h>
#include <models/Student.h>
#include <models/Subject.h>

namespace journal
{
    /**
     * @class JournalManager
     * @brief Facade class that manages students, subjects and their grades
     *
     * Provides methods for adding, deleting, finding and analyzing journal data
     */
    class JournalManager
    {
    private:
        std::vector<Student> students; ///< List of all students
        std::vector<Subject> subjects; ///< List of all subjects
        std::vector<Grade> grades;     ///< List of all grades

        int next_student_id = 1; ///< Next Unique Id for a new student
        int next_subject_id = 1; ///< Next Unique Id for a new subject
        int next_grade_id = 1;   ///< Next Unique Id for a new grade

    public:
        /**
         * @brief Default constructor
         */
        JournalManager() = default;

        /**
         * @brief Default destuctor
         */
        ~JournalManager() = default;

        // Students control
        const Student &add_student(const std::string &name, const std::string group);
        bool delete_student(int student_id);
        const Student *find_student(int student_id) const;
        const std::vector<Student> &get_all_students() const;

        // Subjects control
        const Subject &add_subject(const std::string &name, int hours);
        bool delete_subject(int subject_id);
        const Subject *find_subject(int subject_id) const;
        const std::vector<Subject> &get_all_subjects() const;

        // Grades control
        const Grade &add_grade(int student_id, int subject_id, double value, const std::string &date);
        bool delete_grade(int grade_id);
        const std::vector<Grade> &get_all_grades() const;
        std::vector<Grade> get_grades_by_student(int student_id) const;
        std::vector<Grade> get_grades_by_student_and_subject(int student_id, int subject_id) const;

        // Grade analytics
        double get_student_avg_grade(int student_id) const;
        double get_student_subject_avg_grade(int student_id, int subject_id) const;
        double get_group_avg_grade(const std::string &group) const;
        std::vector<std::pair<Student, double>> get_students_ranking() const;

        // Storage helpers
        int get_next_student_id() const;
        int get_next_subject_id() const;
        int get_next_grade_id() const;

        void load_data(
            const std::vector<Student> &new_students,
            const std::vector<Subject> &new_subjects,
            const std::vector<Grade> &new_grades,
            int new_next_student_id,
            int new_next_subject_id,
            int new_next_grade_id);
    };
}
