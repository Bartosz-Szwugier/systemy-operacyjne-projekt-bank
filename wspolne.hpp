#ifndef WSPOLNE_HPP
#define WSPOLNE_HPP

#include <array>
#include <charconv>
#include <string_view>

constexpr int LICZBA_KASJEROW = 2;
constexpr int LICZBA_KLIENTOW = 5;

enum class Stanowisko : int {
    KASA = 0,
    DKI,
    DKB,
    EKH,
    DKZ,
    LICZBA_STANOWISK
};

constexpr int LICZBA_STANOWISK = static_cast<int>(Stanowisko::LICZBA_STANOWISK);

constexpr std::array<const char *, LICZBA_STANOWISK> NAZWY_STANOWISK = {
    "KASA", "DKI", "DKB", "EKH", "DKZ"
};

inline bool wczytajLiczbe(std::string_view tekst, int min, int max, int &wynik)
{
    if (tekst.empty()) {
        return false;
    }
    int wartosc = 0;
    const char *poczatek = tekst.data();
    const char *koniec = poczatek + tekst.size();
    const auto [wskaznik, blad] = std::from_chars(poczatek, koniec, wartosc);
    if (blad != std::errc{} || wskaznik != koniec || wartosc < min || wartosc > max) {
        return false;
    }
    wynik = wartosc;
    return true;
}

#endif
