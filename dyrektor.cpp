#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "wspolne.hpp"

namespace {

pid_t uruchom(const char *program, const char *argument = nullptr)
{
    pid_t pid = fork();
    if (pid == -1) {
        std::perror("fork");
        return -1;
    }
    if (pid == 0) {
        if (argument != nullptr) {
            execl(program, program, argument, static_cast<char *>(nullptr));
        } else {
            execl(program, program, static_cast<char *>(nullptr));
        }
        std::perror("execl");
        _exit(EXIT_FAILURE);
    }
    return 0;
}

}

int main()
{
    int wynik = EXIT_SUCCESS;

    std::cout << "Dyrektor (PID " << getpid() << "): otwieram bank\n" << std::flush;

    if (uruchom("./rejestracja") == -1) {
        wynik = EXIT_FAILURE;
    }

    for (int stanowisko = 0; stanowisko < LICZBA_STANOWISK; stanowisko++) {
        const int obsada = (stanowisko == static_cast<int>(Stanowisko::KASA)) ? LICZBA_KASJEROW : 1;
        const std::string numer = std::to_string(stanowisko);
        for (int i = 0; i < obsada; i++) {
            if (uruchom("./pracownik", numer.c_str()) == -1) {
                wynik = EXIT_FAILURE;
            }
        }
    }

    for (int id = 1; id <= LICZBA_KLIENTOW; id++) {
        const std::string numer = std::to_string(id);
        if (uruchom("./klient", numer.c_str()) == -1) {
            wynik = EXIT_FAILURE;
        }
    }

    for (;;) {
        int status = 0;
        if (wait(&status) == -1) {
            if (errno == EINTR) {
                continue;
            }
            if (errno != ECHILD) {
                std::perror("wait");
                wynik = EXIT_FAILURE;
            }
            break;
        }
        if (!WIFEXITED(status) || WEXITSTATUS(status) != EXIT_SUCCESS) {
            wynik = EXIT_FAILURE;
        }
    }

    std::cout << "Dyrektor: zamykam bank\n";
    return wynik;
}
