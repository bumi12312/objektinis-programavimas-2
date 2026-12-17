#ifndef ZMOGUS_H
#define ZMOGUS_H

#include <iostream>
#include <string>
#include <utility>

class Zmogus {
protected:
    std::string vardas_;
    std::string pavarde_;

    Zmogus() = default;
    Zmogus(std::string vardas, std::string pavarde)
        : vardas_(std::move(vardas)), pavarde_(std::move(pavarde)) {}

    Zmogus(const Zmogus& other) = default;
    Zmogus& operator=(const Zmogus& other) = default;
    Zmogus(Zmogus&& other) noexcept = default;
    Zmogus& operator=(Zmogus&& other) noexcept = default;

public:
    virtual ~Zmogus() = default;

    inline const std::string& vardas() const { return vardas_; }
    inline const std::string& pavarde() const { return pavarde_; }

    void setVardas(const std::string& vardas);
    void setPavarde(const std::string& pavarde);

    virtual void isvesti(std::ostream& os) const = 0;
};

#endif
