#include "Unitate.h"
#include "Exceptii.h"
#include <algorithm>
#include <cmath>
#include <nlohmann/json.hpp>

int Unitate::totalUnitatiCreate = 0;
int Unitate::unitatiActive = 0;

std::map<std::string, Unitate::CreatorUnitate>& Unitate::getRegistru() {
    static std::map<std::string, CreatorUnitate> registru;
    return registru;
}

Unitate::Unitate(const std::string& numeInit, int viataInit, int atacInit, int razaInit, int costInit,
                 const Punct2D<int>& startPoz, int idJucatorInit)
    : nume(numeInit),
      viata(viataInit),
      viataMaxima(viataInit),
      atac(atacInit),
      raza(razaInit),
      cost(costInit),
      pozitie(startPoz),
      xp(0),
      rang(Rang::RECRUT),
      idJucator(idJucatorInit),
      bonusViataAplicat(0),
      bonusAtacAplicat(0),
      bonusRazaAplicat(0),
      deplasatInTura(false),
      actionatInTura(false) {
    if (nume.empty() || viata <= 0 || atac < 0 || raza < 1 || cost < 0) {
        throw ExceptieDateJoc("Unitate", "statistici invalide la initializarea unitatii");
    }
    ++totalUnitatiCreate;
    ++unitatiActive;
}

Unitate::Unitate(const Unitate& alta)
    : nume(alta.nume),
      viata(alta.viata),
      viataMaxima(alta.viataMaxima),
      atac(alta.atac),
      raza(alta.raza),
      cost(alta.cost),
      pozitie(alta.pozitie),
      xp(alta.xp),
      rang(alta.rang),
      idJucator(alta.idJucator),
      bonusViataAplicat(alta.bonusViataAplicat),
      bonusAtacAplicat(alta.bonusAtacAplicat),
      bonusRazaAplicat(alta.bonusRazaAplicat),
      deplasatInTura(alta.deplasatInTura),
      actionatInTura(alta.actionatInTura) {
    ++totalUnitatiCreate;
    ++unitatiActive;
}

Unitate::~Unitate() {
    --unitatiActive;
}

bool Unitate::inregistreazaTip(const std::string& tip, CreatorUnitate creator) {
    getRegistru()[tip] = std::move(creator);
    return true;
}

std::unique_ptr<Unitate> Unitate::creeazaDinJson(const nlohmann::json& date, const Punct2D<int>& poz, int idJucatorInit) {
    if (!date.is_object()) {
        throw ExceptieDateJoc("Unitate", "datele unitatii nu sunt un obiect JSON valid");
    }

    static const std::string campuriObligatorii[] = {"tip", "nume", "viata", "atac", "raza", "cost"};
    for (const auto& camp : campuriObligatorii) {
        if (!date.contains(camp)) {
            throw ExceptieDateJoc("Unitate", "lipseste campul obligatoriu '" + camp + "'");
        }
    }

    if (!date.at("tip").is_string()) {
        throw ExceptieDateJoc("Unitate", "campul 'tip' trebuie sa fie sir de caractere");
    }

    const std::string tip = date.at("tip").get<std::string>();
    const auto& registru = getRegistru();
    auto it = registru.find(tip);
    if (it == registru.end()) {
        throw ExceptieDateJoc("Unitate", "tip de unitate necunoscut: '" + tip + "'");
    }

    try {
        auto unitate = it->second(date, poz, idJucatorInit);
        if (!unitate) {
            throw ExceptieDateJoc("Unitate", "creatorul nu a putut construi tipul '" + tip + "'");
        }
        return unitate;
    } catch (const nlohmann::json::exception& e) {
        throw ExceptieDateJoc("Unitate", std::string("eroare la parsarea campurilor JSON: ") + e.what());
    }
}

int Unitate::getTotalUnitatiCreate() {
    return totalUnitatiCreate;
}

int Unitate::getUnitatiActive() {
    return unitatiActive;
}

const std::string& Unitate::getNume() const {
    return nume;
}

int Unitate::getViata() const {
    return viata;
}

int Unitate::getViataMaxima() const {
    return viataMaxima;
}

int Unitate::getAtac() const {
    return atac;
}

int Unitate::getRaza() const {
    return raza;
}

int Unitate::getCost() const {
    return cost;
}

