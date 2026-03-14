#include "Task.h"
#include <sstream>
#include <ctime>
#include <vector>
#include <stdexcept>

Task::Task(int id, const std::string& title, Priority priority)
    :m_id(id), m_title(title) , m_description(""), m_priority(priority)
    ,m_completed(false) , m_createdDate(std::chrono::system_clock::now())
    ,m_dueDate (m_createdDate + std::chrono::hours(24 * 7))
{

}

Task::Task(int id, const std::string& title, const std::string& description,
           Priority priority, const std::chrono::system_clock::time_point& dueDate)
    :m_id(id), m_title(title), m_description(description), m_priority(priority)
    ,m_completed(false), m_createdDate(std::chrono::system_clock::now())
    ,m_dueDate(dueDate)
{

}

std::string Task::toString()const
{
    std::string status = m_completed ? "[X]" : "[ ]";
    std::string priorityStr;

    switch(m_priority)
    {
        case Priority::LOW:  priorityStr = "LOW";break;
        case Priority::MEDIUM: priorityStr = "MEDIUM"; break;
        case Priority::HIGH:  priorityStr = "HIGH"; break;
        case Priority::CRITICAL: priorityStr = "CRITICAL"; break;

    }

    std::string dueStr = timePointToString(m_dueDate);

    std::ostringstream oss;
    oss << status << " " << priorityStr << " #" << m_id << ": " <<m_title;
    if(!m_description.empty())
    {
        oss << "\n     "<< m_description;
    }

    oss << "\n     Due: "<< dueStr;

    return oss.str();
}


std::string Task::toFileString()const
{
    std::ostringstream oss;
    oss << m_id << "|"
        << m_title << "|"
        << m_description << "|"
        << priorityToString(m_priority) << "|"
        << m_completed << "|"
        << timePointToString(m_createdDate) << "|"
        << timePointToString(m_dueDate);
    return oss.str();
}

Task Task::fromFileString(const std::string& line)
{
    std::istringstream iss(line);
    std::string token;

    std::vector<std::string> tokens;
    while(std::getline(iss, token, '|'))
    {
        tokens.push_back(token);
    }

    if(tokens.size() < 7)
    {
        throw std::runtime_error("Invalid task data");
    }

    int id = std::stoi(tokens[0]);
    std::string title = tokens[1];
    std::string description = tokens[2];
    Priority priority = stringToPriority(tokens[3]);
    bool completed = (tokens[4] == "1");

    auto createdDate = stringToTimePoint(tokens[5]);
    auto dueDate = stringToTimePoint(tokens[6]);


    Task task(id, title, description, priority, dueDate);
    task.m_completed = completed;
    task.m_createdDate = createdDate;

    return task;
}

std::string Task::timePointToString(const std::chrono::system_clock::time_point& tp)
{
    std::time_t tt = std::chrono::system_clock::to_time_t(tp);
    std::tm tm= *std::localtime(&tt);

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d");
    return oss.str();
}

std::chrono::system_clock::time_point Task::stringToTimePoint(const std::string& s)
{
    std::tm tm = {};
    std::istringstream ss(s);
    ss >> std::get_time(&tm, "%Y-%m-%d");

    if(ss.fail())
    {
        return std::chrono::system_clock::now();
    }

    std::time_t tt = std::mktime(&tm);

    return std::chrono::system_clock::from_time_t(tt);
}



