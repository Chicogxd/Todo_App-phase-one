#ifndef TASK_H_INCLUDED
#define TASK_H_INCLUDED

#include <string>
#include <chrono>
#include <iomanip>
#include <cctype>
#include <algorithm>
#include <stdexcept>

enum class Priority
{
    LOW,
    MEDIUM,
    HIGH,
    CRITICAL
};

inline std::string priorityToString(Priority p)
{
    switch(p)
    {
        case Priority::LOW:     return "LOW";
        case Priority::MEDIUM:  return "MEDIUM";
        case Priority::HIGH:    return "HIGH";
        case Priority::CRITICAL: return "CRITICAL";
        default:                 return "UNKNOWN";
    }
}

inline Priority stringToPriority(const std::string& s)
{
    std::string upper = s;
    std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);

    if(s == "LOW")
        return Priority::LOW;
    if(s == "MEDIUM")
        return Priority::MEDIUM;
    if(s == "HIGH")
        return Priority::HIGH;
    if(s == "CRITICAL")
        return Priority::CRITICAL;

    return Priority::MEDIUM;
}

class Task
{
private:
    int m_id{};
    std::string m_title {};
    std::string m_description{};
    Priority m_priority;
    bool m_completed{false};


    std::chrono::system_clock::time_point m_createdDate;
    std::chrono::system_clock::time_point m_dueDate;

public:
    Task(int id, const std::string& title, Priority priority = Priority::MEDIUM);
    Task(int id, const std::string& title, const std::string& description,
         Priority priority, const std::chrono::system_clock::time_point& dueDate);

    int getId()const {return m_id;}
    std::string getTitle()const {return m_title;}
    std::string getDescription()const {return m_description;}
    Priority getPriority()const {return m_priority;}
    bool isCompleted()const {return m_completed;}
    auto getCreatedDate() const {return m_createdDate;}
    auto getDueDate()const {return m_dueDate;}


    void setTitle(const std::string& title){m_title = title;}
    void setDescription(const std::string& desc){m_description = desc;}
    void setPriority(Priority p){m_priority = p;}
    void setCompleted(bool completed){m_completed = completed;}
    void setDueDate(const std::chrono::system_clock::time_point& date){m_dueDate = date;}

    void toggleComplete(){m_completed = !m_completed;}

    std::string toString()const;

    std::string toFileString()const;
    static Task fromFileString(const std::string& line);

    static std::string timePointToString(const std::chrono::system_clock::time_point& tp);
    static std::chrono::system_clock::time_point stringToTimePoint(const std::string& s);
};

#endif // TASK_H_INCLUDED
