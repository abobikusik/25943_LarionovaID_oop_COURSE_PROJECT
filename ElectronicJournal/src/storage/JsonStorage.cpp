#include "JsonStorage.h"

#include <fstream>
#include <stdexcept>
#include <vector>

#include <nlohmann/json.hpp>

namespace journal
{
    void JsonStorage::save(const JournalManager &manager, const std::string &file_path) const
    {
        nlohmann::json root;

        root["next_student_id"] = manager.get_next_student_id();
        root["next_subject_id"] = manager.get_next_subject_id();
        root["next_grade_id"] = manager.get_next_grade_id();

        nlohmann::json students_json = nlohmann::json::array();
        const std::vector<Student> &students = manager.get_all_students();
        for (size_t i = 0; i < students.size(); ++i)
        {
            nlohmann::json item;
            item["id"] = students[i].get_id();
            item["name"] = students[i].get_name();
            item["group"] = students[i].get_group();
            students_json.push_back(item);
        }
        root["students"] = students_json;

        nlohmann::json subjects_json = nlohmann::json::array();
        const std::vector<Subject> &subjects = manager.get_all_subjects();
        for (size_t i = 0; i < subjects.size(); ++i)
        {
            nlohmann::json item;
            item["id"] = subjects[i].get_id();
            item["name"] = subjects[i].get_name();
            item["hours"] = subjects[i].get_hours();
            subjects_json.push_back(item);
        }
        root["subjects"] = subjects_json;

        nlohmann::json grades_json = nlohmann::json::array();
        const std::vector<Grade> &grades = manager.get_all_grades();
        for (size_t i = 0; i < grades.size(); ++i)
        {
            nlohmann::json item;
            item["id"] = grades[i].get_id();
            item["student_id"] = grades[i].get_student_id();
            item["subject_id"] = grades[i].get_subject_id();
            item["value"] = grades[i].get_value();
            item["date"] = grades[i].get_date();
            grades_json.push_back(item);
        }
        root["grades"] = grades_json;

        std::ofstream out_file(file_path);
        if (!out_file.is_open())
        {
            throw std::runtime_error("Cannot open file for writing: " + file_path);
        }

        out_file << root.dump(4);
    }

    void JsonStorage::load(JournalManager &manager, const std::string &file_path) const
    {
        std::ifstream in_file(file_path);
        if (!in_file.is_open())
        {
            throw std::runtime_error("Cannot open file for reading: " + file_path);
        }

        nlohmann::json root;
        try
        {
            in_file >> root;
        }
        catch (const nlohmann::json::parse_error &e)
        {
            throw std::runtime_error("JSON parse error: " + std::string(e.what()));
        }

        int next_student_id = root.value("next_student_id", 1);
        int next_subject_id = root.value("next_subject_id", 1);
        int next_grade_id = root.value("next_grade_id", 1);

        std::vector<Student> loaded_students;
        if (root.contains("students") && root["students"].is_array())
        {
            const nlohmann::json &students_json = root["students"];
            for (size_t i = 0; i < students_json.size(); ++i)
            {
                int id = students_json[i].at("id").get<int>();
                std::string name = students_json[i].at("name").get<std::string>();
                std::string group = students_json[i].at("group").get<std::string>();
                loaded_students.emplace_back(id, name, group);
            }
        }

        std::vector<Subject> loaded_subjects;
        if (root.contains("subjects") && root["subjects"].is_array())
        {
            const nlohmann::json &subjects_json = root["subjects"];
            for (size_t i = 0; i < subjects_json.size(); ++i)
            {
                int id = subjects_json[i].at("id").get<int>();
                std::string name = subjects_json[i].at("name").get<std::string>();
                int hours = subjects_json[i].at("hours").get<int>();
                loaded_subjects.emplace_back(id, name, hours);
            }
        }

        std::vector<Grade> loaded_grades;
        if (root.contains("grades") && root["grades"].is_array())
        {
            const nlohmann::json &grades_json = root["grades"];
            for (size_t i = 0; i < grades_json.size(); ++i)
            {
                int id = grades_json[i].at("id").get<int>();
                int student_id = grades_json[i].at("student_id").get<int>();
                int subject_id = grades_json[i].at("subject_id").get<int>();
                double value = grades_json[i].at("value").get<double>();
                std::string date = grades_json[i].at("date").get<std::string>();
                loaded_grades.emplace_back(id, student_id, subject_id, value, date);
            }
        }

        manager.load_data(
            loaded_students,
            loaded_subjects,
            loaded_grades,
            next_student_id,
            next_subject_id,
            next_grade_id);
    }
}