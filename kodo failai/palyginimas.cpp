#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "konteineriai.h"
#include "strategijos.h"
#include "timer.h"

#ifdef STRUCT_VERSIJA
using StudentoTipas = studentas;
#else
using StudentoTipas = Studentas;
#endif

struct Laikai {
    double nuskaitymas = 0, dalijimas = 0, rusiavimas = 0, isvedimas = 0;
    double viso() const { return nuskaitymas + dalijimas + rusiavimas + isvedimas; }
};

static bool matuoti(const std::string &failas, Laikai &l) {
    std::vector<StudentoTipas> s, vargsiukai, kietiakiai;

    Timer t;
    if (!skaitytiKonteineri(failas, s)) return false;
    l.nuskaitymas = t.elapsed();

    t.reset();
    dalintiVekS3b(s, vargsiukai, kietiakiai);
    l.dalijimas = t.elapsed();

    t.reset();
    rusiuotiKonteineri(vargsiukai);
    rusiuotiKonteineri(s);
    l.rusiavimas = t.elapsed();

    t.reset();
    rasytiKonteineri(s, "kietiakiai.txt");
    rasytiKonteineri(vargsiukai, "vargsiukai.txt");
    l.isvedimas = t.elapsed();
    return true;
}

int main(int argc, char **argv) {
    const int BANDYMU = 5;
    if (argc < 2) {
        std::cerr << "Naudojimas: " << argv[0] << " failas1.txt [failas2.txt ...]\n";
        return 1;
    }
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "failas;nuskaitymas;dalijimas;rusiavimas;isvedimas;viso\n";
    for (int i = 1; i < argc; i++) {
        Laikai suma;
        for (int b = 0; b < BANDYMU; b++) {
            Laikai l;
            if (!matuoti(argv[i], l)) {
                std::cerr << "Nepavyko atidaryti " << argv[i] << "\n";
                return 1;
            }
            suma.nuskaitymas += l.nuskaitymas;
            suma.dalijimas += l.dalijimas;
            suma.rusiavimas += l.rusiavimas;
            suma.isvedimas += l.isvedimas;
        }
        std::cout << argv[i] << ";" << suma.nuskaitymas / BANDYMU << ";" << suma.dalijimas / BANDYMU
                  << ";" << suma.rusiavimas / BANDYMU << ";" << suma.isvedimas / BANDYMU << ";"
                  << suma.viso() / BANDYMU << "\n";
    }
    return 0;
}
