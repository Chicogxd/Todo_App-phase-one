#include "TodoManager.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <iterator>

TodoManager::TodoManager(const std::string& filename)
    :m_tasks()
    ,m_filename(filename)
    ,m_nextId(1)
{
    loadFromFile();
}

void TodoManager::loadFromFile()
{
    std::ifstream file(m_filename);
    if(!file.is_open())
    {
        return;
    }

    std::string line;
    while(std::getline(file, line))
    {
        if(line.empty())
            continue;

        try
        {
            Task task = Task::fromFileString(line);
            m_tasks.push_back(task);
            if(task.getId() >= m_nextId)
            {
                m_nextId = task.getId() + 1;
            }
        }
        catch (const std::exception& e)
        {
          std::cerr << "Error loading task: "<< e.what() << std::endl;
        }
    }
    file.close();
}

void TodoManager::saveToFile()const
{
    std::ofstream file(m_filename);
    if(!file.is_open())
    {
        std::cerr << "Error: Could not save to file "<< m_filename << std::endl;
        return;
    }
    for (const auto& task : m_tasks)
    {
        file << task.toFileString() << "\n";
    }
    file.close();
}

int TodoManager::generateId()
{
    return m_nextId++;
}

void TodoManager::addTask(const std::string& title, Priority priority)
{
    Task task(generateId(), title, priority);
    m_tasks.push_back(task);
    saveToFile();
    std::cout << "Task added successfully! (ID: " << task.getId() << ")\n";
}

void TodoManager::addTask(const std::string& title, const std::string& description,
                          Priority priority, const std::chrono::system_clock::time_point& dueDate)
{
    Task task(generateId(), title, description, priority, dueDate);
    m_tasks.push_back(task);
    saveToFile();
    std::cout << "Task added successfully! (ID: "<< task.getId() << ")\n";
}

bool TodoManager::removeTask(int id)
{
    auto it = std::find_if(m_tasks.begin(), m_tasks.end(),
                           [id](const Task& t) {return t.getId() == id;});

    if(it != m_tasks.end())
    {
        m_tasks.erase(it);
        saveToFile();
        std::cout << "Task "<< id << " removed.\n";
        return true;
    }

    std::cout << "Task not found.\n";
    return false;
}

bool TodoManager::editTask(int id, const std::string& newTitle)
{
    for(auto& task : m_tasks)
    {
        if(task.getId() == id)
        {
            task.setTitle(newTitle);
            saveToFile();
            std::cout << "Task "<< id << " updated.\n";
            return true;
        }
    }

    std::cout << "Task not found.\n";
    return false;
}

bool TodoManager::editTask(int id, const std::string& newTitle, const std::string& newDescription)
{
    for(auto& task: m_tasks)
    {
        if(task.getId() == id)
        {
            task.setTitle(newTitle);
            task.setDescription(newDescription);
            saveToFile();
            std::cout << "Task "<< id << " updated.\n";
            return true;
        }
    }

    std::cout << "Task not found.\n";
    return false;
}

bool TodoManager::toggleTask(int id)
{
    for (auto& task : m_tasks)
    {
        if(task.getId() == id)
        {
            task.toggleComplete();
            saveToFile();
            std::cout << "Task "<< id << " toggled.\n";
            return true;
        }
    }

    std::cout << "Task not found.\n";
    return false;
}

bool TodoManager::setPriority(int id, Priority priority)
{
    for(auto& task : m_tasks)
    {
        if(task.getId() == id)
        {
            task.setPriority(priority);
            saveToFile();
            std::cout << "Priority updated for task "<< id << ".\n";
            return true;
        }
    }

    std::cout << "Task not found.\n";
    return false;
}

bool TodoManager::setDueDate(int id, const std::chrono::system_clock::time_point& dueDate)
{
    for(auto& task : m_tasks)
    {
        if(task.getId() == id)
        {
            task.setDueDate(dueDate);
            saveToFile();
            std::cout << "Due date updated for task "<< id << ".\n";
            return true;
        }
    }

    std::cout << "Task not found.\n";
    return false;
}

