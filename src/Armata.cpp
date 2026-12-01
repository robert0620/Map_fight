#include "Armata.h"
#include "Exceptii.h"
#include <algorithm>
#include <fstream>
#include <utility>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

Armata::Armata(const std::string& nume, const std::string& fisier, int aurInitial, const Punct2D<int>& coordBaza, int idFactiune)
    : numeFactiune(nume),
      fisierSursa(fisier),
      aur(aurInitial),
      numarOrase(1),
      productieOras(25),
      baza(coordBaza),
      idFactiune(idFactiune),
      unitati(),
      arboreTech("assets/tehnologii.json") {
    if (aurInitial < 0) {
        throw ExceptieDateJoc("Armata", "aurul initial nu poate fi negativ");
    }
}

Armata::Armata(const Armata& alta)
    : numeFactiune(alta.numeFactiune),
      fisierSursa(alta.fisierSursa),
      aur(alta.aur),
      numarOrase(alta.numarOrase),
      productieOras(alta.productieOras),
      baza(alta.baza),
      idFactiune(alta.idFactiune),
      unitati(),
      arboreTech(alta.arboreTech) {
    unitati.reserve(alta.unitati.size());
    for (const auto& u : alta.unitati) {
        if (u) {
            unitati.push_back(u->cloneaza());
        }
    }
}

void swap(Armata& a, Armata& b) noexcept {
    using std::swap;
    swap(a.numeFactiune, b.numeFactiune);
    swap(a.fisierSursa, b.fisierSursa);
    swap(a.aur, b.aur);
    swap(a.numarOrase, b.numarOrase);
    swap(a.productieOras, b.productieOras);
    swap(a.baza, b.baza);
    swap(a.idFactiune, b.idFactiune);
    swap(a.unitati, b.unitati);
    swap(a.arboreTech, b.arboreTech);
}

Armata& Armata::operator=(Armata alta) {
    swap(*this, alta);
    return *this;
}

Armata::~Armata() {
    unitati.clear();
}

void Armata::eliminaUnitatiInvinse() {
    std::erase_if(unitati, [](const std::unique_ptr<Unitate>& u) {
        return !u || !u->esteVie();
    });
}

bool Armata::incarcaTrupeInitiale() {
    std::ifstream f(fisierSursa);
    if (!f.is_open()) {
        throw ExceptieDateJoc(fisierSursa, "nu s-a putut deschide fisierul factiunii");
    }
    json date = json::parse(f, nullptr, false);
    if (date.is_discarded() || !date.contains("unitati") || !date["unitati"].is_array()) {
        throw ExceptieDateJoc(fisierSursa, "format JSON invalid sau lipseste lista 'unitati'");
    }

    int offset = 0;
    for (const auto& elem : date["unitati"]) {
        int directie = (baza.getY() == 0) ? 1 : -1;
        Punct2D<int> poz(baza.getX(), baza.getY() + (offset * directie));
        auto unitateNoua = Unitate::creeazaDinJson(elem, poz, idFactiune);
        arboreTech.echipeazaUnitate(*unitateNoua);
        unitati.push_back(std::move(unitateNoua));
        offset++;
    }
    if (unitati.empty()) {
        throw ExceptieDateJoc(fisierSursa, "lista de unitati initiale este goala");
    }
    return true;
}

bool Armata::recruteazaUnitate(std::size_t indexSablon) {
    std::ifstream f(fisierSursa);
    if (!f.is_open()) {
        throw ExceptieDateJoc(fisierSursa, "nu s-a putut deschide fisierul factiunii");
    }
    json date = json::parse(f, nullptr, false);
    if (date.is_discarded() || !date.contains("unitati") || !date["unitati"].is_array()) {
        throw ExceptieDateJoc(fisierSursa, "format JSON invalid sau lipseste lista 'unitati'");
    }
    const auto& lista = date["unitati"];
    if (indexSablon >= lista.size()) {
        throw ExceptieActiuneInvalida("Recrutare", "index de sablon in afara limitelor");
    }

    const auto& elem = lista[indexSablon];
    if (!elem.contains("cost")) {
        throw ExceptieDateJoc(fisierSursa, "lipseste campul 'cost' pentru unitatea selectata");
    }
    int costUnitate = elem.at("cost").get<int>();
    if (aur < costUnitate) {
        throw ExceptieResurseInsuficiente("Aur", costUnitate, aur);
    }

    auto unitateNoua = Unitate::creeazaDinJson(elem, baza, idFactiune);
    cheltuieAur(costUnitate);
    arboreTech.echipeazaUnitate(*unitateNoua);
    unitati.push_back(std::move(unitateNoua));
    return true;
}

