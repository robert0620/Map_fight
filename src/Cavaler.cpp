#include "Cavaler.h"
#include <algorithm>
#include <cmath>
#include <nlohmann/json.hpp>

const bool Cavaler::inregistrat = Unitate::inregistreazaTip(
    "cavaler",
    [](const nlohmann::json& date, const Punct2D<int>& poz, int idJucatorInit) -> std::unique_ptr<Unitate> {
        return std::make_unique<Cavaler>(
            date.at("nume").get<std::string>(),
            date.at("viata").get<int>(),
            date.at("atac").get<int>(),
            date.at("raza").get<int>(),
            date.at("cost").get<int>(),
            poz,
            idJucatorInit,
            date.value("bonusSarja", 8)
        );
    }
);

Cavaler::Cavaler(const std::string& numeInit, int viataInit, int atacInit, int razaInit, int costInit,
                 const Punct2D<int>& startPoz, int idJucatorInit, int bonusSarjaInit)
    : Unitate(numeInit, viataInit, atacInit, razaInit, costInit, startPoz, idJucatorInit),
      bonusSarja(bonusSarjaInit) {
    static_cast<void>(inregistrat);
}

std::unique_ptr<Unitate> Cavaler::cloneaza() const {
    return std::make_unique<Cavaler>(*this);
}

int Cavaler::calculeazaDauneSpecifice(double /*modificatorVreme*/, int distantaTinta) const {
    int bonus = (distantaTinta == 1) ? bonusSarja : 0;
    return getAtac() + bonus;
}

int Cavaler::ajusteazaDaunePrimite(int daune) const {
    return std::max(1, static_cast<int>(std::round(daune * 0.85)));
}

std::string Cavaler::simbolVisual() const {
    return "/>";
}

char Cavaler::literaHarta() const {
    return 'K';
}

void Cavaler::afiseazaDetalii(std::ostream& os) const {
    os << " [Tip:Cavaler, Sarja:+" << bonusSarja << "]";
}