void TodoManager::displayAll()const
{
    if(m_tasks.empty())
    {
        std::cout << "No tasks availability.\n";
        return;
    }

    std::cout << "\n===== ALL TASKS ======\n";
    for (const auto& task : m_tasks)
    {
        std::cout << task.toString() << "\n\n";
    }
}

void TodoManager::displayPending()const
{
    auto pending = filter([](const Task& t) {return !t.isCompleted();});

    if(pending.empty())
    {
        std::cout << "No pending tasks.\n";
        return;
    }

    std::cout << "\n===== PENDING TASKS =====\n";
    for (const auto& task : pending)
    {
        std::cout << task.toString() << "\n\n";
    }
}

void TodoManager::displayCompleted()const
{
    auto completed = filter([](const Task& t) {return t.isCompleted();});

    if(completed.empty())
    {
        std::cout << "No completed task.\n";
        return;
    }

    std::cout << "\n======= COMPLETED TASKS ========\n";
    for (const auto& task : completed)
    {
        std::cout << task.toString() << "\n\n";
    }
}

void TodoManager::displayByPriority(Priority priority)const
{
    auto tasks = filter([priority](const Task& t){return t.getPriority() == priority;});

    if(tasks.empty())
    {
        std::cout << "No tasks with priority "<< priorityToString(priority) << ".\n";
        return;
    }

    std::cout << "\n========= "<< priorityToString(priority) << " PRIORITY TASKS =======\n";
    for (const auto& task : tasks)
    {
        std::cout << task.toString() << "\n\n";
    }
}

void TodoManager::displayOverdue()const
{
    auto now = std::chrono::system_clock::now();
    auto overdue = filter([now](const Task& t)
                          {
                              return !t.isCompleted() && t.getDueDate() < now;
                          });

    if (overdue.empty())
    {
        std::cout << "No overdue tasks.\n";
        return;
    }

    std::cout << "\n====== OVERDUE TASKS ========\n";
    for (const auto& task : overdue)
    {
        std::cout << task.toString() << "\n\n";
    }
}

std::vector<Task> TodoManager::search(const std::string& keyword) const
{
    std::vector<Task> results;

    std::string lowerKeyword = keyword;
    std::transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(), ::tolower);

    for(const auto& task: m_tasks)
    {
        std::string title = task.getTitle();
        std::transform(title.begin(), title.end(), title.begin(), ::tolower);

        std::string desc = task.getDescription();
        std::transform(desc.begin(), desc.end(), desc.begin(), ::tolower);

        if(title.find(lowerKeyword) != std::string::npos || desc.find(lowerKeyword) != std::string::npos )
        {
            results.push_back(task);
        }
    }

    return results;
}

std::vector<Task> TodoManager::filter(std::function<bool(const Task&)> predicate)const
{
    std::vector<Task> result;
    std::copy_if(m_tasks.begin(), m_tasks.end(), std::back_inserter(result), predicate);
    return result;
}

int TodoManager::getPendingCount()const
{
    return std::count_if(m_tasks.begin(), m_tasks.end(),
                         [](const Task& t){return !t.isCompleted();});
}

int TodoManager::getCompletedCount()const
{
    return std::count_if(m_tasks.begin(), m_tasks.end(),
                         [](const Task& t){return t.isCompleted();});
}

void TodoManager::sortByPriority()
{
    std::sort(m_tasks.begin(), m_tasks.end(),
              [](const Task& a, const Task& b)
              {
                  return static_cast<int>(a.getPriority())> static_cast<int>(b.getPriority());
              });
    std::cout << "Task sorted by priority.\n";
}

void TodoManager::sortByDueDate()
{
    std::sort(m_tasks.begin(), m_tasks.end(),
              [](const Task& a, const Task& b)
              {
                  return a.getDueDate() < b.getDueDate();
              });
    std::cout << "Tasks sorted by due date.\n";
}

void TodoManager::sortById()
{
    std::sort(m_tasks.begin(), m_tasks.end(),
              [](const Task& a, const Task& b)
              {
                  return a.getId() < b.getId();
              });
    std::cout << "Tasks sorted by ID.\n";
}
