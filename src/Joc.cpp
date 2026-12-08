#include "Joc.h"
#include "Exceptii.h"
#include "Mag.h"
#include <algorithm>
#include <cctype>
#include <utility>
#include <fmt/core.h>

Joc::Joc(const Harta& hartaJoc, const Vreme& vremeInitiala, const std::string& fisierConfig)
    : harta(hartaJoc),
      vreme(vremeInitiala),
      config(fisierConfig),
      factiuni(),
      proprietariBaze(),
      turaCurenta(1) {}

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

bool Joc::estePozitieOcupata(const Punct2D<int>& p) const {
    for (const auto& f : factiuni) {
        if (f.areUnitateLa(p)) {
            return true;
        }
    }
    return false;
}

std::vector<Punct2D<int>> Joc::colecteazaPozitiiInamice(std::size_t idxFactiune) const {
    std::vector<Punct2D<int>> pozitiiInamice;
    for (std::size_t f = 0; f < factiuni.size(); ++f) {
        if (f == idxFactiune) {
            continue;
        }
        for (std::size_t i = 0; i < factiuni[f].getNumarUnitati(); ++i) {
            const Unitate& u = factiuni[f].getUnitate(i);
            if (u.esteVie()) {
                pozitiiInamice.push_back(u.getPozitie());
            }
        }
    }
    return pozitiiInamice;
}

std::string Joc::verificaAsediuBaza(std::size_t idxFactiune, const Punct2D<int>& pozitie) const {
    for (std::size_t i = 0; i < factiuni.size(); ++i) {
        if (factiuni[i].getBaza() == pozitie && proprietariBaze[i] != static_cast<int>(idxFactiune)) {
            return fmt::format(">> {} asediaza baza factiunii {}! (va fi cucerita la avansarea turei daca rezista)",
                               factiuni[idxFactiune].getNume(),
                               factiuni[i].getNume());
        }
    }
    return "";
}

std::vector<std::string> Joc::actualizeazaCuceririBaze() {
    std::vector<std::string> evenimente;
    for (std::size_t i = 0; i < factiuni.size(); ++i) {
        const Punct2D<int>& coordBaza = factiuni[i].getBaza();
        for (std::size_t f = 0; f < factiuni.size(); ++f) {
            if (proprietariBaze[i] != static_cast<int>(f) && factiuni[f].areUnitateLa(coordBaza)) {
                proprietariBaze[i] = static_cast<int>(f);
                evenimente.push_back(fmt::format(">> {} a cucerit baza factiunii {}!",
                                                 factiuni[f].getNume(),
                                                 factiuni[i].getNume()));
                break;
            }
        }
    }
    return evenimente;
}

int Joc::getCastigatorPrinCucerire() const {
    if (factiuni.size() < 2 || proprietariBaze.size() != factiuni.size()) {
        return -1;
    }
    int primulProprietar = proprietariBaze[0];
    for (std::size_t i = 1; i < proprietariBaze.size(); ++i) {
        if (proprietariBaze[i] != primulProprietar) {
            return -1;
        }
    }
    return primulProprietar;
}

void Joc::adaugaFactiune(const Armata& armataNoua) {
    int idNou = static_cast<int>(factiuni.size());
    factiuni.push_back(armataNoua);
    proprietariBaze.push_back(idNou);
    factiuni.back().setIdFactiune(idNou);
    factiuni.back().sincronizeazaTehnologiiPeTrupe();
}

std::string Joc::deplaseazaUnitate(std::size_t idxFactiune, std::size_t idxUnitate, const Punct2D<int>& destinatie) {
    if (!suntIndiciValizi(idxFactiune, idxUnitate)) {
        throw ExceptieActiuneInvalida("Deplasare", "index de factiune sau unitate invalid");
    }
    if (!harta.esteAccesibil(destinatie)) {
        throw ExceptieActiuneInvalida("Deplasare", "destinatia este in afara hartii sau pe apa");
    }
    if (estePozitieOcupata(destinatie)) {
        throw ExceptieActiuneInvalida("Deplasare", "destinatia este deja ocupata de o alta unitate");
    }

    Unitate& u = factiuni[idxFactiune].getUnitate(idxUnitate);
    if (!u.sePoateDeplasa()) {
        throw ExceptieActiuneInvalida("Deplasare", "unitatea s-a deplasat deja in aceasta tura");
    }

    std::vector<Punct2D<int>> pozitiiInamice = colecteazaPozitiiInamice(idxFactiune);
    int costTraseu = harta.calculeazaCostTraseuMinim(u.getPozitie(), destinatie, pozitiiInamice);
    int costTotal = costTraseu + vreme.getCostSuplimentarMiscare();

    if (costTraseu < 0 || costTotal > config.getBugetMiscare()) {
        throw ExceptieActiuneInvalida("Deplasare", "destinatia depaseste bugetul de miscare sau traseul este blocat");
    }

    u.deplaseazaLa(destinatie);
    std::string mesaj = fmt::format(">> {} s-a deplasat la ({}, {}) [cost traseu: {}].",
                                    u.getNume(), destinatie.getX(), destinatie.getY(), costTotal);
    std::string mesajAsediu = verificaAsediuBaza(idxFactiune, destinatie);
    if (!mesajAsediu.empty()) {
        mesaj += "\n" + mesajAsediu;
    }
    return mesaj;
}

