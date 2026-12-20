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

void load_tasks(std::vector<Task>& list) {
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

void print_tasks(std::vector<Task>& list) {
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

void add_list(std::vector<Task>& list, std::string name, std::string due_date) {
    Task task;
    task.name = name;
    task.due_date = due_date;
    task.status = 0;
    list.push_back(task);
}

void store_tasks(std::vector<Task>& list) {
    std::ofstream file("tasks.txt");
    for(Task task : list) {
        file << task.name << " " << task.due_date << " " << task.status << "\n";
    }
    file.close();
}

int main (){
    std::vector<Task> list;

    load_tasks(list);
    print_tasks(list);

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
            add_list(list, name, due_date);
        }
        else if(command == "list") {
            print_tasks(list);
        }
        else if(command == "quit") {
            break;
        }
        
            
    }

    store_tasks(list);

    

    return 0;
}
