#include "Menu.h"

int main() {
    StudentManager manager;
    Menu menu(manager);
    menu.run();
    return 0;
}