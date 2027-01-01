#include <iostream>
#include <unistd.h>

int main()
{
    std::cout << "Rejestracja (PID " << getpid() << "): biletomat gotowy\n";
    return EXIT_SUCCESS;
}
