#include "Tehnologie.h"

Tehnologie::Tehnologie(const std::string& id, const std::string& nume, int cost)
    : id(id),
      nume(nume),
      costStiinta(cost),
      progresCurent(0),
      deblocata(false),
      bonusViata(0),
      bonusAtac(0),
      bonusRaza(0),
      bonusVindecare(0),
      deblocheazaConversia(false),
      reducereCostProcent(0) {}

const std::string& Tehnologie::getId() const { return id; }
const std::string& Tehnologie::getNume() const { return nume; }
int Tehnologie::getCost() const { return costStiinta; }
int Tehnologie::getProgres() const { return progresCurent; }
bool Tehnologie::esteDeblocata() const { return deblocata; }
const std::vector<std::string>& Tehnologie::getCerinte() const { return cerinte; }

int Tehnologie::getBonusViata() const { return bonusViata; }
int Tehnologie::getBonusAtac() const { return bonusAtac; }
int Tehnologie::getBonusRaza() const { return bonusRaza; }
int Tehnologie::getBonusVindecare() const { return bonusVindecare; }
bool Tehnologie::permiteConversia() const { return deblocheazaConversia; }
int Tehnologie::getReducereCostProcent() const { return reducereCostProcent; }

void Tehnologie::seteazaBonusuriLupta(int viata, int atac, int raza) {
    this->bonusViata = viata;
    this->bonusAtac = atac;
    this->bonusRaza = raza;
}

void Tehnologie::seteazaEfecteMagice(int vindecare, bool conversie, int reducereCost) {
    this->bonusVindecare = vindecare;
    this->deblocheazaConversia = conversie;
    this->reducereCostProcent = reducereCost;
}

void Tehnologie::adaugaCerinta(const std::string& idCerinta) {
    cerinte.push_back(idCerinta);
}

void Tehnologie::adaugaProgres(int puncte) {
    if (!deblocata && puncte > 0) {
        progresCurent += puncte;
    }
}

void Tehnologie::deblocheaza() {
    deblocata = true;
    if (progresCurent < costStiinta) {
        progresCurent = costStiinta;
    }
}

std::ostream& operator<<(std::ostream& os, const Tehnologie& tehnologie) {
    os << "Tehnologie [" << tehnologie.id << "] " << tehnologie.nume
       << " (Progres:" << tehnologie.progresCurent << "/" << tehnologie.costStiinta
       << ", Deblocata:" << (tehnologie.deblocata ? "DA" : "NU")
       << ", Bonus HP:+" << tehnologie.bonusViata
       << ", ATK:+" << tehnologie.bonusAtac
       << ", Raza:+" << tehnologie.bonusRaza
       << ", Vindecare:+" << tehnologie.bonusVindecare
       << ", Conversie:" << (tehnologie.deblocheazaConversia ? "DA" : "NU")
       << ", Reducere:" << tehnologie.reducereCostProcent << "%";
    if (!tehnologie.cerinte.empty()) {
        os << ", Cerinte:";
        for (std::size_t i = 0; i < tehnologie.cerinte.size(); ++i) {
            if (i > 0) {
                os << ", ";
            }
            os << tehnologie.cerinte[i];
        }
    }
    os << ")";
    return os;
}