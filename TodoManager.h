#ifndef TODOMANAGER_H_INCLUDED
#define TODOMANAGER_H_INCLUDED

#include "Task.h"
#include <vector>
#include <map>
#include <string>
#include <functional>
#include <algorithm>


class TodoManager
{
private:
    std::vector<Task> m_tasks;
    std::string m_filename;
    int m_nextId;

    void saveToFile()const;
    void loadFromFile();
    int generateId();

public:
    TodoManager(const std::string& filename = "data/tasks.txt");

    void addTask(const std::string& title, Priority priority = Priority::MEDIUM);
    void addTask(const std::string& title, const std::string& description,
                 Priority priority, const std::chrono::system_clock::time_point& dueDate);

    bool removeTask(int id);
    bool editTask(int id, const std::string& newTitle);
    bool editTask(int id, const std::string& newTitle, const std::string& newDescription);
    bool toggleTask(int id);
    bool setPriority(int id, Priority priority);
    bool setDueDate(int id, const std::chrono::system_clock::time_point& dueDate);


    void displayAll()const;
    void displayPending()const;
    void displayCompleted()const;
    void displayByPriority(Priority priority) const;
    void displayOverdue() const;

    std::vector<Task> search(const std::string& keyword)const;
    std::vector<Task> filter(std::function<bool(const Task&)> predicate) const;

    int getTotalCount()const {return m_tasks.size();}
    int getPendingCount()const;
    int getCompletedCount() const;

    void sortByPriority();
    void sortByDueDate();
    void sortById();

    const std::vector<Task>& getTasks()const {return m_tasks;}
};

#endif // TODOMANAGER_H_INCLUDED
