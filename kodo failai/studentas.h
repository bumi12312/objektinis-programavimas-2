#ifndef STUDENTAS_H
#define STUDENTAS_H

#include <iostream>
#include <string>
#include <vector>

double vidurkis(const std::vector<double>& nd);
double mediana(const std::vector<double>& nd);

enum class IsvedimoRezimas { Vidurkis = 1, Mediana = 2, Abu = 3 };

inline IsvedimoRezimas& dabartinisIsvedimoRezimas() {
    static IsvedimoRezimas r = IsvedimoRezimas::Vidurkis;
    return r;
}

class Studentas {
private:
    std::string vardas_;
    std::string pavarde_;
    std::vector<double> nd_;
    double egzaminas_;
    double galutinisVid_;
    double galutinisMed_;

    void perskaiciuoti();

    static int gyvuObjektu_;

public:
    static int gyvuObjektuSk() { return gyvuObjektu_; }

    Studentas();
    explicit Studentas(std::istream& is);
    Studentas(std::string vardas, std::string pavarde, std::vector<double> nd, double egzaminas);

    Studentas(const Studentas& other);
    Studentas& operator=(const Studentas& other);
    ~Studentas();

    Studentas(Studentas&& other) noexcept;
    Studentas& operator=(Studentas&& other) noexcept;

    inline const std::string& vardas() const { return vardas_; }
    inline const std::string& pavarde() const { return pavarde_; }
    inline double egzaminas() const { return egzaminas_; }
    inline const std::vector<double>& nd() const { return nd_; }
    inline double galutinisVid() const { return galutinisVid_; }
    inline double galutinisMed() const { return galutinisMed_; }

    double galBalas(double (*skaiciavimoMetodas)(const std::vector<double>&) = mediana) const;

    std::istream& readStudent(std::istream& is);
    void setVardas(const std::string& vardas);
    void setPavarde(const std::string& pavarde);
    void setNd(const std::vector<double>& nd);
    void setEgzaminas(double egzaminas);

    friend std::istream& operator>>(std::istream& is, Studentas& s);
    friend std::ostream& operator<<(std::ostream& os, const Studentas& s);

    bool operator==(const Studentas& other) const;
    bool operator!=(const Studentas& other) const;
    bool operator<(const Studentas& other) const;
};

struct Kategorijos {
    std::vector<Studentas> vargsiukai;
    std::vector<Studentas> kietiakiai;
};

bool compare(const Studentas& a, const Studentas& b);
bool comparePagalPavarde(const Studentas& a, const Studentas& b);
bool comparePagalEgza(const Studentas& a, const Studentas& b);

#endif
