#include <iostream>
#include <unistd.h>
#include "wspolne.hpp"

int main(int argc, char **argv)
{
    int stanowisko = 0;
    if (argc != 2 || !wczytajLiczbe(argv[1], 0, LICZBA_STANOWISK - 1, stanowisko)) {
        std::cerr << "Uzycie: " << argv[0] << " numer_stanowiska\n";
        return EXIT_FAILURE;
    }

    std::cout << "Pracownik " << NAZWY_STANOWISK[stanowisko] << " (PID " << getpid()
              << "): zaczynam prace\n";
    return EXIT_SUCCESS;
}
