#include "isvestis.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <algorithm>

using namespace std;

void rodytiRezultatus(const vector<Studentas> &s, int pasirinkimas) {
    if (s.empty()) {
        cout << "Duomenu nera - ivesk, sugeneruok arba nuskaityk duomenis.\n";
        return;
    }
    vector<Studentas> rusiavimas = s;
    sort(rusiavimas.begin(), rusiavimas.end(), comparePagalPavarde);
    cout << "\n" << left << setw(16) << "Vardas" << setw(16) << "Pavarde";
    if (pasirinkimas == 1) {
        dabartinisIsvedimoRezimas() = IsvedimoRezimas::Vidurkis;
        cout << "Galutinis (Vid.)";
    } else if (pasirinkimas == 2) {
        dabartinisIsvedimoRezimas() = IsvedimoRezimas::Mediana;
        cout << "Galutinis (Med.)";
    } else {
        dabartinisIsvedimoRezimas() = IsvedimoRezimas::Abu;
        cout << left << setw(18) << "Galutinis (Vid.)" << setw(16) << "Galutinis (Med.)";
    }
    cout << "\n------------------------------------------------------------------\n";
    for (const auto &stud : rusiavimas) {
        cout << stud << "\n";
    }
    dabartinisIsvedimoRezimas() = IsvedimoRezimas::Vidurkis;
}

void irasytiIFaila(const vector<Studentas> &v, const string &pavadinimas) {
    ofstream out(pavadinimas);
    dabartinisIsvedimoRezimas() = IsvedimoRezimas::Vidurkis;
    out << left << setw(20) << "Vardas" << setw(20) << "Pavarde" << "Galutinis (Vid.)\n";
    for (const auto &stud : v) {
        out << stud << "\n";
    }
    out.close();
}
