#include "Menu.h"
#include <cstdlib>
#include <ctime>

int main()
{
    srand(time(nullptr));
    Menu menu;
    menu.run();

    return 0;
}
