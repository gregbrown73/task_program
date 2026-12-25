#pragma once

struct Date {
    int month;
    int day;
    int year;
};

struct Task {
    std::string name;
    std::string due_date;
    bool status;
};

std::vector<Task> list;

Date extract_date(std::string& due_date) {
    Date result;
    std::stringstream ss(due_date);
    std::string s_month;
    std::string s_day;
    std::string s_year;

    std::getline(ss, s_month, '/');
    std::getline(ss, s_day, '/');
    std::getline(ss, s_year);

    result.month = std::stoi(s_month);
    result.day = std::stoi(s_day);
    result.year = std::stoi(s_year);

    return result;
}

void sort_tasks() {
    for(int i = 0; i < list.size() - 1; i++) {
        int earliest = i;
        for(int j = i + 1; j < list.size(); j++) {
            if (list[earliest].status != list[j].status) {
                if (list[earliest].status > list[j].status)
                    earliest = j;
            }
            else {
                Date a = extract_date(list[earliest].due_date);
                Date b = extract_date(list[j].due_date);

                if(a.year != b.year) {
                    if(a.year > b.year){
                        earliest = j;
                    }
                }
                else if(a.month != b.month) {
                    if(a.month > b.month) {
                        earliest = j;
                    }
                }
                else if(a.day != b.day) {
                    if(a.day > b.day) {
                        earliest = j;
                    }
                }
            }
        }
        Task temp = list[i];
        list[i] = list[earliest];
        list[earliest] = temp;
    }
}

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
        sort_tasks();
    }
}

void print_tasks() {
    sort_tasks();
    for (Task task : list) {
        std::string status = "";
        if (task.status == 0) {
            status = "Incomplete";
        }
        else {
            status = "Complete";
        }
        printf("%-15s Due:%s  %s\n", task.name.c_str(), task.due_date.c_str(), status.c_str());
    }
}

void add_list(std::string name, std::string due_date) {
    Task task;
    task.name = name;
    task.due_date = due_date;
    task.status = 0;
    list.push_back(task);
}

void remove_list(std::string name) {
    for(int i = 0; i < list.size(); i++) {
        if(list[i].name == name) {
            list.erase(list.begin() + i);
        }
    }
}

void complete_task(std::string name) {
    for(int i = 0; i < list.size(); i++) {
        if(list[i].name == name) {
            list[i].status = 1;
        }
    }
}

void store_tasks() {
    std::ofstream file("tasks.txt");
    for(Task task : list) {
        file << task.name << " " << task.due_date << " " << task.status << "\n";
    }
    file.close();
}

void print_help() {
    printf("Commands:\n");
    printf("add name 01/01/2000\n");
    printf("remove name\n");
    printf("complete name\n");
    printf("list\n");
    printf("save\n");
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
        else if(command == "remove") {
            remove_list(name);
        }
        else if(command == "complete") {
            complete_task(name);
        }
        else if(command == "save") {
            break;
        }  
        else if(command == "help") {
            print_help();
        }
        else {
            print_help();
        }
        printf("\n");
    }
}