bool Armata::recruteazaMag() {
    if (!arboreTech.esteTehnologieDeblocata("TECH_MEDITATIE") &&
        !arboreTech.esteTehnologieDeblocata("TECH_FILOZOFIE")) {
        throw ExceptieResurseInsuficiente("Tehnologia TECH_MEDITATIE sau TECH_FILOZOFIE");
    }

    std::ifstream f(fisierSursa);
    if (!f.is_open()) {
        throw ExceptieDateJoc(fisierSursa, "nu s-a putut deschide fisierul factiunii");
    }
    json date = json::parse(f, nullptr, false);
    if (date.is_discarded() || !date.contains("mag") || !date["mag"].is_object()) {
        throw ExceptieDateJoc(fisierSursa, "lipseste configuratia pentru 'mag'");
    }

    const auto& elemMag = date["mag"];
    if (!elemMag.contains("cost")) {
        throw ExceptieDateJoc(fisierSursa, "lipseste campul 'cost' pentru Mag");
    }
    int costMag = elemMag.at("cost").get<int>();
    if (aur < costMag) {
        throw ExceptieResurseInsuficiente("Aur", costMag, aur);
    }

    auto magNou = Unitate::creeazaDinJson(elemMag, baza, idFactiune);
    cheltuieAur(costMag);
    arboreTech.echipeazaUnitate(*magNou);
    unitati.push_back(std::move(magNou));
    return true;
}

int Armata::getCostMag() const {
    std::ifstream f(fisierSursa);
    if (!f.is_open()) {
        return 0;
    }
    json date = json::parse(f, nullptr, false);
    if (date.is_discarded() || !date.contains("mag") || !date["mag"].is_object()) {
        return 0;
    }
    return date["mag"].value("cost", 0);
}

void Armata::adaugaUnitate(std::unique_ptr<Unitate> unitateNoua) {
    if (unitateNoua) {
        unitateNoua->schimbaFactiune(idFactiune);
        arboreTech.echipeazaUnitate(*unitateNoua);
        unitati.push_back(std::move(unitateNoua));
    }
}

std::unique_ptr<Unitate> Armata::extrageUnitate(std::size_t index) {
    if (index >= unitati.size()) {
        throw ExceptieActiuneInvalida("Extragere unitate", "index in afara limitelor armatei");
    }
    std::unique_ptr<Unitate> extrasa = std::move(unitati[index]);
    unitati.erase(unitati.begin() + static_cast<std::ptrdiff_t>(index));
    return extrasa;
}

void Armata::colecteazaVenit() {
    aur += numarOrase * productieOras;
}

void Armata::avanseazaCercetare(int puncteStiinta) {
    arboreTech.proceseazaTura(puncteStiinta);
    sincronizeazaTehnologiiPeTrupe();
}

void Armata::sincronizeazaTehnologiiPeTrupe() {
    for (auto& u : unitati) {
        if (u) {
            arboreTech.echipeazaUnitate(*u);
        }
    }
}

void Armata::reseteazaActiuniTrupe() {
    for (auto& u : unitati) {
        if (u) {
            u->reseteazaActiuniTura();
        }
    }
}

void Armata::cresteProductieMinerit(int bonus) {
    productieOras += bonus;
}

bool Armata::cheltuieAur(int suma) {
    if (aur >= suma) {
        aur -= suma;
        return true;
    }
    return false;
}

void Armata::curataArmata() {
    eliminaUnitatiInvinse();
}

const std::string& Armata::getNume() const {
    return numeFactiune;
}

int Armata::getAur() const {
    return aur;
}

int Armata::getNumarOrase() const {
    return numarOrase;
}

void Armata::setIdFactiune(int idNou) {
    idFactiune = idNou;
    for (auto& u : unitati) {
        if (u) {
            u->schimbaFactiune(idNou);
        }
    }
}

const Punct2D<int>& Armata::getBaza() const {
    return baza;
}

std::size_t Armata::getNumarUnitati() const {
    return unitati.size();
}

Unitate& Armata::getUnitate(std::size_t index) {
    if (index >= unitati.size()) {
        throw ExceptieActiuneInvalida("Selectare unitate", "index in afara limitelor armatei");
    }
    return *unitati[index];
}

const Unitate& Armata::getUnitate(std::size_t index) const {
    if (index >= unitati.size()) {
        throw ExceptieActiuneInvalida("Selectare unitate", "index in afara limitelor armatei");
    }
    return *unitati[index];
}

bool Armata::areUnitatiVii() const {
    for (const auto& u : unitati) {
        if (u && u->esteVie()) {
            return true;
        }
    }
    return false;
}

ArboreTehnologic& Armata::getArboreTehnologic() {
    return arboreTech;
}

const ArboreTehnologic& Armata::getArboreTehnologic() const {
    return arboreTech;
}

int Armata::calculeazaScorPutere() const {
    int scor = aur + (numarOrase * 100);
    for (const auto& u : unitati) {
        if (u) {
            scor += u->getViata() + (u->calculeazaPutereAtac(1.0, 1) * 2);
        }
    }
    return scor;
}

std::ostream& operator<<(std::ostream& os, const Armata& a) {
    os << "Armata " << a.numeFactiune << " (Baza: " << a.baza
       << " | Aur: " << a.aur << " | Orase: " << a.numarOrase
       << " | Scor: " << a.calculeazaScorPutere() << ")\n";
    for (std::size_t i = 0; i < a.unitati.size(); ++i) {
        if (a.unitati[i]) {
            os << "  [" << i << "] " << *a.unitati[i] << "\n";
        }
    }
    return os;
}