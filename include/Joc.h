#ifndef JOC_H
#define JOC_H

#include <iostream>
#include <string>
#include <vector>
#include "Armata.h"
#include "Harta.h"
#include "Vreme.h"
#include "ConfigJoc.h"

class Joc {
private:
    Harta harta;
    Vreme vreme;
    ConfigJoc config;
    std::vector<Armata> factiuni;
    std::vector<int> proprietariBaze;
    int turaCurenta;

    bool suntIndiciValizi(std::size_t idxFactiune, std::size_t idxUnitate) const;
    bool areUnitateInApropiere(std::size_t idxFactiune, const Punct2D<int>& p, int distantaMax) const;
    bool estePozitieOcupata(const Punct2D<int>& p) const;
    std::vector<Punct2D<int>> colecteazaPozitiiInamice(std::size_t idxFactiune) const;
    std::string verificaAsediuBaza(std::size_t idxFactiune, const Punct2D<int>& pozitie) const;
    std::vector<std::string> actualizeazaCuceririBaze();
    int getCastigatorPrinCucerire() const;

public:
    Joc(const Harta& hartaJoc, const Vreme& vremeInitiala, const std::string& fisierConfig = "assets/config.json");

    void adaugaFactiune(const Armata& armataNoua);
    std::string deplaseazaUnitate(std::size_t idxFactiune, std::size_t idxUnitate, const Punct2D<int>& destinatie);
    std::string executaAtac(std::size_t idxAtacator, std::size_t idxUnitAtac, std::size_t idxTinta, std::size_t idxUnitTinta);
    void construiesteMina(std::size_t idxFactiune, const Punct2D<int>& pozitieMunte);
    std::string recruteazaInFactiune(std::size_t idxFactiune, std::size_t idxSablon);
    std::vector<std::string> avanseazaTura();

    void incepeCercetareInFactiune(std::size_t idxFactiune, const std::string& idTech);
    void executaVindecareMag(std::size_t idxFactiune, std::size_t idxMag, std::size_t idxAliat);
    void executaConversieMag(std::size_t idxFactiune, std::size_t idxMag, std::size_t idxInamic, std::size_t idxUnitInamica);

    bool esteJocTerminat() const;
    int getCastigator() const;

    const Armata& getFactiune(std::size_t idxFactiune) const;
    Armata& getFactiune(std::size_t idxFactiune);

    void afiseazaClasament() const;
    void afiseazaHartaTactica() const;

    friend std::ostream& operator<<(std::ostream& os, const Joc& j);
};

#endif