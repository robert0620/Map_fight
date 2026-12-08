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
      sabloane(),
      arboreTech("assets/tehnologii.json"),
      aRecrutatTuraAceasta(false) {
    if (aurInitial < 0) {
        throw ExceptieDateJoc("Armata", "aurul initial nu poate fi negativ");
    }
    incarcaSabloaneDinFisier();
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
      sabloane(),
      arboreTech(alta.arboreTech),
      aRecrutatTuraAceasta(alta.aRecrutatTuraAceasta) {
    unitati.reserve(alta.unitati.size());
    for (const auto& u : alta.unitati) {
        unitati.push_back(u->cloneaza());
    }
    sabloane.reserve(alta.sabloane.size());
    for (const auto& s : alta.sabloane) {
        sabloane.emplace_back(s.prototip->cloneaza(), s.esteUnitateInitiala, s.tehnologiiAcceptate);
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
    swap(a.sabloane, b.sabloane);
    swap(a.arboreTech, b.arboreTech);
    swap(a.aRecrutatTuraAceasta, b.aRecrutatTuraAceasta);
}

Armata& Armata::operator=(Armata alta) {
    swap(*this, alta);
    return *this;
}

void Armata::incarcaSabloaneDinFisier() {
    std::ifstream f(fisierSursa);
    if (!f.is_open()) {
        throw ExceptieDateJoc(fisierSursa, "nu s-a putut deschide fisierul factiunii");
    }
    json date = json::parse(f, nullptr, false);
    if (date.is_discarded() || !date.contains("unitati") || !date["unitati"].is_array() || date["unitati"].empty()) {
        throw ExceptieDateJoc(fisierSursa, "format JSON invalid sau lista 'unitati' este goala");
    }

    for (const auto& elem : date["unitati"]) {
        auto prototip = Unitate::creeazaDinJson(elem, baza, idFactiune);
        sabloane.emplace_back(std::move(prototip), true, std::vector<std::string>{});
    }

    if (date.contains("mag")) {
        if (!date["mag"].is_object()) {
            throw ExceptieDateJoc(fisierSursa, "configuratia pentru 'mag' nu este un obiect JSON valid");
        }
        auto prototipMag = Unitate::creeazaDinJson(date["mag"], baza, idFactiune);
        sabloane.emplace_back(std::move(prototipMag), false, std::vector<std::string>{"TECH_MEDITATIE", "TECH_FILOZOFIE"});
    }
}

void Armata::eliminaUnitatiInvinse() {
    std::erase_if(unitati, [](const std::unique_ptr<Unitate>& u) {
        return !u->esteVie();
    });
}

void Armata::incarcaTrupeInitiale() {
    int offset = 0;
    int directie = (baza.getY() == 0) ? 1 : -1;
    for (const auto& s : sabloane) {
        if (!s.esteUnitateInitiala) {
            continue;
        }
        Punct2D<int> poz(baza.getX(), baza.getY() + (offset * directie));
        auto unitateNoua = s.prototip->cloneaza();
        unitateNoua->seteazaPozitie(poz);
        unitateNoua->schimbaFactiune(idFactiune);
        arboreTech.echipeazaUnitate(*unitateNoua);
        unitati.push_back(std::move(unitateNoua));
        offset++;
    }
    if (unitati.empty()) {
        throw ExceptieDateJoc(fisierSursa, "lista de unitati initiale este goala");
    }
}

void Armata::recruteazaUnitate(std::size_t indexSablon) {
    if (indexSablon >= sabloane.size()) {
        throw ExceptieActiuneInvalida("Recrutare", "index de sablon in afara limitelor");
    }

    const SablonRecrutare& sablon = sabloane[indexSablon];
    if (!sablon.tehnologiiAcceptate.empty()) {
        bool areTehnologie = false;
        for (const auto& idTech : sablon.tehnologiiAcceptate) {
            if (arboreTech.esteTehnologieDeblocata(idTech)) {
                areTehnologie = true;
                break;
            }
        }
        if (!areTehnologie) {
            throw ExceptieResurseInsuficiente("Tehnologia TECH_MEDITATIE sau TECH_FILOZOFIE");
        }
    }

    if (aRecrutatTuraAceasta) {
        throw ExceptieActiuneInvalida("Recrutare", "poti recruta o singura unitate pe tura");
    }
    if (areUnitateLa(baza)) {
        throw ExceptieActiuneInvalida("Recrutare", "baza este deja ocupata de o unitate");
    }

    int costUnitate = sablon.prototip->getCost();
    if (aur < costUnitate) {
        throw ExceptieResurseInsuficiente("Aur", costUnitate, aur);
    }

    auto unitateNoua = sablon.prototip->cloneaza();
    unitateNoua->seteazaPozitie(baza);
    unitateNoua->schimbaFactiune(idFactiune);
    cheltuieAur(costUnitate);
    arboreTech.echipeazaUnitate(*unitateNoua);
    unitati.push_back(std::move(unitateNoua));
    aRecrutatTuraAceasta = true;
}

void Armata::adaugaUnitate(std::unique_ptr<Unitate> unitateNoua) {
    if (!unitateNoua) {
        throw ExceptieActiuneInvalida("Adaugare unitate", "unitatea nu poate fi nula");
    }
    unitateNoua->schimbaFactiune(idFactiune);
    arboreTech.echipeazaUnitate(*unitateNoua);
    unitati.push_back(std::move(unitateNoua));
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
        arboreTech.echipeazaUnitate(*u);
    }
}

void Armata::reseteazaActiuniTrupe() {
    aRecrutatTuraAceasta = false;
    for (auto& u : unitati) {
        u->reseteazaActiuniTura();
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
        u->schimbaFactiune(idNou);
    }
}

const Punct2D<int>& Armata::getBaza() const {
    return baza;
}

std::size_t Armata::getNumarSabloane() const {
    return sabloane.size();
}

const Unitate& Armata::getSablon(std::size_t index) const {
    if (index >= sabloane.size()) {
        throw ExceptieActiuneInvalida("Selectare sablon", "index de sablon in afara limitelor");
    }
    return *sabloane[index].prototip;
}

bool Armata::sablonNecesitaTehnologie(std::size_t index) const {
    if (index >= sabloane.size()) {
        throw ExceptieActiuneInvalida("Selectare sablon", "index de sablon in afara limitelor");
    }
    return !sabloane[index].tehnologiiAcceptate.empty();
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
        if (u->esteVie()) {
            return true;
        }
    }
    return false;
}

bool Armata::areUnitateLa(const Punct2D<int>& pozitie) const {
    for (const auto& u : unitati) {
        if (u->esteVie() && u->getPozitie() == pozitie) {
            return true;
        }
    }
    return false;
}

bool Armata::aRecrutatInTuraCurenta() const {
    return aRecrutatTuraAceasta;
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
        scor += u->getViata() + (u->calculeazaPutereAtac(1.0, 1) * 2);
    }
    return scor;
}

std::ostream& operator<<(std::ostream& os, const Armata& a) {
    os << "Armata " << a.numeFactiune << " (Baza: " << a.baza
       << " | Aur: " << a.aur << " | Orase: " << a.numarOrase
       << " | Scor: " << a.calculeazaScorPutere() << ")\n";
    for (std::size_t i = 0; i < a.unitati.size(); ++i) {
        os << "  [" << i << "] " << *a.unitati[i] << "\n";
    }
    return os;
}