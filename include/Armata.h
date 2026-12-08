#ifndef ARMATA_H
#define ARMATA_H

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "ArboreTehnologic.h"
#include "Punct2D.h"
#include "Unitate.h"

class Armata {
private:
    class SablonRecrutare {
    private:
        std::unique_ptr<Unitate> prototip;
        bool esteUnitateInitiala;
        std::vector<std::string> tehnologiiAcceptate;
        friend class Armata;

    public:
        SablonRecrutare(std::unique_ptr<Unitate> prototipInit,
                        bool initiala,
                        std::vector<std::string> tehnologiiInit)
            : prototip(std::move(prototipInit)),
              esteUnitateInitiala(initiala),
              tehnologiiAcceptate(std::move(tehnologiiInit)) {}
    };

    std::string numeFactiune;
    std::string fisierSursa;
    int aur;
    int numarOrase;
    int productieOras;
    Punct2D<int> baza;
    int idFactiune;
    std::vector<std::unique_ptr<Unitate>> unitati;
    std::vector<SablonRecrutare> sabloane;
    ArboreTehnologic arboreTech;
    bool aRecrutatTuraAceasta;

    void incarcaSabloaneDinFisier();

public:
    Armata(const std::string& nume, const std::string& fisier, int aurInitial, const Punct2D<int>& coordBaza, int idFactiune = 0);
    Armata(const Armata& alta);
    Armata& operator=(Armata alta);
    ~Armata() = default;

    friend void swap(Armata& a, Armata& b) noexcept;

    void incarcaTrupeInitiale();
    void recruteazaUnitate(std::size_t indexSablon);
    void adaugaUnitate(std::unique_ptr<Unitate> unitateNoua);
    std::unique_ptr<Unitate> extrageUnitate(std::size_t index);
    void eliminaUnitatiInvinse();

    void colecteazaVenit();
    void avanseazaCercetare(int puncteStiinta);
    void sincronizeazaTehnologiiPeTrupe();
    void reseteazaActiuniTrupe();

    void cresteProductieMinerit(int bonus);
    bool cheltuieAur(int suma);

    const std::string& getNume() const;
    int getAur() const;
    int getNumarOrase() const;
    void setIdFactiune(int idNou);
    const Punct2D<int>& getBaza() const;

    std::size_t getNumarSabloane() const;
    const Unitate& getSablon(std::size_t index) const;
    bool sablonNecesitaTehnologie(std::size_t index) const;

    std::size_t getNumarUnitati() const;
    Unitate& getUnitate(std::size_t index);
    const Unitate& getUnitate(std::size_t index) const;
    bool areUnitatiVii() const;
    bool areUnitateLa(const Punct2D<int>& pozitie) const;
    bool aRecrutatInTuraCurenta() const;

    ArboreTehnologic& getArboreTehnologic();
    const ArboreTehnologic& getArboreTehnologic() const;

    int calculeazaScorPutere() const;

    friend std::ostream& operator<<(std::ostream& os, const Armata& a);
};

#endif