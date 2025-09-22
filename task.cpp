#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <limits>

class Task {
public:
    Task(const std::string& title, const std::string& description) 
        : title(title), description(description), completed(false) {}

    void markCompleted() { completed = true; }
    bool isCompleted() const { return completed; }
    std::string getTitle() const { return title; }
    std::string getDescription() const { return description; }

    void print() const {
        std::cout << "[" << (completed ? "X" : " ") << "] "
                  << title << " - " << description << "\n";
    }

private:
    std::string title;
    std::string description;
    bool completed;
};

class TaskManager {
public:
    void addTask(const Task& task) {
        tasks.push_back(task);
    }

    void markTaskCompleted(int index) {
        if (index >= 0 && index < tasks.size()) {
            tasks[index].markCompleted();
        }
    }

    void printAllTasks() const {
        std::cout << "\n--- Все задачи ---\n";
        for (size_t i = 0; i < tasks.size(); ++i) {
            std::cout << i + 1 << ". ";
            tasks[i].print();
        }
    }

    void saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        for (const auto& task : tasks) {
            file << task.isCompleted() << "\n"
                 << task.getTitle() << "\n"
                 << task.getDescription() << "\n";
        }
    }

    void loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        tasks.clear();
        
        bool completed;
        std::string title;
        std::string description;

        while (file >> completed) {
            file.ignore();
            std::getline(file, title);
            std::getline(file, description);
            
            Task task(title, description);
            if (completed) task.markCompleted();
            tasks.push_back(task);
        }
    }

private:
    std::vector<Task> tasks;
};

void clearInputBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    TaskManager manager;
    int choice;

    do {
        std::cout << "\n=== Менеджер задач ===\n";
        std::cout << "1. Добавить задачу\n";
        std::cout << "2. Показать все задачи\n";
        std::cout << "3. Отметить задачу как выполненную\n";
        std::cout << "4. Сохранить в файл\n";
        std::cout << "5. Загрузить из файла\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите действие: ";
        std::cin >> choice;
        clearInputBuffer();

        switch (choice) {
            case 1: {
                std::string title, description;
                std::cout << "Введите название: ";
                std::getline(std::cin, title);
                std::cout << "Введите описание: ";
                std::getline(std::cin, description);
                
                manager.addTask(Task(title, description));
                break;
            }
            case 2:
                manager.printAllTasks();
                break;
            case 3: {
                int index;
                std::cout << "Введите номер задачи: ";
                std::cin >> index;
                manager.markTaskCompleted(index - 1);
                break;
            }
            case 4:
                manager.saveToFile("tasks.txt");
                std::cout << "Задачи сохранены!\n";
                break;
            case 5:
                manager.loadFromFile("tasks.txt");
                std::cout << "Задачи загружены!\n";
                break;
            case 0:
                std::cout << "Выход...\n";
                break;
            default:
                std::cout << "Неверный выбор!\n";
        }
    } while (choice != 0);

    return 0;
}