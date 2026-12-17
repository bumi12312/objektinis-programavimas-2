#include "testas.h"
#include "konteineriai.h"
#include "timer.h"
#include "rusiavimas.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <list>
#include <string>
#include <sstream>
#include <fstream>
#include <cassert>
#include <type_traits>

using namespace std;

const int DYDZIAI[] = {1000, 10000, 100000, 1000000, 10000000};
const int KIEK_DYDZIU = 5;
const int BANDYMU = 3;

struct Laikai {
    bool pavyko = false;
    double nuskaitymas = 0.0;
    double dalinimas = 0.0;
    double rusiavimas = 0.0;
    double isvedimasKietiakiai = 0.0;
    double isvedimasVargsiukai = 0.0;

    double viso() const {
        return nuskaitymas + dalinimas + rusiavimas + isvedimasKietiakiai + isvedimasVargsiukai;
    }
};

template <typename C>
bool matuotiViena(int n, Laikai &l) {
    string failas = "studentai" + to_string(n) + ".txt";
    C s, vargsiukai, kietiakiai;

    Timer t;
    if (!skaitytiKonteineri(failas, s)) return false;
    l.nuskaitymas = t.elapsed();

    t.reset();
    dalintiKonteineri(s, vargsiukai, kietiakiai);
    l.dalinimas = t.elapsed();
    s.clear();

    t.reset();
    rusiuotiKonteineri(vargsiukai);
    rusiuotiKonteineri(kietiakiai);
    l.rusiavimas = t.elapsed();

    t.reset();
    rasytiKonteineri(kietiakiai, "kietiakiai.txt");
    l.isvedimasKietiakiai = t.elapsed();

    t.reset();
    rasytiKonteineri(vargsiukai, "vargsiukai.txt");
    l.isvedimasVargsiukai = t.elapsed();

    return true;
}
template <typename C>
vector<Laikai> rinktiKonteinerioLaikus(const string &pavadinimas) {
    vector<Laikai> rezultatai(KIEK_DYDZIU);
    cout << "Matuojamas " << pavadinimas << " (" << BANDYMU << " bandymu vidurkis)...\n";
    for (int i = 0; i < KIEK_DYDZIU; i++) {
        int n = DYDZIAI[i];
        Laikai suma;
        bool ok = true;
        for (int b = 0; b < BANDYMU; b++) {
            Laikai l;
            if (!matuotiViena<C>(n, l)) {
                ok = false;
                break;
            }
            suma.nuskaitymas += l.nuskaitymas;
            suma.dalinimas += l.dalinimas;
            suma.rusiavimas += l.rusiavimas;
            suma.isvedimasKietiakiai += l.isvedimasKietiakiai;
            suma.isvedimasVargsiukai += l.isvedimasVargsiukai;
        }
        if (ok) {
            rezultatai[i].pavyko = true;
            rezultatai[i].nuskaitymas = suma.nuskaitymas / BANDYMU;
            rezultatai[i].dalinimas = suma.dalinimas / BANDYMU;
            rezultatai[i].rusiavimas = suma.rusiavimas / BANDYMU;
            rezultatai[i].isvedimasKietiakiai = suma.isvedimasKietiakiai / BANDYMU;
            rezultatai[i].isvedimasVargsiukai = suma.isvedimasVargsiukai / BANDYMU;
        }
    }
    return rezultatai;
}
void spausdintiDetaliaAtaskaita(const string &konteinerioPav, const vector<Laikai> &rez) {
    cout << "  " << konteinerioPav << " SPARTOS ANALIZE (DETALUS LAIKAI)\n";
    cout << fixed << setprecision(5);
    for (int i = 0; i < KIEK_DYDZIU; i++) {
        int n = DYDZIAI[i];
        string failas = "studentai" + to_string(n) + ".txt";
        cout << "\n" << n << " irasu spartos analize (" << konteinerioPav << "):\n";
        if (!rez[i].pavyko) {
            cout << "  Failas " << failas << " nerastas (pirma pasirinkite meniu 5).\n";
            continue;
        }
        cout << "  Failo " << failas << " irasu nuskaitymo laikas: " << rez[i].nuskaitymas << " sekundes.\n";
        cout << "  Failo " << failas << " irasu dalinimo i kietiakius ir vargsiukus laikas: " << rez[i].dalinimas << " sekundes.\n";
        cout << "  Failo " << failas << " irasu rusiavimo laikas: " << rez[i].rusiavimas << " sekundes.\n";
        cout << "  Failo " << failas << " irasu kietiakiu irasymo i faila laikas: " << rez[i].isvedimasKietiakiai << " sekundes.\n";
        cout << "  Failo " << failas << " irasu vargsiuku irasymo i faila laikas: " << rez[i].isvedimasVargsiukai << " sekundes.\n";
        cout << "  Viso testo veikimas uztruko: " << rez[i].viso() << " sekundes.\n";
    }
}
void spausdintiPalyginimoLenteles(const vector<Laikai> &vek, const vector<Laikai> &lst) {
    cout << "  VECTOR IR LIST SPARTOS PALYGINIMAS PAGAL OPERACIJAS\n";
    cout << "  Rusiavimas: " << rusiavimoPavadinimas(dabartinisRusiavimas()) << "\n";
    cout << fixed << setprecision(5);
    for (int i = 0; i < KIEK_DYDZIU; i++) {
        int n = DYDZIAI[i];
        cout << "\n* " << n << " irasu vector ir list spartos palyginimas:\n\n";
        if (!vek[i].pavyko || !lst[i].pavyko) {
            cout << "  Failas studentai" << n << ".txt nerastas (pirma pasirinkite meniu 5).\n";
            continue;
        }

        cout << "+--------------------------------+--------------+--------------+\n";
        cout << "| " << left << setw(30) << "Operacija"
             << " | " << right << setw(12) << "Vector (s)"
             << " | " << right << setw(12) << "List (s)" << " |\n";
        cout << "+--------------------------------+--------------+--------------+\n";

        cout << "| " << left << setw(30) << "Nuskaitymas"
             << " | " << right << setw(12) << vek[i].nuskaitymas
             << " | " << right << setw(12) << lst[i].nuskaitymas << " |\n";

        cout << "| " << left << setw(30) << "Dalinimas"
             << " | " << right << setw(12) << vek[i].dalinimas
             << " | " << right << setw(12) << lst[i].dalinimas << " |\n";

        cout << "| " << left << setw(30) << "Rusiavimas"
             << " | " << right << setw(12) << vek[i].rusiavimas
             << " | " << right << setw(12) << lst[i].rusiavimas << " |\n";

        cout << "| " << left << setw(30) << "Isvedimas (kietiakiai)"
             << " | " << right << setw(12) << vek[i].isvedimasKietiakiai
             << " | " << right << setw(12) << lst[i].isvedimasKietiakiai << " |\n";

        cout << "| " << left << setw(30) << "Isvedimas (vargsiukai)"
             << " | " << right << setw(12) << vek[i].isvedimasVargsiukai
             << " | " << right << setw(12) << lst[i].isvedimasVargsiukai << " |\n";

        cout << "+--------------------------------+--------------+--------------+\n";
        cout << "| " << left << setw(30) << "Viso"
             << " | " << right << setw(12) << vek[i].viso()
             << " | " << right << setw(12) << lst[i].viso() << " |\n";
        cout << "+--------------------------------+--------------+--------------+\n";
    }
}
void testuotiKonteinerius() {
    pasirinktiRusiavima();
    vector<Laikai> vekRez = rinktiKonteinerioLaikus<vector<Studentas>>("std::vector");
    vector<Laikai> listRez = rinktiKonteinerioLaikus<list<Studentas>>("std::list");

    spausdintiDetaliaAtaskaita("std::vector", vekRez);
    spausdintiDetaliaAtaskaita("std::list", listRez);
    spausdintiPalyginimoLenteles(vekRez, listRez);
}

