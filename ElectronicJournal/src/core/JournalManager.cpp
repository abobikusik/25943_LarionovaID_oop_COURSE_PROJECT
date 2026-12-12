#include "JournalManager.h"

#include <algorithm>
#include <sstream>

namespace journal
{
    // Students control
    const Student &JournalManager::add_student(const std::string &name, const std::string &group)
    {
        students.emplace_back(next_student_id, name, group);
        next_student_id++;
        logger.log("Добавлен", students.back());
        return students.back();
    }
    bool JournalManager::delete_student(int student_id)
    {
        std::vector<Student>::iterator it = std::find_if(
            students.begin(), students.end(),
            [student_id](const Student &s)
            {
                return s.get_id() == student_id;
            });

        if (it == students.end())
        {
            return false;
        }

        logger.log("Удалён", *it);

        students.erase(it);

        // Cascade
        grades.erase(
            std::remove_if(
                grades.begin(), grades.end(),
                [student_id](const Grade &g)
                {
                    return g.get_student_id() == student_id;
                }),
            grades.end());

        return true;
    }
    const Student *JournalManager::find_student(int student_id) const
    {
        for (const Student &student : students)
        {
            if (student.get_id() == student_id)
            {
                return &student;
            }
        }
        return nullptr;
    }
    bool JournalManager::update_student(int student_id, const std::string &new_name, const std::string &new_group)
    {
        for (Student &student : students)
        {
            if (student.get_id() == student_id)
            {
                Student temp(student_id, new_name, new_group);
                student.set_name(temp.get_name());
                student.set_group(temp.get_group());
                logger.log("Обновлён", student);
                return true;
            }
        }
        return false;
    }
    const std::vector<Student> &JournalManager::get_all_students() const
    {
        return students;
    }

    // Subjects control
    const Subject &JournalManager::add_subject(const std::string &name, int hours)
    {
        subjects.emplace_back(next_subject_id, name, hours);
        next_subject_id++;
        logger.log("Добавлен", subjects.back());
        return subjects.back();
    }
    bool JournalManager::delete_subject(int subject_id)
    {
        std::vector<Subject>::iterator it = std::find_if(
            subjects.begin(), subjects.end(),
            [subject_id](const Subject &s)
            {
                return s.get_id() == subject_id;
            });

        if (it == subjects.end())
        {
            return false;
        }

        logger.log("Удалён", *it);

        subjects.erase(it);

        grades.erase(
            std::remove_if(
                grades.begin(), grades.end(),
                [subject_id](const Grade &g)
                {
                    return g.get_subject_id() == subject_id;
                }),
            grades.end());

        return true;
    }
    const Subject *JournalManager::find_subject(int subject_id) const
    {
        for (const Subject &subject : subjects)
        {
            if (subject.get_id() == subject_id)
            {
                return &subject;
            }
        }
        return nullptr;
    }
    bool JournalManager::update_subject(int subject_id, const std::string &new_name, int new_hours)
    {
        for (Subject &subject : subjects)
        {
            if (subject.get_id() == subject_id)
            {
                Subject temp(subject_id, new_name, new_hours);
                subject.set_name(temp.get_name());
                subject.set_hours(temp.get_hours());
                logger.log("Обновлён", subject);
                return true;
            }
        }
        return false;
    }
    const std::vector<Subject> &JournalManager::get_all_subjects() const
    {
        return subjects;
    }

    // Grades control
    const Grade &JournalManager::add_grade(int student_id, int subject_id, double value, const std::string &date)
    {
        const Student *student = find_student(student_id);
        if (student == nullptr)
        {
            throw std::invalid_argument("Student with Id: " + std::to_string(student_id) + " does not exist");
        }

        const Subject *subject = find_subject(subject_id);
        if (subject == nullptr)
        {
            throw std::invalid_argument("Subject with Id: " + std::to_string(subject_id) + " does not exist");
        }

        grades.emplace_back(next_grade_id, student_id, subject_id, value, date);
        const Grade &added_grade = grades.back();
        next_grade_id++;

        std::ostringstream details;
        details << student->get_name() << " — " << subject->get_name()
                << " (балл: " << added_grade.get_value() << ", дата: " << added_grade.get_date() << ")";
        logger.log("Добавлена", added_grade.get_id(), details.str());

        return added_grade;
    }

