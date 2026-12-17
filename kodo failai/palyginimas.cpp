#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "konteineriai.h"
#include "strategijos.h"
#include "timer.h"

#ifdef STRUCT_VERSIJA
using StudentoTipas = studentas;
static const char *VERSIJA = "struct";
#else
using StudentoTipas = Studentas;
static const char *VERSIJA = "class";
#endif

#ifndef OPT_LYGIS
#define OPT_LYGIS "?"
#endif

namespace fs = std::filesystem;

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

static void palauktiEnter() {
    std::cout << "\nSpauskite Enter, kad uzdarytumete langa...";
    std::cin.get();
}

int main(int argc, char **argv) {
    const int BANDYMU = 5;
    std::vector<std::string> failai;
    for (int i = 1; i < argc; i++) failai.push_back(argv[i]);
    if (failai.empty()) failai = {"studentai100000.txt", "studentai1000000.txt"};

    for (const auto &f : failai) {
        if (!fs::exists(f)) {
            std::cout << "Nerastas failas " << f << "\nIdekite ji i aplanka: "
                      << fs::current_path().string() << "\n";
            palauktiEnter();
            return 1;
        }
    }

    std::ostringstream rez;
    rez << std::fixed << std::setprecision(4);
    std::cout << VERSIJA << " -O" << OPT_LYGIS << ": matuojama (" << BANDYMU
              << " bandymai kiekvienam failui), palaukite...\n";

    for (const auto &f : failai) {
        Laikai suma;
        for (int b = 0; b < BANDYMU; b++) {
            Laikai l;
            matuoti(f, l);
            suma.nuskaitymas += l.nuskaitymas;
            suma.dalijimas += l.dalijimas;
            suma.rusiavimas += l.rusiavimas;
            suma.isvedimas += l.isvedimas;
        }
        rez << VERSIJA << ";-O" << OPT_LYGIS << ";" << f << ";" << suma.nuskaitymas / BANDYMU << ";"
            << suma.dalijimas / BANDYMU << ";" << suma.rusiavimas / BANDYMU << ";"
            << suma.isvedimas / BANDYMU << ";" << suma.viso() / BANDYMU << "\n";
    }

    fs::path aplankas = fs::absolute(fs::path(argv[0])).parent_path();
    std::string vardas = std::string("studentai_O") + OPT_LYGIS;
    for (const char *pletinys : {".exe", ""}) {
        fs::path p = aplankas / (vardas + pletinys);
        if (fs::exists(p) && fs::is_regular_file(p)) {
            rez << VERSIJA << ";-O" << OPT_LYGIS << ";exe_dydis;" << fs::file_size(p) << " B\n";
            break;
        }
    }

    std::cout << "\nversija;flag;failas;nuskaitymas;dalijimas;rusiavimas;isvedimas;viso\n"
              << rez.str();
    std::ofstream("palyginimo_rezultatai.txt", std::ios::app) << rez.str();
    std::cout << "\nRezultatai prideti i: "
              << fs::absolute("palyginimo_rezultatai.txt").string() << "\n";
    palauktiEnter();
    return 0;
}