std::string Joc::executaAtac(std::size_t idxAtacator, std::size_t idxUnitAtac, std::size_t idxTinta, std::size_t idxUnitTinta) {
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
    int dauneFinale = std::max(config.getDauneMinime(), putere - aparare);

    int viataInainte = tinta.getViata();
    tinta.primesteDaune(dauneFinale);
    int dauneReale = viataInainte - tinta.getViata();

    atacator.castigaXP(config.getXpAtac());
    atacator.marcheazaActionat();
    std::string mesaj = fmt::format(">> {} a atacat {} provocand {} daune!", atacator.getNume(), tinta.getNume(), dauneReale);
    factiuni[idxTinta].eliminaUnitatiInvinse();
    return mesaj;
}

void Joc::construiesteMina(std::size_t idxFactiune, const Punct2D<int>& pozitieMunte) {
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
    const int costMina = config.getCostMina();
    if (!factiune.cheltuieAur(costMina)) {
        throw ExceptieResurseInsuficiente("Aur", costMina, factiune.getAur());
    }

    if (!harta.plaseazaMina(pozitieMunte)) {
        throw ExceptieActiuneInvalida("Construire mina", "nu s-a putut plasa mina pe harta");
    }

    int distantaFataDeBaza = factiune.getBaza().distantaManhattan(pozitieMunte);
    int bonus = (distantaFataDeBaza <= config.getDistantaMinaApropiata())
                    ? config.getBonusMinaApropiata()
                    : config.getBonusMinaIndepartata();
    factiune.cresteProductieMinerit(bonus);
}

std::string Joc::recruteazaInFactiune(std::size_t idxFactiune, std::size_t idxSablon) {
    if (idxFactiune >= factiuni.size()) {
        throw ExceptieActiuneInvalida("Recrutare", "index factiune invalid");
    }
    if (proprietariBaze[idxFactiune] != static_cast<int>(idxFactiune)) {
        throw ExceptieActiuneInvalida("Recrutare", "baza factiunii a fost cucerita");
    }
    if (estePozitieOcupata(factiuni[idxFactiune].getBaza())) {
        throw ExceptieActiuneInvalida("Recrutare", "baza este deja ocupata de o unitate");
    }

    factiuni[idxFactiune].recruteazaUnitate(idxSablon);
    std::size_t ultimIdx = factiuni[idxFactiune].getNumarUnitati() - 1;
    const Unitate& u = factiuni[idxFactiune].getUnitate(ultimIdx);
    return fmt::format(">> Unitate recrutata: {} {} (Cost: {} aur)",
                       u.getSimbolVisual(), u.getNume(), u.getCost());
}

void Joc::incepeCercetareInFactiune(std::size_t idxFactiune, const std::string& idTech) {
    if (idxFactiune >= factiuni.size()) {
        throw ExceptieActiuneInvalida("Cercetare", "index factiune invalid");
    }
    if (!factiuni[idxFactiune].getArboreTehnologic().incepeCercetarea(idTech)) {
        throw ExceptieActiuneInvalida("Cercetare", "tehnologia nu poate fi cercetata acum (ID invalid sau cerinte neindeplinite)");
    }
}

void Joc::executaVindecareMag(std::size_t idxFactiune, std::size_t idxMag, std::size_t idxAliat) {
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
}