const Punct2D<int>& Unitate::getPozitie() const {
    return pozitie;
}

int Unitate::getIdJucator() const {
    return idJucator;
}

std::string Unitate::getNumeRang() const {
    switch (rang) {
        case Rang::RECRUT: return "Recrut";
        case Rang::VETERAN: return "Veteran";
        case Rang::ELITA: return "Elita";
        default: return "Necunoscut";
    }
}

bool Unitate::esteVie() const {
    return viata > 0;
}

bool Unitate::esteLaViataMaxima() const {
    return viata >= viataMaxima;
}

bool Unitate::esteAliatCu(const Unitate& alta) const {
    return idJucator == alta.idJucator;
}

int Unitate::distantaManhattanFataDe(const Punct2D<int>& tinta) const {
    return std::abs(pozitie.getX() - tinta.getX()) + std::abs(pozitie.getY() - tinta.getY());
}

bool Unitate::esteInRazaDeAtac(const Unitate& tinta) const {
    return distantaManhattanFataDe(tinta.getPozitie()) <= raza;
}

bool Unitate::sePoateDeplasa() const {
    return esteVie() && !deplasatInTura;
}

bool Unitate::poateActiona() const {
    return esteVie() && !actionatInTura;
}

void Unitate::seteazaPozitie(const Punct2D<int>& nouaPoz) {
    pozitie = nouaPoz;
}

void Unitate::deplaseazaLa(const Punct2D<int>& nouaPoz) {
    pozitie = nouaPoz;
    deplasatInTura = true;
}

void Unitate::schimbaFactiune(int idNou) {
    idJucator = idNou;
}

void Unitate::marcheazaActionat() {
    actionatInTura = true;
}

void Unitate::reseteazaActiuniTura() {
    deplasatInTura = false;
    actionatInTura = false;
}

void Unitate::sincronizeazaBonusuriTech(int totalBonusViata, int totalBonusAtac, int totalBonusRaza) {
    int difViata = totalBonusViata - bonusViataAplicat;
    if (difViata != 0) {
        viataMaxima += difViata;
        viata = std::min(viataMaxima, std::max(1, viata + difViata));
        bonusViataAplicat = totalBonusViata;
    }

    int difAtac = totalBonusAtac - bonusAtacAplicat;
    if (difAtac != 0) {
        atac += difAtac;
        bonusAtacAplicat = totalBonusAtac;
    }

    int difRaza = totalBonusRaza - bonusRazaAplicat;
    if (difRaza != 0) {
        raza += difRaza;
        bonusRazaAplicat = totalBonusRaza;
    }
}

void Unitate::primesteDaune(int daune) {
    if (daune <= 0) {
        return;
    }
    int dauneFinale = std::max(0, ajusteazaDaunePrimite(daune));
    viata = std::max(0, viata - dauneFinale);
}

void Unitate::primesteVindecare(int cantitate) {
    if (!esteVie() || cantitate <= 0) {
        return;
    }
    viata = std::min(viataMaxima, viata + cantitate);
}

void Unitate::verificaPromovare() {
    if (xp >= 50 && rang == Rang::RECRUT) {
        rang = Rang::VETERAN;
        atac += 5;
        viataMaxima += 20;
        viata += 20;
    } else if (xp >= 120 && rang == Rang::VETERAN) {
        rang = Rang::ELITA;
        atac += 10;
        viataMaxima += 30;
        viata += 30;
    }
}

void Unitate::castigaXP(int cantitate) {
    xp += cantitate;
    verificaPromovare();
}

int Unitate::calculeazaPutereAtac(double modificatorVreme, int distantaTinta) const {
    return std::max(1, calculeazaDauneSpecifice(modificatorVreme, distantaTinta));
}

std::string Unitate::getSimbolVisual() const {
    return simbolVisual();
}

char Unitate::getLiteraHarta() const {
    return literaHarta();
}

std::ostream& operator<<(std::ostream& os, const Unitate& u) {
    os << u.simbolVisual() << " " << u.nume << " [" << u.getNumeRang() << ", XP:" << u.xp
       << ", HP:" << u.viata << "/" << u.viataMaxima << ", ATK:" << u.atac
       << ", Raza:" << u.raza << ", Poz:" << u.pozitie << "]";
    u.afiseazaDetalii(os);
    return os;
}