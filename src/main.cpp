#include <iostream>
#include "system.hpp"
#include "date.hpp"

int main(int argc, char* argv[])
{
    if (argc != 2) return 0;
    System system;
    system.read_csv(argv[1]);
    std::cout << ((Date(2, 11, 1404) < Date(27,1,1404)) ? "yes" : "no");
    system.run();
    return 0;
}
