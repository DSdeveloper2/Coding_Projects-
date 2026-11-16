#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <fstream>

void saveTasks(const std::vector<std::string>& tasks, 
               const std::vector<bool>& completed) {
    
    std::ofstream file ("tasks.txt");

    if (!file.is_open()) {
        std::cout << "Error: Could not save tasks!\n";
        return;
    }

    for (int i = 0; i < static_cast<int>(tasks.size()); i++) {
        file << completed[i] << " " << tasks[i] << "\n";
    }

    file.close();
}
void loadTasks(std::vector<std::string>& tasks,
               std::vector<bool>& completed) {
    
    std::ifstream file("tasks.txt");
    bool status;
    std::string task;
    
    while (file >> status) {
        std::getline(file >> std::ws, task);
        
        tasks.push_back(task);
        completed.push_back(false);
    }

    file.close();
}
int main() {
    std::vector<std::string> tasks;
    std::vector<bool> completed;
    
    loadTasks(tasks, completed);

    int choice = 0;
    while (choice!= 4) {
        std::cout << "1. Add a task\n";
        std::cout << "2. View tasks\n";
        std::cout << "3. Complete a task\n";
        std::cout << "4. Exit\n";
        std::cout << "Choose an option: ";
    
    if (!(std::cin >> choice)) {
        std::cout << "Invalid Input! Please enter a number.\n";

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        continue;
    }
    switch (choice) {
        case 1: {
            std::string newTask;
            
            std::cout << "Enter you task";
            std::cin >> std::ws;
            std::getline(std::cin, newTask);

            tasks.push_back(newTask);
            completed.push_back(false);

            saveTasks(tasks, completed);

            std::cout << "Task added succesfully!\n";
            break;
        }      
        case 2: 
            std::cout << "\n======== Your Tasks ========\n";

            if (tasks.empty()) {
                std::cout << "No tasks added yet!\n";
            }
            else {
                for (int i = 0; i < tasks.size(); i++) {
                    std::cout << (completed[i] ? "[x] " : "[ ]");
                    std::cout << i + 1 << ". " << tasks[i] << "\n";
            }

        }
            break;

        case 3: {
            int taskNumber;
        
            if (tasks.empty()) {
                std::cout << "No tasks to complete!\n";
                break;
            }
        
            std::cout << "Enter task number to complete: ";
            
if (!(std::cin >> taskNumber)) {
        std::cout << "Invalid input! Enter a number.\n";

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        break;
    }

    if (taskNumber >= 1 &&
        taskNumber <= static_cast<int>(tasks.size())) {

        completed[taskNumber - 1] = true;
        saveTasks(tasks, completed);
        std::cout << "Task completed successfully!\n";
    }
    else {
        std::cout << "Invalid task number!\n";
    }

    break;
}
    case 4:
        std::cout << "Goodbye!\n";
        break;
            
        default:
            std::cout << "Invalid option!\n";
        }
    } // End of while loop

    return 0;
} // End of main