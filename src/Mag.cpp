#include "Mag.h"
#include <algorithm>
#include <cmath>
#include <nlohmann/json.hpp>

const bool Mag::inregistrat = Unitate::inregistreazaTip(
    "mag",
    [](const nlohmann::json& date, const Punct2D<int>& poz, int idJucatorInit) -> std::unique_ptr<Unitate> {
        return std::make_unique<Mag>(
            date.at("nume").get<std::string>(),
            date.at("viata").get<int>(),
            date.at("atac").get<int>(),
            date.at("raza").get<int>(),
            date.at("cost").get<int>(),
            poz,
            idJucatorInit,
            date.value("putereVindecare", 25),
            false
        );
    }
);

Mag::Mag(const std::string& numeInit, int viataInit, int atacInit, int razaInit, int costInit,
         const Punct2D<int>& startPoz, int idJucatorInit, int putereVindecareInit, bool conversieActivaInit)
    : Unitate(numeInit, viataInit, atacInit, razaInit, costInit, startPoz, idJucatorInit),
      putereVindecareBaza(putereVindecareInit),
      bonusVindecareAplicat(0),
      conversieActiva(conversieActivaInit) {
    static_cast<void>(inregistrat);
}

std::unique_ptr<Unitate> Mag::cloneaza() const {
    return std::make_unique<Mag>(*this);
}

int Mag::getPutereVindecare() const {
    return putereVindecareBaza + bonusVindecareAplicat;
}

void Mag::sincronizeazaBonusVindecare(int totalBonusVindecare) {
    if (totalBonusVindecare >= 0) {
        bonusVindecareAplicat = totalBonusVindecare;
    }
}

void Mag::setConversieActiva(bool activa) {
    conversieActiva = activa;
}

bool Mag::vindeca(Unitate& aliat) {
    if (!poateActiona() || !aliat.esteVie() || !esteAliatCu(aliat)) {
        return false;
    }

    int dx = std::abs(getPozitie().getX() - aliat.getPozitie().getX());
    int dy = std::abs(getPozitie().getY() - aliat.getPozitie().getY());
    if (dx > getRaza() || dy > getRaza() || aliat.esteLaViataMaxima()) {
        return false;
    }

    aliat.primesteVindecare(getPutereVindecare());
    marcheazaActionat();
    return true;
}

bool Mag::converteste(Unitate& inamic) {
    if (!conversieActiva || !poateActiona() || !inamic.esteVie() || esteAliatCu(inamic)) {
        return false;
    }

    int dx = std::abs(getPozitie().getX() - inamic.getPozitie().getX());
    int dy = std::abs(getPozitie().getY() - inamic.getPozitie().getY());
    if (dx > 1 || dy > 1) {
        return false;
    }

    inamic.schimbaFactiune(getIdJucator());
    marcheazaActionat();
    return true;
}

int Mag::calculeazaDauneSpecifice(double modificatorVreme, int) const {
    double factorMagic = 0.5 + (0.5 * modificatorVreme);
    return static_cast<int>(std::round(getAtac() * factorMagic));
}

int Mag::ajusteazaDaunePrimite(int daune) const {
    int scutMagic = getPutereVindecare() / 5;
    return std::max(1, daune - scutMagic);
}

std::string Mag::simbolVisual() const {
    return "[M]";
}

void Mag::afiseazaDetalii(std::ostream& os) const {
    os << " [Tip:Mag, Vindecare:" << getPutereVindecare()
       << ", Conversie:" << (conversieActiva ? "DA" : "NU") << "]";
}