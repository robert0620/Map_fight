#include "Joc.h"
#include "Exceptii.h"
#include "Mag.h"
#include <algorithm>
#include <cctype>
#include <fmt/core.h>

Joc::Joc(const Harta& hartaJoc, const Vreme& vremeInitiala)
    : harta(hartaJoc), vreme(vremeInitiala), factiuni(), turaCurenta(1) {}

bool Joc::suntIndiciValizi(std::size_t idxFactiune, std::size_t idxUnitate) const {
    if (idxFactiune >= factiuni.size()) {
        return false;
    }
    return idxUnitate < factiuni[idxFactiune].getNumarUnitati();
}

bool Joc::areUnitateInApropiere(std::size_t idxFactiune, const Punct2D<int>& p, int distantaMax) const {
    if (idxFactiune >= factiuni.size()) {
        return false;
    }
    const Armata& armata = factiuni[idxFactiune];
    for (std::size_t i = 0; i < armata.getNumarUnitati(); ++i) {
        const Unitate& u = armata.getUnitate(i);
        if (u.esteVie() && u.distantaManhattanFataDe(p) <= distantaMax) {
            return true;
        }
    }
    return false;
}

void Joc::adaugaFactiune(const Armata& armataNoua) {
    factiuni.push_back(armataNoua);
    factiuni.back().setIdFactiune(static_cast<int>(factiuni.size()));
    factiuni.back().sincronizeazaTehnologiiPeTrupe();
}

bool Joc::deplaseazaUnitate(std::size_t idxFactiune, std::size_t idxUnitate, const Punct2D<int>& destinatie) {
    if (!suntIndiciValizi(idxFactiune, idxUnitate)) {
        throw ExceptieActiuneInvalida("Deplasare", "index de factiune sau unitate invalid");
    }
    if (!harta.esteAccesibil(destinatie)) {
        throw ExceptieActiuneInvalida("Deplasare", "destinatia este in afara hartii sau pe apa");
    }

    Unitate& u = factiuni[idxFactiune].getUnitate(idxUnitate);
    if (!u.sePoateDeplasa()) {
        throw ExceptieActiuneInvalida("Deplasare", "unitatea s-a deplasat deja in aceasta tura");
    }

    int distanta = u.distantaManhattanFataDe(destinatie);
    int costTotal = distanta + harta.getCostMiscare(destinatie) + vreme.getCostSuplimentarMiscare();
    int pasiMaximiPermisi = 6 - harta.getCostMiscare(destinatie) - vreme.getCostSuplimentarMiscare();

    if (costTotal > 6 || !harta.existaTraseuAccesibil(u.getPozitie(), destinatie, pasiMaximiPermisi)) {
        throw ExceptieActiuneInvalida("Deplasare", "destinatia este prea departe sau traseul este blocat");
    }

    u.deplaseazaLa(destinatie);
    std::cout << fmt::format(">> {} s-a deplasat la ({}, {}).\n", u.getNume(), destinatie.getX(), destinatie.getY());
    return true;
}

bool Joc::executaAtac(std::size_t idxAtacator, std::size_t idxUnitAtac, std::size_t idxTinta, std::size_t idxUnitTinta) {
    if (idxAtacator == idxTinta || !suntIndiciValizi(idxAtacator, idxUnitAtac) || !suntIndiciValizi(idxTinta, idxUnitTinta)) {
        throw ExceptieActiuneInvalida("Atac", "atacator sau tinta invalida");
    }

    Unitate& atacator = factiuni[idxAtacator].getUnitate(idxUnitAtac);
    Unitate& tinta = factiuni[idxTinta].getUnitate(idxUnitTinta);

    if (!atacator.poateActiona()) {
        throw ExceptieActiuneInvalida("Atac", "unitatea a actionat deja in aceasta tura");
    }
    if (!tinta.esteVie()) {
        throw ExceptieActiuneInvalida("Atac", "unitatea tinta este deja invinsa");
    }
    if (!atacator.esteInRazaDeAtac(tinta)) {
        throw ExceptieActiuneInvalida("Atac", "tinta nu se afla in raza de atac");
    }

    int distanta = atacator.distantaManhattanFataDe(tinta.getPozitie());
    int putere = atacator.calculeazaPutereAtac(vreme.getModificatorAtacDistanta(), distanta);
    int aparare = harta.getBonusAparare(tinta.getPozitie());
    int dauneFinale = std::max(5, putere - aparare);

    int viataInainte = tinta.getViata();
    tinta.primesteDaune(dauneFinale);
    int dauneReale = viataInainte - tinta.getViata();

    atacator.castigaXP(30);
    atacator.marcheazaActionat();
    std::cout << fmt::format(">> {} a atacat {} provocand {} daune!\n", atacator.getNume(), tinta.getNume(), dauneReale);
    factiuni[idxTinta].curataArmata();
    return true;
}

