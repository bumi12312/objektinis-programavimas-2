/**
 * @file zmogus.h
 * @brief Abstrakčios bazinės klasės Zmogus aprašas.
 */
#ifndef ZMOGUS_H
#define ZMOGUS_H

#include <iostream>
#include <string>
#include <utility>

/**
 * @brief Abstrakti bazinė klasė, aprašanti bendras žmogaus savybes (vardą ir pavardę).
 *
 * Klasė yra abstrakti, nes turi grynai virtualią funkciją isvesti(), todėl
 * tiesiogiai sukurti Zmogus objekto negalima (`Zmogus z;` nesikompiliuoja).
 * Objektai kuriami tik per išvestines klases, pvz. Studentas.
 *
 * Konstruktoriai ir kopijavimo / perkėlimo operacijos yra `protected`, todėl
 * jas gali kviesti tik išvestinės klasės – taip išvengiama objekto „nupjovimo“ (slicing).
 */
class Zmogus {
protected:
    std::string vardas_;   ///< Žmogaus vardas.
    std::string pavarde_;  ///< Žmogaus pavardė.

    /// @brief Numatytasis konstruktorius: vardas ir pavardė tušti.
    Zmogus() = default;

    /**
     * @brief Konstruktorius su vardu ir pavarde.
     * @param vardas  žmogaus vardas
     * @param pavarde žmogaus pavardė
     */
    Zmogus(std::string vardas, std::string pavarde)
        : vardas_(std::move(vardas)), pavarde_(std::move(pavarde)) {}

    /// @brief Kopijavimo konstruktorius (naudojamas išvestinių klasių).
    Zmogus(const Zmogus& other) = default;
    /// @brief Kopijavimo priskyrimo operatorius (naudojamas išvestinių klasių).
    Zmogus& operator=(const Zmogus& other) = default;
    /// @brief Perkėlimo konstruktorius.
    Zmogus(Zmogus&& other) noexcept = default;
    /// @brief Perkėlimo priskyrimo operatorius.
    Zmogus& operator=(Zmogus&& other) noexcept = default;

public:
    /**
     * @brief Virtualus destruktorius.
     *
     * Dėl `virtual` naikinant išvestinės klasės objektą per `Zmogus*`
     * rodyklę iškviečiamas ir išvestinės klasės destruktorius.
     */
    virtual ~Zmogus() = default;

    /// @brief Grąžina vardą (be kopijavimo).
    inline const std::string& vardas() const { return vardas_; }
    /// @brief Grąžina pavardę (be kopijavimo).
    inline const std::string& pavarde() const { return pavarde_; }

    /// @brief Pakeičia vardą.
    /// @param vardas naujas vardas
    void setVardas(const std::string& vardas);
    /// @brief Pakeičia pavardę.
    /// @param pavarde nauja pavardė
    void setPavarde(const std::string& pavarde);

    /**
     * @brief Grynai virtuali išvedimo funkcija – daro klasę abstrakčia.
     * @param os srautas, į kurį išvedama
     */
    virtual void isvesti(std::ostream& os) const = 0;
};

#endif
