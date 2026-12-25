#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>

#include "commands.h"

int main (){
    load_tasks();
    print_tasks();

    commands();
    sort_tasks();
    store_tasks();

    return 0;
}