bool Joc::construiesteMina(std::size_t idxFactiune, const Punct2D<int>& pozitieMunte) {
    if (idxFactiune >= factiuni.size()) {
        throw ExceptieActiuneInvalida("Construire mina", "index factiune invalid");
    }
    if (harta.getTeren(pozitieMunte) != TipTeren::MUNTE) {
        throw ExceptieActiuneInvalida("Construire mina", "terenul selectat nu este munte");
    }
    if (harta.areMina(pozitieMunte)) {
        throw ExceptieActiuneInvalida("Construire mina", "exista deja o mina pe acest munte");
    }
    if (!areUnitateInApropiere(idxFactiune, pozitieMunte, 1)) {
        throw ExceptieActiuneInvalida("Construire mina", "nu exista nicio unitate aliata langa munte");
    }

    Armata& factiune = factiuni[idxFactiune];
    const int costMina = 40;
    if (!factiune.cheltuieAur(costMina)) {
        throw ExceptieResurseInsuficiente("Aur", costMina, factiune.getAur());
    }

    if (!harta.plaseazaMina(pozitieMunte)) {
        throw ExceptieActiuneInvalida("Construire mina", "nu s-a putut plasa mina pe harta");
    }

    int distantaFataDeBaza = factiune.getBaza().distantaManhattan(pozitieMunte);
    int bonus = (distantaFataDeBaza <= 5) ? 4 : 2;
    factiune.cresteProductieMinerit(bonus);
    return true;
}

bool Joc::recruteazaInFactiune(std::size_t idxFactiune, std::size_t idxSablon) {
    if (idxFactiune >= factiuni.size()) {
        throw ExceptieActiuneInvalida("Recrutare", "index factiune invalid");
    }
    if (factiuni[idxFactiune].recruteazaUnitate(idxSablon)) {
        std::size_t ultimIdx = factiuni[idxFactiune].getNumarUnitati() - 1;
        const Unitate& u = factiuni[idxFactiune].getUnitate(ultimIdx);
        std::cout << fmt::format(">> Unitate recrutata: {} (Cost: {} aur)\n", u.getNume(), u.getCost());
        return true;
    }
    return false;
}

bool Joc::recruteazaMagInFactiune(std::size_t idxFactiune) {
    if (idxFactiune >= factiuni.size()) {
        throw ExceptieActiuneInvalida("Recrutare Mag", "index factiune invalid");
    }
    if (factiuni[idxFactiune].recruteazaMag()) {
        std::size_t ultimIdx = factiuni[idxFactiune].getNumarUnitati() - 1;
        const Unitate& u = factiuni[idxFactiune].getUnitate(ultimIdx);
        std::cout << fmt::format(">> Mag recrutat in armata: {} (Simbol: {})\n", u.getNume(), u.getSimbolVisual());
        return true;
    }
    return false;
}

bool Joc::incepeCercetareInFactiune(std::size_t idxFactiune, const std::string& idTech) {
    if (idxFactiune >= factiuni.size()) {
        throw ExceptieActiuneInvalida("Cercetare", "index factiune invalid");
    }
    if (!factiuni[idxFactiune].getArboreTehnologic().incepeCercetarea(idTech)) {
        throw ExceptieActiuneInvalida("Cercetare", "tehnologia nu poate fi cercetata acum (ID invalid sau cerinte neindeplinite)");
    }
    return true;
}

bool Joc::executaVindecareMag(std::size_t idxFactiune, std::size_t idxMag, std::size_t idxAliat) {
    if (!suntIndiciValizi(idxFactiune, idxMag) || !suntIndiciValizi(idxFactiune, idxAliat) || idxMag == idxAliat) {
        throw ExceptieActiuneInvalida("Vindecare Mag", "indici invalizi pentru vindecare");
    }
    auto* magPtr = dynamic_cast<Mag*>(&factiuni[idxFactiune].getUnitate(idxMag));
    if (!magPtr) {
        throw ExceptieActiuneInvalida("Vindecare Mag", "unitatea selectata nu este un Mag");
    }
    Unitate& aliat = factiuni[idxFactiune].getUnitate(idxAliat);
    if (!magPtr->vindeca(aliat)) {
        throw ExceptieActiuneInvalida("Vindecare Mag", "magul a actionat deja, aliatul are HP maxim sau este prea departe");
    }
    return true;
}

bool Joc::executaConversieMag(std::size_t idxFactiune, std::size_t idxMag, std::size_t idxInamic, std::size_t idxUnitInamica) {
    if (idxFactiune == idxInamic || !suntIndiciValizi(idxFactiune, idxMag) || !suntIndiciValizi(idxInamic, idxUnitInamica)) {
        throw ExceptieActiuneInvalida("Conversie Mag", "indici invalizi pentru conversie");
    }
    auto* magPtr = dynamic_cast<Mag*>(&factiuni[idxFactiune].getUnitate(idxMag));
    if (!magPtr) {
        throw ExceptieActiuneInvalida("Conversie Mag", "unitatea selectata nu este un Mag");
    }
    if (!factiuni[idxFactiune].getArboreTehnologic().areAbilitateConversie()) {
        throw ExceptieResurseInsuficiente("Tehnologia TECH_FILOZOFIE pentru conversie");
    }
    Unitate& tinta = factiuni[idxInamic].getUnitate(idxUnitInamica);

    if (!magPtr->converteste(tinta)) {
        throw ExceptieActiuneInvalida("Conversie Mag", "magul a actionat deja sau tinta nu este adiacenta");
    }

    std::unique_ptr<Unitate> unitateConvertita = factiuni[idxInamic].extrageUnitate(idxUnitInamica);
    if (unitateConvertita) {
        factiuni[idxFactiune].adaugaUnitate(std::move(unitateConvertita));
        return true;
    }
    return false;
}