void Joc::executaConversieMag(std::size_t idxFactiune, std::size_t idxMag, std::size_t idxInamic, std::size_t idxUnitInamica) {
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
        throw ExceptieActiuneInvalida("Conversie Mag", "magul a actionat sau s-a deplasat deja, ori tinta nu este adiacenta");
    }

    std::unique_ptr<Unitate> unitateConvertita = factiuni[idxInamic].extrageUnitate(idxUnitInamica);
    factiuni[idxFactiune].adaugaUnitate(std::move(unitateConvertita));
}

std::vector<std::string> Joc::avanseazaTura() {
    std::vector<std::string> evenimente = actualizeazaCuceririBaze();
    turaCurenta++;
    vreme.actualizeaza(turaCurenta);
    for (auto& f : factiuni) {
        f.colecteazaVenit();
        f.avanseazaCercetare(config.getStiintaPeTura());
        f.reseteazaActiuniTrupe();
    }
    return evenimente;
}

bool Joc::esteJocTerminat() const {
    if (factiuni.size() < 2) {
        return false;
    }
    if (getCastigatorPrinCucerire() != -1 || turaCurenta > config.getLimitaTure()) {
        return true;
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
    int castigatorCucerire = getCastigatorPrinCucerire();
    if (castigatorCucerire != -1) {
        return castigatorCucerire;
    }

    int factiuniActive = 0;
    int ultimActiv = -1;
    for (std::size_t i = 0; i < factiuni.size(); ++i) {
        if (factiuni[i].areUnitatiVii()) {
            factiuniActive++;
            ultimActiv = static_cast<int>(i);
        }
    }
    if (factiuniActive == 1) {
        return ultimActiv;
    }

    if (turaCurenta > config.getLimitaTure() && !factiuni.empty()) {
        std::size_t idxMaxim = 0;
        int scorMaxim = factiuni[0].calculeazaScorPutere();
        for (std::size_t i = 1; i < factiuni.size(); ++i) {
            int scor = factiuni[i].calculeazaScorPutere();
            if (scor > scorMaxim) {
                scorMaxim = scor;
                idxMaxim = i;
            }
        }
        return static_cast<int>(idxMaxim);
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
    std::vector<const Armata*> clasament;
    clasament.reserve(factiuni.size());
    for (const auto& f : factiuni) {
        clasament.push_back(&f);
    }
    std::sort(clasament.begin(), clasament.end(), [](const Armata* a, const Armata* b) {
        return a->calculeazaScorPutere() > b->calculeazaScorPutere();
    });

    std::cout << "\n=== CLASAMENT PUTERE TRIBURI (Tura " << turaCurenta << ") ===\n";
    for (std::size_t i = 0; i < clasament.size(); ++i) {
        std::cout << fmt::format("{}. {} - Scor: {} (Aur: {}, Orase: {})\n",
                                 i + 1,
                                 clasament[i]->getNume(),
                                 clasament[i]->calculeazaScorPutere(),
                                 clasament[i]->getAur(),
                                 clasament[i]->getNumarOrase());
    }
}

void Joc::afiseazaHartaTactica() const {
    std::cout << "\n--- HARTA TACTICA (MAJUSCULE = Jucator 1, minuscule = Jucator 2 | S=Soldat, A=Arcas, K=Cavaler, M=Mag, C=Catapulta | . Campie, # Padure, ^ Munte, ~ Apa, $ Mina) ---\n   ";
    for (int x = 0; x < harta.getLatime(); ++x) {
        std::cout << fmt::format("{:>2} ", x);
    }
    std::cout << '\n';

    for (int y = 0; y < harta.getInaltime(); ++y) {
        std::cout << fmt::format("{:>2} ", y);
        for (int x = 0; x < harta.getLatime(); ++x) {
            Punct2D<int> p(x, y);
            char simbol = harta.areMina(p) ? '$' : Harta::getSimbolTeren(harta.getTeren(p));
            for (std::size_t f = 0; f < factiuni.size(); ++f) {
                for (std::size_t uIdx = 0; uIdx < factiuni[f].getNumarUnitati(); ++uIdx) {
                    const Unitate& u = factiuni[f].getUnitate(uIdx);
                    if (u.esteVie() && u.getPozitie() == p) {
                        unsigned char litera = static_cast<unsigned char>(u.getLiteraHarta());
                        simbol = (f == 0) ? static_cast<char>(std::toupper(litera))
                                          : static_cast<char>(std::tolower(litera));
                    }
                }
            }
            std::cout << fmt::format("{:>2} ", simbol);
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