    bool JournalManager::delete_grade(int grade_id)
    {
        std::vector<Grade>::iterator it = std::find_if(
            grades.begin(), grades.end(),
            [grade_id](const Grade &g)
            {
                return g.get_id() == grade_id;
            });

        if (it == grades.end())
        {
            return false;
        }

        const Student *student = find_student(it->get_student_id());
        const Subject *subject = find_subject(it->get_subject_id());

        std::ostringstream details;
        details << (student ? student->get_name() : "ID " + std::to_string(it->get_student_id()))
                << " — "
                << (subject ? subject->get_name() : "ID " + std::to_string(it->get_subject_id()))
                << " (балл: " << it->get_value() << ", дата: " << it->get_date() << ")";

        logger.log("Удалена", it->get_id(), details.str());
        grades.erase(it);
        return true;
    }
    const std::vector<Grade> &JournalManager::get_all_grades() const
    {
        return grades;
    }
    std::vector<Grade> JournalManager::get_grades_by_student(int student_id) const
    {
        std::vector<Grade> result;

        for (const Grade &grade : grades)
        {
            if (grade.get_student_id() == student_id)
            {
                result.push_back(grade);
            }
        }
        return result;
    }
    std::vector<Grade> JournalManager::get_grades_by_student_and_subject(int student_id, int subject_id) const
    {
        std::vector<Grade> result;

        for (const Grade &grade : grades)
        {
            if (grade.get_student_id() == student_id && grade.get_subject_id() == subject_id)
            {
                result.push_back(grade);
            }
        }
        return result;
    }

    // Grades analytics
    double JournalManager::get_student_avg_grade(int student_id) const
    {
        double total_sum = 0.0;
        int count = 0;

        for (const Grade &grade : grades)
        {
            if (grade.get_student_id() == student_id)
            {
                total_sum += grade.get_value();
                count++;
            }
        }

        return (count > 0) ? (total_sum / count) : 0.0;
    }
    double JournalManager::get_student_subject_avg_grade(int student_id, int subject_id) const
    {
        double total_sum = 0.0;
        int count = 0;

        for (const Grade &grade : grades)
        {
            if (grade.get_student_id() == student_id && grade.get_subject_id() == subject_id)
            {
                total_sum += grade.get_value();
                count++;
            }
        }

        return (count > 0) ? (total_sum / count) : 0.0;
    }
    double JournalManager::get_group_avg_grade(const std::string &group) const
    {
        double total_sum = 0.0;
        int count = 0;

        for (const Student &student : students)
        {
            if (student.get_group() == group)
            {
                for (const Grade &grade : grades)
                {
                    if (grade.get_student_id() == student.get_id())
                    {
                        total_sum += grade.get_value();
                        count++;
                    }
                }
            }
        }
        return (count > 0) ? (total_sum / count) : 0.0;
    }
    std::vector<std::pair<Student, double>> JournalManager::get_students_ranking() const
    {
        std::vector<std::pair<Student, double>> ranking;
        ranking.reserve(students.size());

        for (const Student &student : students)
        {
            ranking.emplace_back(student, get_student_avg_grade(student.get_id()));
        }

        std::sort(
            ranking.begin(), ranking.end(),
            [](const std::pair<Student, double> &a, const std::pair<Student, double> &b)
            {
                return a.second > b.second;
            });

        return ranking;
    }
    double JournalManager::get_overall_avg_grade() const
    {
        if (grades.empty())
        {
            return 0.0;
        }

        double sum = 0.0;
        for (const Grade &grade : grades)
        {
            sum += grade.get_value();
        }

        return sum / static_cast<double>(grades.size());
    }

    // Storage helpers
    int JournalManager::get_next_student_id() const
    {
        return next_student_id;
    }
    int JournalManager::get_next_subject_id() const
    {
        return next_subject_id;
    }
    int JournalManager::get_next_grade_id() const
    {
        return next_grade_id;
    }
    void JournalManager::load_data(
        const std::vector<Student> &new_students,
        const std::vector<Subject> &new_subjects,
        const std::vector<Grade> &new_grades,
        int new_next_student_id,
        int new_next_subject_id,
        int new_next_grade_id)
    {
        students = new_students;
        subjects = new_subjects;
        grades = new_grades;
        next_student_id = new_next_student_id;
        next_subject_id = new_next_subject_id;
        next_grade_id = new_next_grade_id;
    }

    // ACTION HISTORY
    const std::vector<std::string> &JournalManager::get_action_history() const
    {
        return logger.get_history();
    }
    std::string JournalManager::get_last_action() const
    {
        const auto &history = logger.get_history();
        return history.empty() ? "" : history.back();
    }
}