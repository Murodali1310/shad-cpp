#pragma once

#include "student.h"
#include "university.h"

#include <map>
#include <unordered_map>
#include <string>
#include <vector>
#include <algorithm>
#include <ranges>

inline bool operator<(StudentName nm1, StudentName nm2) {
    return nm1.surname == nm2.surname ? nm1.name < nm2.name : nm1.surname < nm2.surname;
}

std::map<std::string, std::vector<StudentName>> GetStudents(
    const std::vector<UniversityInfo>& universities_info,
    std::vector<StudentInfo>&& students_info) {

    std::ranges::sort(students_info.begin(), students_info.end(),
                      [](const StudentInfo& st1, const StudentInfo& st2) {
                          if (st1.score != st2.score) {
                              return st1.score > st2.score;
                          }

                          if (st1.birth_date != st2.birth_date) {
                              return st1.birth_date < st2.birth_date;
                          }

                          return st1.name < st2.name;
                      });

    std::map<std::string, std::vector<StudentName>> res;
    for (const auto& u : universities_info) {
        res.emplace(u.name, std::vector<StudentName>{});
    }

    std::unordered_map<std::string, int> id_univer;
    id_univer.reserve(universities_info.size());
    for (int i = 0; i < static_cast<int>(universities_info.size()); ++i) {
        id_univer[universities_info[i].name] = i;
    }

    std::vector<int> un_cap;
    un_cap.reserve(universities_info.size());
    for (int i = 0; i < static_cast<int>(universities_info.size()); ++i) {
        un_cap.push_back(universities_info[i].capacity);
    }

    for (const auto& stud : students_info) {
        for (const auto& universitie : stud.university_preference) {
            auto it = id_univer.find(universitie);
            if (it == id_univer.end()) {
                continue;
            }

            auto id = it->second;

            if (un_cap[id] > 0) {
                --un_cap[id];
                res[universities_info[id].name].push_back(stud.name);
                break;
            }
        }
    }
    for (auto& [_, vec] : res) {
        std::ranges::sort(vec, operator<);
    }
    return res;
}
