/**
 * @file JournalManager.h
 * @brief Header file for the JournalManager class
 */

#pragma once

#include <string>
#include <vector>

#include "ActionLogger.h"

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

        ActionLogger logger; ///< Logs actions on polymorphic Entity objects

    public:
        /**
         * @brief Default constructor
         */
        JournalManager() = default;

        /**
         * @brief Default destuctor
         */
        ~JournalManager() = default;

        // STUDENTS CONTROL
        /**
         * @brief Add a new student to the journal
         * @param name Name of the student
         * @param group Studying group of the student
         * @return const Student& Constant reference to the created Student object
         * @throws std::invalid_argument If the parameters are not valid
         */
        const Student &add_student(const std::string &name, const std::string &group);
        /**
         * @brief Delete a student and all grades by student Id
         * @param student_id Id of the student to delete
         * @return true If the student was found and deleted
         * @return false Otherwise
         */
        bool delete_student(int student_id);
        /**
         * @brief Find a student by Id
         * @param student_id Id of the student to find
         * @return const Student* Pointer to the Student object
         * @return nullptr if the student is not found
         */
        const Student *find_student(int student_id) const;
        /**
         * @brief Update existing student by Id
         * @param student_id Id of the student
         * @param new_name New name of the student
         * @param new_group New group of the student
         * @return true If the student was found and updated
         * @return false Otherwise
         * @throws std::invalid_argument If the parameters are not valid
         */
        bool update_student(int student_id, const std::string &new_name, const std::string &new_group);
        /**
         * @brief Get the all students in the journal
         * @return const std::vector<Student>& Constant reference to the vector of students
         */
        const std::vector<Student> &get_all_students() const;

        // SUBJECTS CONTROL
        /**
         * @brief Add a new subject to the journal
         * @param name Name of the subject
         * @param hours Amount of studying hours
         * @return const Subject& Constant reference to the created Subject object
         * @throws std::invalid_argument If the parameters are not valid
         */
        const Subject &add_subject(const std::string &name, int hours);
        /**
         * @brief Delete a subject and all grades by subject Id
         * @param subject_id Id of the subject to delete
         * @return true If the subject was found and deleted
         * @return false Otherwise
         */
        bool delete_subject(int subject_id);
        /**
         * @brief Find a subject by Id
         * @param subject_id Id of the subject to find
         * @return const Subject* Pointer to the Subject object
         */
        const Subject *find_subject(int subject_id) const;
        /**
         * @brief Update existing subject by Id
         * @param subject_id Id of the subject
         * @param new_name New name of the subject
         * @param new_hours New hours of the subject
         * @return true If the subject was found and updated
         * @return false Otherwise
         * @throws std::invalid_argument If the parameters are not valid
         */
        bool update_subject(int subject_id, const std::string &new_name, int new_hours);
        /**
         * @brief Get the all subjects in the journal
         * @return const std::vector<Subject>& Constant reference to the vector of subjects
         */
        const std::vector<Subject> &get_all_subjects() const;

        // GRADES CONTROL
        /**
         * @brief Add a new grade for a student in a subject
         * @param student_id Id of the student
         * @param subject_id Id of the subject
         * @param value Grade value
         * @param date Date of the grade
         * @return const Grade& Constant reference to the created Grade object
         * @throws std::invalid_argument If the parameters are not valid
         */
        const Grade &add_grade(int student_id, int subject_id, double value, const std::string &date);
        /**
         * @brief Delete a grade by grade Id
         * @param grade_id Id of the grade to delete
         * @return true If the grade was found and deleted
         * @return false Otherwise
         */
        bool delete_grade(int grade_id);
        /**
         * @brief Get the all grades in the journal
         * @return const std::vector<Grade>& Constant reference to the vector of grades
         */
        const std::vector<Grade> &get_all_grades() const;
        /**
         * @brief Get the grades by student Id
         * @param student_id Id of the student
         * @return std::vector<Grade> Vector of Grade objects for the student
         */
        std::vector<Grade> get_grades_by_student(int student_id) const;
        /**
         * @brief Get the grades by student and subject Ids
         * @param student_id Id of the student
         * @param subject_id Id of the subject
         * @return std::vector<Grade> Vector of matching Grade objects
         */
        std::vector<Grade> get_grades_by_student_and_subject(int student_id, int subject_id) const;

        // GRADE ANALYTICS
        /**
         * @brief Get the average grade of a student in all subjects
         * @param student_id Id of the student
         * @return double Average grade value
         * @return double 0.0 if the student has no grades
         */
        double get_student_avg_grade(int student_id) const;
        /**
         * @brief Get the average grade of a student in one subject
         * @param student_id Id of the student
         * @return double Average grade value
         * @return double 0.0 if the student has no grades in this subject
         */
        double get_student_subject_avg_grade(int student_id, int subject_id) const;
        /**
         * @brief Get the average grade of all students in one group
         * @param group Studying group
         * @return double Average grade of the group
         * @return double 0.0 if there are no grades
         */
        double get_group_avg_grade(const std::string &group) const;
        /**
         * @brief Build a ranking list of students sorted by their average grade
         * @return std::vector<std::pair<Student, double>> Vector of all pairs (Student, avg Grade)
         */
        std::vector<std::pair<Student, double>> get_students_ranking() const;
        /**
         * @brief Get the overall average grade of all grades in the journal
         * @return double Average grade value
         * @return double 0.0 if there are no grades in the journal
         */
        double get_overall_avg_grade() const;

        // STORAGE HELPERS
        /**
         * @brief Get the next student Id counter
         * @return int Next student Id
         */
        int get_next_student_id() const;
        /**
         * @brief Get the next subject Id counter
         * @return int Next subject Id
         */
        int get_next_subject_id() const;
        /**
         * @brief Get the next grade Id counter
         * @return int Next grade Id
         */
        int get_next_grade_id() const;

        /**
         * @brief Replaces all current joutnal data with loaded collections and Id counters
         * @param new_students Loaded vector of students
         * @param new_subjects Loaded vector of subjects
         * @param new_grades Loaded vector of grades
         * @param new_next_student_id Loaded next student Id counter
         * @param new_next_subject_id Loaded next subject Id counter
         * @param new_next_grade_id Loaded next grade Id counter
         */
        void load_data(
            const std::vector<Student> &new_students,
            const std::vector<Subject> &new_subjects,
            const std::vector<Grade> &new_grades,
            int new_next_student_id,
            int new_next_subject_id,
            int new_next_grade_id);

        // ACTION HISTORY
        /**
         * @brief Get the full history of logged actions performed on entities
         * @return const std::vector<std::string>& Constant reference to the vector of log entries
         */
        const std::vector<std::string> &get_action_history() const;

        /**
         * @brief Get the most recent logged action entry
         * @return std::string Formatted log string
         * @return Empty string if the history is empty
         */
        std::string get_last_action() const;
    };
}
