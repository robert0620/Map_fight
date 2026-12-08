#include "Arcas.h"
#include <algorithm>
#include <cmath>
#include <nlohmann/json.hpp>

const bool Arcas::inregistrat = Unitate::inregistreazaTip(
    "arcas",
    [](const nlohmann::json& date, const Punct2D<int>& poz, int idJucatorInit) -> std::unique_ptr<Unitate> {
        return std::make_unique<Arcas>(
            date.at("nume").get<std::string>(),
            date.at("viata").get<int>(),
            date.at("atac").get<int>(),
            date.at("raza").get<int>(),
            date.at("cost").get<int>(),
            poz,
            idJucatorInit,
            date.value("bonusPrecizie", 6)
        );
    }
);

Arcas::Arcas(const std::string& numeInit, int viataInit, int atacInit, int razaInit, int costInit,
             const Punct2D<int>& startPoz, int idJucatorInit, int bonusPrecizieInit)
    : Unitate(numeInit, viataInit, atacInit, razaInit, costInit, startPoz, idJucatorInit),
      bonusPrecizie(bonusPrecizieInit) {
    static_cast<void>(inregistrat);
}

std::unique_ptr<Unitate> Arcas::cloneaza() const {
    return std::make_unique<Arcas>(*this);
}

int Arcas::calculeazaDauneSpecifice(double modificatorVreme, int distantaTinta) const {
    if (distantaTinta <= 1) {
        return static_cast<int>(std::round(getAtac() * 0.7));
    }
    return static_cast<int>(std::round((getAtac() + bonusPrecizie) * modificatorVreme));
}

int Arcas::ajusteazaDaunePrimite(int daune) const {
    if (poateActiona()) {
        return std::max(1, static_cast<int>(std::round(daune * 0.9)));
    }
    return daune;
}

std::string Arcas::simbolVisual() const {
    return "[A]";
}

char Arcas::literaHarta() const {
    return 'A';
}

void Arcas::afiseazaDetalii(std::ostream& os) const {
    os << " [Tip:Arcas, Precizie:+" << bonusPrecizie << "]";
}