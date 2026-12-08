#include "Catapulta.h"
#include <algorithm>
#include <cmath>
#include <nlohmann/json.hpp>

const bool Catapulta::inregistrat = Unitate::inregistreazaTip(
    "catapulta",
    [](const nlohmann::json& date, const Punct2D<int>& poz, int idJucatorInit) -> std::unique_ptr<Unitate> {
        return std::make_unique<Catapulta>(
            date.at("nume").get<std::string>(),
            date.at("viata").get<int>(),
            date.at("atac").get<int>(),
            date.at("raza").get<int>(),
            date.at("cost").get<int>(),
            poz,
            idJucatorInit,
            date.value("bonusAsediu", 12)
        );
    }
);

Catapulta::Catapulta(const std::string& numeInit, int viataInit, int atacInit, int razaInit, int costInit,
                     const Punct2D<int>& startPoz, int idJucatorInit, int bonusAsediuInit)
    : Unitate(numeInit, viataInit, atacInit, razaInit, costInit, startPoz, idJucatorInit),
      bonusAsediu(bonusAsediuInit) {
    static_cast<void>(inregistrat);
}

std::unique_ptr<Unitate> Catapulta::cloneaza() const {
    return std::make_unique<Catapulta>(*this);
}

int Catapulta::calculeazaDauneSpecifice(double modificatorVreme, int distantaTinta) const {
    if (distantaTinta >= 2) {
        return std::max(1, static_cast<int>(std::round((getAtac() + bonusAsediu) * modificatorVreme)));
    }
    return std::max(1, getAtac() / 2);
}

int Catapulta::ajusteazaDaunePrimite(int daune) const {
    return std::max(1, static_cast<int>(std::round(daune * 1.15)));
}

std::string Catapulta::simbolVisual() const {
    return "[C]";
}

char Catapulta::literaHarta() const {
    return 'C';
}

void Catapulta::afiseazaDetalii(std::ostream& os) const {
    os << " [Tip:Catapulta, Asediu:+" << bonusAsediu << "]";
}