#include "ConfigJoc.h"
#include "Exceptii.h"
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace {
int citesteIntPozitiv(const json& date, const std::string& caleFisier, const std::string& cheie) {
    if (!date.contains(cheie) || !date[cheie].is_number_integer()) {
        throw ExceptieDateJoc(caleFisier, "lipseste sau este invalid campul '" + cheie + "'");
    }
    int valoare = date[cheie].get<int>();
    if (valoare <= 0) {
        throw ExceptieDateJoc(caleFisier, "campul '" + cheie + "' trebuie sa fie strict pozitiv");
    }
    return valoare;
}
}

ConfigJoc::ConfigJoc(const std::string& caleFisier)
    : bugetMiscare(0),
      dauneMinime(0),
      xpAtac(0),
      costMina(0),
      distantaMinaApropiata(0),
      bonusMinaApropiata(0),
      bonusMinaIndepartata(0),
      stiintaPeTura(0),
      limitaTure(0) {
    std::ifstream f(caleFisier);
    if (!f.is_open()) {
        throw ExceptieDateJoc(caleFisier, "nu s-a putut deschide fisierul de configurare");
    }
    json date = json::parse(f, nullptr, false);
    if (date.is_discarded() || !date.is_object()) {
        throw ExceptieDateJoc(caleFisier, "format JSON invalid");
    }

    bugetMiscare = citesteIntPozitiv(date, caleFisier, "buget_miscare");
    dauneMinime = citesteIntPozitiv(date, caleFisier, "daune_minime");
    xpAtac = citesteIntPozitiv(date, caleFisier, "xp_atac");
    costMina = citesteIntPozitiv(date, caleFisier, "cost_mina");
    distantaMinaApropiata = citesteIntPozitiv(date, caleFisier, "distanta_mina_apropiata");
    bonusMinaApropiata = citesteIntPozitiv(date, caleFisier, "bonus_mina_apropiata");
    bonusMinaIndepartata = citesteIntPozitiv(date, caleFisier, "bonus_mina_indepartata");
    stiintaPeTura = citesteIntPozitiv(date, caleFisier, "stiinta_pe_tura");
    limitaTure = citesteIntPozitiv(date, caleFisier, "limita_ture");
}

int ConfigJoc::getBugetMiscare() const { return bugetMiscare; }
int ConfigJoc::getDauneMinime() const { return dauneMinime; }
int ConfigJoc::getXpAtac() const { return xpAtac; }
int ConfigJoc::getCostMina() const { return costMina; }
int ConfigJoc::getDistantaMinaApropiata() const { return distantaMinaApropiata; }
int ConfigJoc::getBonusMinaApropiata() const { return bonusMinaApropiata; }
int ConfigJoc::getBonusMinaIndepartata() const { return bonusMinaIndepartata; }
int ConfigJoc::getStiintaPeTura() const { return stiintaPeTura; }
int ConfigJoc::getLimitaTure() const { return limitaTure; }

std::ostream& operator<<(std::ostream& os, const ConfigJoc& c) {
    os << "[ConfigJoc | Miscare: " << c.bugetMiscare
       << " | Cost Mina: " << c.costMina
       << " | Stiinta/Tura: " << c.stiintaPeTura
       << " | Limita Ture: " << c.limitaTure << "]";
    return os;
}