#include "ivestis.h"
#include "timer.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cstdint>
#include <filesystem>
#include <algorithm>
#include <utility>

using namespace std;

void ivestiRankiniu(vector<Studentas> &s) {
    int studSk;
    cout << "Studentu skaicius: ";
    cin >> studSk;
    cin.ignore();
    for (int i = 0; i < studSk; i++) {
        string vardas, pavarde;
        vector<double> nd;
        double egz;
        cout << "\n" << (i + 1) << "-as studentas\n";
        cout << "Vardas: ";
        cin >> vardas;
        cout << "Pavarde: ";
        cin >> pavarde;
        cin.ignore();
        cout << "Namu darbu balai (palikti tuscia, kad baigti):\n";
        while (true) {
            string eilute;
            getline(cin, eilute);
            if (eilute.empty()) break;
            nd.push_back(stod(eilute));
        }
        cout << "Egzamino rezultatas: ";
        cin >> egz;
        cin.ignore();
        s.emplace_back(std::move(vardas), std::move(pavarde), std::move(nd), egz);
    }
}

bool nuskaitytiFaila(const string &failoPav, vector<Studentas> &s) {
    ifstream failas(failoPav);
    if (!failas.is_open()) return false;
    string eilute;
    getline(failas, eilute);
    while (getline(failas, eilute)) {
        if (eilute.empty()) continue;
        istringstream iss(eilute);
        Studentas stud;
        if (stud.readStudent(iss)) {
            s.push_back(std::move(stud));
        }
    }
    failas.close();
    return true;
}

void nuskaitytiIsFailo(vector<Studentas> &s) {
    vector<pair<uintmax_t, string>> rasti;
    for (const auto &e : filesystem::directory_iterator(".")) {
        if (!e.is_regular_file()) continue;
        string pav = e.path().filename().string();
        if (pav.rfind("studentai", 0) == 0 && e.path().extension() == ".txt")
            rasti.push_back({e.file_size(), pav});
    }
    sort(rasti.begin(), rasti.end());

    string failoPav;
    if (!rasti.empty()) {
        cout << "Rasti failai:\n";
        for (size_t i = 0; i < rasti.size(); i++)
            cout << "  " << (i + 1) << " - " << rasti[i].second << "\n";
        cout << "  0 - Ivesti kita pavadinima\n";
        cout << "Pasirinkimas: ";
        size_t p;
        cin >> p;
        cin.ignore();
        if (p >= 1 && p <= rasti.size()) failoPav = rasti[p - 1].second;
    }
    if (failoPav.empty()) {
        cout << "Iveskite failo pavadinima: ";
        cin >> failoPav;
        cin.ignore();
    }
    Timer t;
    if (!nuskaitytiFaila(failoPav, s)) {
        cout << "Nepavyko atidaryti failo\n";
        return;
    }
    cout << "Duomenys is failo " << failoPav << " nuskaityti (" << s.size()
         << " studentu) per " << t.elapsed() << " s.\n";
}

void generuotiAtsitiktinai(vector<Studentas> &s) {
    int studSk;
    cout << "Studentu skaicius: ";
    cin >> studSk;
    cin.ignore();
    for (int i = 0; i < studSk; i++) {
        string vardas, pavarde;
        vector<double> nd;
        cout << "\n" << (i + 1) << "-as studentas\n";
        cout << "Vardas: ";
        cin >> vardas;
        cout << "Pavarde: ";
        cin >> pavarde;
        cin.ignore();
        int nDarbu = rand() % 5 + 3;
        for (int j = 0; j < nDarbu; j++) {
            nd.push_back(rand() % 10 + 1);
        }
        double egz = rand() % 10 + 1;
        cout << "Sugeneruoti namu darbu balai: ";
        for (double balas : nd) cout << balas << " ";
        cout << "\nSugeneruotas egzamino balas: " << egz << "\n";
        s.emplace_back(std::move(vardas), std::move(pavarde), std::move(nd), egz);
    }
}
