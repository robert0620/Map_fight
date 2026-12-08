#include "Soldat.h"
#include <algorithm>
#include <nlohmann/json.hpp>

const bool Soldat::inregistrat = Unitate::inregistreazaTip(
    "soldat",
    [](const nlohmann::json& date, const Punct2D<int>& poz, int idJucatorInit) -> std::unique_ptr<Unitate> {
        return std::make_unique<Soldat>(
            date.at("nume").get<std::string>(),
            date.at("viata").get<int>(),
            date.at("atac").get<int>(),
            date.at("raza").get<int>(),
            date.at("cost").get<int>(),
            poz,
            idJucatorInit,
            date.value("armura", 5)
        );
    }
);

Soldat::Soldat(const std::string& numeInit, int viataInit, int atacInit, int razaInit, int costInit,
               const Punct2D<int>& startPoz, int idJucatorInit, int armuraInit)
    : Unitate(numeInit, viataInit, atacInit, razaInit, costInit, startPoz, idJucatorInit),
      armura(armuraInit) {
    static_cast<void>(inregistrat);
}

std::unique_ptr<Unitate> Soldat::cloneaza() const {
    return std::make_unique<Soldat>(*this);
}

int Soldat::calculeazaDauneSpecifice(double, int distantaTinta) const {
    if (distantaTinta <= 1) {
        return getAtac() + (armura / 2);
    }
    return getAtac();
}

int Soldat::ajusteazaDaunePrimite(int daune) const {
    return std::max(1, daune - armura);
}

std::string Soldat::simbolVisual() const {
    return "[S]";
}

char Soldat::literaHarta() const {
    return 'S';
}

void Soldat::afiseazaDetalii(std::ostream& os) const {
    os << " [Tip:Soldat, Armura:" << armura << "]";
}