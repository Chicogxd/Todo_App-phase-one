#include "TodoManager.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <map>
#include <functional>

namespace Color
{
    const std::string RESET = "\033[0m";
    const std::string RED = "\033[31m";
    const std::string GREEN = "\033[32m";
    const std::string YELLOW = "\033[33m";
    const std::string BLUE= "\033[34m";
    const std::string MAGENTA= "\033[35m";
    const std::string CYAN= "\033[36m";
    const std::string WHITE = "\033[37m";
    const std::string BOLD = "\033[1m";
}

void printHeader()
{
    std::cout << Color::CYAN << Color::BOLD;
    std::cout << "\n========================================\n";
    std::cout << "         SMART COMMAND LINE TODO APP       \n";
    std::cout << "=========================================\n";
    std::cout << Color::RESET;
}

void printHelp()
{
    std::cout << Color::YELLOW << "\nAvailable Commands:\n"<< Color::RESET;
    std::cout << " add <title> [-p priority] [-d description] [-due YYYY-MM-DD]\n";
    std::cout << " list [all|pending|completed|overdue] [-p priority]\n";
    std::cout << " done <id>                                -Mark task as completed\n";
    std::cout << " undo <id>                                -Mark task as pending\n";
    std::cout << " remove <id>                              -Delete a task\n";
    std::cout << " edit <id> <new title>                    -Edit task title\n";
    std::cout << " priority <id> <LOW|MEDIUM|HIGH|CRITICAL>\n";
    std::cout << " due <id> YYYY-MM-DD                      -Set due date\n";
    std::cout << " search <keyword>                         -Search task\n";
    std::cout << " sort [priority|date|id]                  -Sort tasks\n";
    std::cout << " stats                                    -Show statistics\n";
    std::cout << " help                                     -Show this help\n";
    std::cout << " quit                                     -Exit the app\n";
}

Priority getPriorityFromString(const std::string& s)
{
    if (s == "LOW" || s == "low")
        return Priority::LOW;
    if(s == "MEDIUM" || s == "medium")
        return Priority::MEDIUM;
    if(s == "HIGH" || s == "high")
        return Priority::HIGH;
    if(s == "CRITICAL" || s == "critical")
        return Priority::CRITICAL;
    return Priority::MEDIUM;
}

std::chrono::system_clock::time_point getDateFromString(const std::string& s)
{
    return Task::stringToTimePoint(s);
}

void displaySearchResults(const std::vector<Task>& results)
{
    if(results.empty())
    {
        std::cout << Color::YELLOW << "No task found.\n" << Color::RESET;
        return;
    }

    std::cout << Color::GREEN << "\nFound "<< results.size() << " tasks:\n" << Color::RESET;
    for(const auto& task : results)
    {
        std::cout << task.toString() << "\n\n";
    }
}

void showStats(const TodoManager& manager)
{
    std::cout << Color::CYAN << "\n=========== STATISTICS =============\n" << Color::RESET;
    std::cout << "Total tasks: "<< manager.getTotalCount() << "\n";
    std::cout << "Pending: "<< manager.getPendingCount() << "\n";
    std::cout << "Completed: "<< manager.getCompletedCount() << "\n";

    std::cout << Color::YELLOW << "\nBy Priority:\n"<< Color::RESET;
    auto tasks = manager.getTasks();

    int critical = std::count_if(tasks.begin(), tasks.end(),
                                 [](const Task& t)
                                 {
                                     return t.getPriority() == Priority::CRITICAL;
                                 });

    int high = std::count_if(tasks.begin(), tasks.end(),
                                 [](const Task& t)
                                 {
                                     return t.getPriority() == Priority::HIGH;
                                 });
    int medium = std::count_if(tasks.begin(), tasks.end(),
                                 [](const Task& t)
                                 {
                                     return t.getPriority() == Priority::MEDIUM;
                                 });
    int low = std::count_if(tasks.begin(), tasks.end(),
                                 [](const Task& t)
                                 {
                                     return t.getPriority() == Priority::LOW;
                                 });

    std::cout << "   CRITICAL: "<<critical << "\n";
    std::cout << "   HIGH: "<<high << "\n";
    std::cout << "   MEDIUM: "<<medium<< "\n";
    std::cout << "   LOW: "<<low << "\n";

}

