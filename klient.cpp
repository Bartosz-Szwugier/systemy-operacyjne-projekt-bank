#include <climits>
#include <iostream>
#include <unistd.h>
#include "wspolne.hpp"

int main(int argc, char **argv)
{
    int id = 0;
    if (argc != 2 || !wczytajLiczbe(argv[1], 1, INT_MAX, id)) {
        std::cerr << "Uzycie: " << argv[0] << " id_klienta\n";
        return EXIT_FAILURE;
    }

    std::cout << "Klient " << id << " (PID " << getpid() << "): przychodze do banku\n";
    return EXIT_SUCCESS;
}
