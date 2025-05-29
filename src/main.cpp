#include <iostream>
#include "system.hpp"
#include "date.hpp"

int main(int argc, char* argv[])
{
    if (argc != 2) return 0;
    System system;
    system.read_csv(argv[1]);
    system.run();
    return 0;
}