int main()
{
    TodoManager manager("data/tasks.txt");
    std::string input;

    printHeader();
    printHelp();

    while (true)
    {
        std::cout << Color::GREEN << "\ntodo> "<< Color::RESET;
        std::getline(std::cin, input);

        if(input.empty())
            continue;

        std::istringstream iss(input);
        std::string command;
        iss >> command;

        if (command == "quit" || command == "exit")
        {
            std::cout << Color::CYAN << "Goodbye!\n" << Color::RESET;
            break;
        }
        else if(command == "add")
        {
            std::string title;
            std::string description = "";
            std::string priorityStr = "MEDIUM";
            std::string dueDateStr = "";


            std::string token;
            std::string titleBuilder;

            while (iss >> token)
            {
                if (token == "-p")
                {
                    iss >> priorityStr;
                }
                else if(token == "-d")
                {
                    iss >> std::ws;
                    std::getline(iss, description);
                    break;
                }
                else if(token == "-due")
                {
                    iss >> dueDateStr;
                }
                else
                {
                    if (!titleBuilder.empty())
                    {
                        titleBuilder += " ";

                    }
                     titleBuilder += token;
                }
            }

            title =titleBuilder;

            if(title.empty())
            {
                std::cout << Color::RED << "Error: Title required\n" << Color::RESET;
                continue;
            }

            Priority priority = getPriorityFromString(priorityStr);

            if(!dueDateStr.empty())
            {
                auto dueDate = getDateFromString(dueDateStr);
                manager.addTask(title, description, priority, dueDate);
            }
            else
            {
              manager.addTask(title, description, priority,
                               std::chrono::system_clock::now() + std::chrono::hours(24*7));
            }
        }
        else if(command == "list")
        {
            std::string type = "all";
            iss >> type;

            if (type == "pending")
            {
                manager.displayPending();
            }
            else if(type == "completed")
            {
                manager.displayCompleted();
            }
            else if(type == "overdue")
            {
                manager.displayOverdue();
            }
            else if(type == "-p")
            {
               std::string priorityStr;
               iss >> priorityStr;
               manager.displayByPriority(getPriorityFromString(priorityStr));
            }
            else
            {
                manager.displayAll();
            }
        }
        else if(command == "done")
        {
            int id;
            iss >> id;
            manager.toggleTask(id);
        }
        else if(command == "undo")
        {
            int id;
            iss >> id;

            manager.toggleTask(id);
        }
        else if(command == "remove")
        {
            int id;
            iss >> id;

            manager.removeTask(id);
        }
        else if(command == "edit")
        {
            int id;
            std::string newTitle;
            iss >> id;
            iss >> std::ws;
            std::getline(iss, newTitle);

            if(!newTitle.empty())
            {
                manager.editTask(id, newTitle);
            }
            else
            {
                std::cout << Color::RED << "Error: New title required\n" << Color::RESET;
            }
        }
        else if(command == "priority")
        {
            int id;
            std::string priorityStr;
            iss >> id >> priorityStr;
            manager.setPriority(id, getPriorityFromString(priorityStr));
        }
        else if(command == "due")
        {
           int id;
           std::string dateStr;
           iss >> id >> dateStr;
           manager.setDueDate(id,getDateFromString(dateStr));
        }
        else if(command == "search")
        {
            std::string keyword;
            iss >> std::ws;
            std::getline(iss, keyword);

            if(!keyword.empty())
            {
                auto results = manager.search(keyword);
                displaySearchResults(results);
            }
        }
        else if(command == "sort")
        {
            std::string criterion;
            iss >> criterion;

            if(criterion == "priority")
            {
                manager.sortByPriority();
                manager.displayAll();
            }
            else if (criterion == "date")
            {
                manager.sortByDueDate();
                manager.displayAll();
            }
            else if (criterion == "id")
            {
                manager.sortById();
                manager.displayAll();
            }
        }
        else if(command == "stats")
        {
            showStats(manager);
        }
        else
        {
            std::cout << Color::RED << "Unknown command. Type 'help' for available commands.\n" << Color::RESET;
        }
    }
    return 0;
}