void rankinisSuAdresais() {
    cout << "Kuri konteineri naudoti? 1 - vector, 2 - list: ";
    int k;
    cin >> k;
    cin.ignore();
    if (k == 1) {
        vector<Studentas> s;
        ivestiRankiniuSuAdresais(s);
        cout << "\nstd::vector - galutiniai adresai:\n";
        rodytiSuAdresais(s);
    } else {
        list<Studentas> s;
        ivestiRankiniuSuAdresais(s);
        cout << "\nstd::list - galutiniai adresai:\n";
        rodytiSuAdresais(s);
    }
}

void demonstruotiRuleOfThreeIrIO() {
    const string linija = "+------------------------------------+--------------------------------------------------------------------+";
    const string pilnaLinija = "+---------------------------------------------------------------------------------------------------------+";

    auto eilute = [](const string& veiksmas, const Studentas& s) {
        cout << "| " << left << setw(34) << veiksmas << " | " << s << " |\n";
    };

    cout << "\n" << pilnaLinija << "\n";
    cout << "| " << left << setw(103) << "ABSTRAKCIOS KLASES ZMOGUS, PAVELDEJIMO IR RULE OF THREE DEMONSTRACIJA (v1.5)" << " |\n";
    cout << pilnaLinija << "\n";
    cout << "| " << left << setw(103)
         << (string("1. std::is_abstract<Zmogus>: ") + (std::is_abstract<Zmogus>::value ? "TAIP (objektu kurti negalima)" : "NE") +
             " | std::is_base_of<Zmogus, Studentas>: " + (std::is_base_of<Zmogus, Studentas>::value ? "TAIP" : "NE"))
         << " |\n";
    cout << linija << "\n";
    cout << "| " << left << setw(34) << "Veiksmas / Testuojamas metodas"
         << " | " << left << setw(16) << "Vardas"
         << setw(16) << "Pavarde"
         << setw(18) << "Galutinis (Vid.)"
         << setw(16) << "Galutinis (Med.)" << " |\n";
    cout << linija << "\n";

    dabartinisIsvedimoRezimas() = IsvedimoRezimas::Abu;

    istringstream iss("Jonas Jonaitis 8 9 7 10 6 9");
    Studentas s1;
    iss >> s1;
    eilute("2. operator>> (ivestis is srauto)", s1);

    const Zmogus* zmogausPtr = &s1;
    cout << "| " << left << setw(34) << "3. Polimorfizmas (Zmogus* -> isv)" << " | ";
    zmogausPtr->isvesti(cout);
    cout << " |\n";

    Studentas s2(s1);
    s2.setVardas("Petras");
    eilute("4a. Kopijavimo konstr. s2(s1)", s2);
    eilute("4b. Originalas s1 (nepakites)", s1);

    Studentas s3;
    s3 = s1;
    s3 = s3;
    s3.setPavarde("Kazlauskas");
    eilute("5a. Priskyrimo op. s3 = s1", s3);
    eilute("5b. Originalas s1 (nepakites)", s1);

    int priesBloka = Studentas::gyvuObjektuSk();
    int bloke = 0;
    {
        Studentas laikinas("Laikinas", "Studentas", {10, 10, 9}, 10);
        bloke = Studentas::gyvuObjektuSk();
        eilute("6. Laikinas objektas bloke", laikinas);
    }
    int poBloko = Studentas::gyvuObjektuSk();

    // Virtualus destruktorius: Studentas sunaikinamas per bazines klases rodykle Zmogus*
    Zmogus* zp = new Studentas("Dinaminis", "Studentas", {9, 8}, 7);
    int poNew = Studentas::gyvuObjektuSk();
    delete zp;
    int poDelete = Studentas::gyvuObjektuSk();

    cout << linija << "\n";
    cout << "| " << left << setw(103)
         << ("7. Gyvu Studentas objektu: pries bloka " + to_string(priesBloka) + ", bloke " +
             to_string(bloke) + ", po bloko " + to_string(poBloko) + ".")
         << " |\n";
    cout << "| " << left << setw(103)
         << (poBloko == priesBloka
                 ? "   [OK] Isejus is bloko iskviestas ~Studentas() - objektu skaicius sumazejo."
                 : "   [KLAIDA] Destruktorius neiskviestas!")
         << " |\n";
    cout << "| " << left << setw(103)
         << ("8. Zmogus* zp = new Studentas(...): " + to_string(poNew) + " objektai, po delete zp: " +
             to_string(poDelete) + ".")
         << " |\n";
    cout << "| " << left << setw(103)
         << (poDelete == poNew - 1
                 ? "   [OK] Virtualus ~Zmogus() leido per bazines klases rodykle iskviesti ~Studentas()."
                 : "   [KLAIDA] ~Studentas() neiskviestas per Zmogus*!")
         << " |\n";
    cout << pilnaLinija << "\n";

    dabartinisIsvedimoRezimas() = IsvedimoRezimas::Vidurkis;
    ofstream fout("demo_studentas.txt");
    fout << left << setw(20) << "Vardas" << setw(20) << "Pavarde" << "Galutinis (Vid.)\n";
    fout << s1 << "\n" << s2 << "\n" << s3 << "\n";
    fout.close();

    cout << "\nIrasyta i faila \"demo_studentas.txt\" (per operator<<):\n";
    cout << "+--------------------------------------------------------------------+\n";
    ifstream fin("demo_studentas.txt");
    string failoEil;
    while (getline(fin, failoEil)) {
        cout << "| " << left << setw(66) << failoEil << " |\n";
    }
    cout << "+--------------------------------------------------------------------+\n";
}
