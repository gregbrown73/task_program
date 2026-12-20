#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>

struct Task {
    std::string name;
    std::string due_date;
    bool status;
};

std::vector<Task> list;

void load_tasks() {
    std::ifstream file("tasks.txt");
    std::string line;

    while(std::getline(file, line)) {
        std::stringstream ss(line);
        
        std::string name;
        std::string due_date;
        std::string status;

        ss >> name >> due_date >> status;

        Task task;
        task.name = name;
        task.due_date = due_date;
        task.status = (status == "1");

        list.push_back(task);
    }
}

void print_tasks() {
    for (Task task : list) {
        std::string status = "";
        if (task.status == 0) {
            status = "Incomplete";
        }
        else {
            status = "Complete";
        }
        printf("%s %s %s\n", task.name.c_str(), task.due_date.c_str(), status.c_str());
    }
}

void add_list(std::string name, std::string due_date) {
    Task task;
    task.name = name;
    task.due_date = due_date;
    task.status = 0;
    list.push_back(task);
}

void store_tasks() {
    std::ofstream file("tasks.txt");
    for(Task task : list) {
        file << task.name << " " << task.due_date << " " << task.status << "\n";
    }
    file.close();
}

void commands() {
    std::string line;
    std::string command;
    std::string name;
    std::string due_date;
    std::string status;
    while(true) {
        printf(">");
        std::getline(std::cin, line);
        std::stringstream ss(line);
        ss >> command >> name >> due_date >> status;
            if(command == "add") {
        add_list(name, due_date);
        }
        else if(command == "list") {
            print_tasks();
        }
        else if(command == "quit") {
            break;
        }  
    }
}

int main (){
    load_tasks();
    print_tasks();

    commands();
    store_tasks();

    

    return 0;
}
