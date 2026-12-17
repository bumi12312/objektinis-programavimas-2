#include "studentas.h"
#include <algorithm>
#include <numeric>
#include <utility>

double vidurkis(const std::vector<double>& nd) {
    if (nd.empty()) return 0.0;
    double suma = std::accumulate(nd.begin(), nd.end(), 0.0);
    return suma / nd.size();
}

double mediana(const std::vector<double>& nd) {
    if (nd.empty()) return 0.0;
    std::vector<double> v = nd;
    std::sort(v.begin(), v.end());
    size_t n = v.size();
    if (n % 2 == 1) {
        return v[n / 2];
    }
    return (v[n / 2 - 1] + v[n / 2]) / 2.0;
}

Studentas::Studentas()
    : egzaminas_(0.0), galutinisVid_(0.0), galutinisMed_(0.0) {}

Studentas::Studentas(std::istream& is)
    : egzaminas_(0.0), galutinisVid_(0.0), galutinisMed_(0.0) {
    readStudent(is);
}

Studentas::Studentas(std::string vardas, std::string pavarde, std::vector<double> nd, double egzaminas)
    : vardas_(std::move(vardas)),
      pavarde_(std::move(pavarde)),
      nd_(std::move(nd)),
      egzaminas_(egzaminas),
      galutinisVid_(0.0),
      galutinisMed_(0.0) {
    perskaiciuoti();
}

Studentas::Studentas(const Studentas& other)
    : vardas_(other.vardas_),
      pavarde_(other.pavarde_),
      nd_(other.nd_),
      egzaminas_(other.egzaminas_),
      galutinisVid_(other.galutinisVid_),
      galutinisMed_(other.galutinisMed_) {}

Studentas& Studentas::operator=(const Studentas& other) {
    if (this != &other) {
        vardas_ = other.vardas_;
        pavarde_ = other.pavarde_;
        nd_ = other.nd_;
        egzaminas_ = other.egzaminas_;
        galutinisVid_ = other.galutinisVid_;
        galutinisMed_ = other.galutinisMed_;
    }
    return *this;
}

Studentas::Studentas(Studentas&& other) noexcept
    : vardas_(std::move(other.vardas_)),
      pavarde_(std::move(other.pavarde_)),
      nd_(std::move(other.nd_)),
      egzaminas_(other.egzaminas_),
      galutinisVid_(other.galutinisVid_),
      galutinisMed_(other.galutinisMed_) {
    other.egzaminas_ = 0.0;
    other.galutinisVid_ = 0.0;
    other.galutinisMed_ = 0.0;
}

Studentas& Studentas::operator=(Studentas&& other) noexcept {
    if (this != &other) {
        vardas_ = std::move(other.vardas_);
        pavarde_ = std::move(other.pavarde_);
        nd_ = std::move(other.nd_);
        egzaminas_ = other.egzaminas_;
        galutinisVid_ = other.galutinisVid_;
        galutinisMed_ = other.galutinisMed_;
        other.egzaminas_ = 0.0;
        other.galutinisVid_ = 0.0;
        other.galutinisMed_ = 0.0;
    }
    return *this;
}

Studentas::~Studentas() {
    nd_.clear();
}

void Studentas::perskaiciuoti() {
    galutinisVid_ = 0.4 * vidurkis(nd_) + 0.6 * egzaminas_;
    galutinisMed_ = 0.4 * mediana(nd_) + 0.6 * egzaminas_;
}

double Studentas::galBalas(double (*skaiciavimoMetodas)(const std::vector<double>&)) const {
    return 0.4 * skaiciavimoMetodas(nd_) + 0.6 * egzaminas_;
}

std::istream& Studentas::readStudent(std::istream& is) {
    nd_.clear();
    egzaminas_ = 0.0;
    galutinisVid_ = 0.0;
    galutinisMed_ = 0.0;

    if (!(is >> vardas_ >> pavarde_)) {
        return is;
    }

    double balas;
    while (is >> balas) {
        nd_.push_back(balas);
    }

    if (!nd_.empty()) {
        egzaminas_ = nd_.back();
        nd_.pop_back();
    }

    if (is.eof()) {
        is.clear();
    }

    perskaiciuoti();
    return is;
}

void Studentas::setVardas(const std::string& vardas) {
    vardas_ = vardas;
}

void Studentas::setPavarde(const std::string& pavarde) {
    pavarde_ = pavarde;
}

void Studentas::setNd(const std::vector<double>& nd) {
    nd_ = nd;
    perskaiciuoti();
}

void Studentas::setEgzaminas(double egzaminas) {
    egzaminas_ = egzaminas;
    perskaiciuoti();
}

bool compare(const Studentas& a, const Studentas& b) {
    return a.vardas() < b.vardas();
}

bool comparePagalPavarde(const Studentas& a, const Studentas& b) {
    return a.pavarde() < b.pavarde();
}

bool comparePagalEgza(const Studentas& a, const Studentas& b) {
    return a.egzaminas() < b.egzaminas();
}