void Joc::avanseazaTura() {
    turaCurenta++;
    vreme.actualizeaza(turaCurenta);
    for (auto& f : factiuni) {
        f.colecteazaVenit();
        f.avanseazaCercetare(40);
        f.reseteazaActiuniTrupe();
    }
}

bool Joc::esteJocTerminat() const {
    if (factiuni.size() < 2) {
        return false;
    }
    int factiuniActive = 0;
    for (const auto& f : factiuni) {
        if (f.areUnitatiVii()) {
            factiuniActive++;
        }
    }
    return factiuniActive <= 1;
}

int Joc::getCastigator() const {
    for (std::size_t i = 0; i < factiuni.size(); ++i) {
        if (factiuni[i].areUnitatiVii()) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

const Armata& Joc::getFactiune(std::size_t idxFactiune) const {
    if (idxFactiune >= factiuni.size()) {
        throw ExceptieActiuneInvalida("Selectare factiune", "index factiune in afara limitelor");
    }
    return factiuni[idxFactiune];
}

Armata& Joc::getFactiune(std::size_t idxFactiune) {
    if (idxFactiune >= factiuni.size()) {
        throw ExceptieActiuneInvalida("Selectare factiune", "index factiune in afara limitelor");
    }
    return factiuni[idxFactiune];
}

void Joc::afiseazaClasament() const {
    std::vector<Armata> copieClasament = factiuni;
    std::sort(copieClasament.begin(), copieClasament.end(), [](const Armata& a, const Armata& b) {
        return a.calculeazaScorPutere() > b.calculeazaScorPutere();
    });

    std::cout << "\n=== CLASAMENT PUTERE TRIBURI (Tura " << turaCurenta << ") ===\n";
    for (std::size_t i = 0; i < copieClasament.size(); ++i) {
        std::cout << fmt::format("{}. {} - Scor: {} (Aur: {}, Orase: {})\n",
                                 i + 1,
                                 copieClasament[i].getNume(),
                                 copieClasament[i].calculeazaScorPutere(),
                                 copieClasament[i].getAur(),
                                 copieClasament[i].getNumarOrase());
    }
}

void Joc::afiseazaHartaTactica() const {
    std::cout << "\n--- HARTA TACTICA (MAJUSCULE = Jucator 1, minuscule = Jucator 2 | S=Soldat, A=Arcas, M=Mag | . Campie, # Padure, ^ Munte, ~ Apa, $ Mina) ---\n  ";
    for (int x = 0; x < harta.getLatime(); ++x) {
        std::cout << x << ' ';
    }
    std::cout << '\n';

    for (int y = 0; y < harta.getInaltime(); ++y) {
        std::cout << y << ' ';
        for (int x = 0; x < harta.getLatime(); ++x) {
            Punct2D<int> p(x, y);
            char simbol = harta.areMina(p) ? '$' : Harta::getSimbolTeren(harta.getTeren(p));
            for (std::size_t f = 0; f < factiuni.size(); ++f) {
                for (std::size_t uIdx = 0; uIdx < factiuni[f].getNumarUnitati(); ++uIdx) {
                    const Unitate& u = factiuni[f].getUnitate(uIdx);
                    if (u.esteVie() && u.getPozitie() == p) {
                        std::string eticheta = u.getSimbolVisual();
                        char litera = '?';
                        if (eticheta.size() >= 2 && eticheta[0] == '[') {
                            litera = eticheta[1];
                        } else if (!eticheta.empty()) {
                            litera = eticheta[0];
                        }
                        unsigned char c = static_cast<unsigned char>(litera);
                        simbol = (f == 0) ? static_cast<char>(std::toupper(c))
                                          : static_cast<char>(std::tolower(c));
                    }
                }
            }
            std::cout << simbol << ' ';
        }
        std::cout << '\n';
    }
}

std::ostream& operator<<(std::ostream& os, const Joc& j) {
    os << "\n=== STARE JOC (Tura " << j.turaCurenta << ") ===\n";
    os << "Unitati active: " << Unitate::getUnitatiActive()
       << " | Total create: " << Unitate::getTotalUnitatiCreate() << "\n";
    os << j.vreme << "\n";
    os << j.harta;
    for (const auto& f : j.factiuni) {
        os << f;
    }
    return os;
}