//Name 1: Jayden Bergstrome
//Student#1: A01434566

//Name 2: Baltaj Bhandal
//Student#2: A01411132

#include <iostream>

#include "SingletonFacade.hpp"

using namespace std;

int main() {
    SingletonFacade& app = SingletonFacade::getInstance();
    app.run();

    return 0;
}
