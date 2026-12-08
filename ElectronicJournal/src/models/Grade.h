#pragma once

#include <string>

namespace journal
{
    class Grade 
    {
        private:
            int id;
            int student_id;
            int subject_id;

            double value;
            std::string date;

        public:
            Grade(int id=0, int student_id=0, int subject_id=0, double value=0, const std::string& date="");
            ~Grade() = default;

            int get_id() const;
            void set_id(int new_id);

            int get_student_id() const;
            void set_student_id(int new_student_id);

            int get_subject_id() const;
            void set_subject_id(int new_subject_id);

            double get_value() const;
            void set_value(double new_value);            
            
            std::string get_date() const;
            void set_date(const std::string& new_date);

    };
}