#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <nlohmann/json.hpp>
#include "ArboreTehnologic.h"
#include "Arcas.h"
#include "Armata.h"
#include "Cavaler.h"
#include "Exceptii.h"
#include "Harta.h"
#include "Joc.h"
#include "Mag.h"
#include "Punct2D.h"
#include "Soldat.h"
#include "Tehnologie.h"
#include "Unitate.h"
#include "Vreme.h"
#include"ConfigJoc.h"

#define TEST_ASSERT(expr)                                                            \
    if (!(expr)) {                                                                   \
        std::cerr << "Test esuat la linia " << __LINE__ << " -> " << #expr << "\n";  \
        return 1;                                                                    \
    }

int main() {
    auto verificaAfisare = [](const auto& obiect) {
        std::ostringstream oss;
        oss << obiect;
        return !oss.str().empty();
    };

    Punct2D<int> p1(0, 0);
    TEST_ASSERT(verificaAfisare(p1));

    Soldat s("Soldat", 100, 20, 1, 50, p1, 1, 5);
    s.primesteDaune(30);
    TEST_ASSERT(s.getViata() == 75);
    TEST_ASSERT(s.getSimbolVisual() == "[S]");
    TEST_ASSERT(s.getLiteraHarta() == 'S');
    TEST_ASSERT(verificaAfisare(s));

    Arcas arcas("Arcas Test", 85, 24, 3, 45, Punct2D<int>(0, 2), 1, 6);
    TEST_ASSERT(arcas.calculeazaPutereAtac(1.0, 2) > arcas.calculeazaPutereAtac(1.0, 1));
    TEST_ASSERT(arcas.getLiteraHarta() == 'A');
    TEST_ASSERT(verificaAfisare(arcas));

    Mag mag("Mag Test", 80, 15, 2, 60, Punct2D<int>(1, 1), 1, 25, true);
    auto clonaMag = mag.cloneaza();
    TEST_ASSERT(clonaMag != nullptr);
    TEST_ASSERT(clonaMag->getViata() == mag.getViata());
    TEST_ASSERT(mag.getLiteraHarta() == 'M');
    TEST_ASSERT(verificaAfisare(mag));
    TEST_ASSERT(Unitate::getUnitatiActive() >= 4);
    TEST_ASSERT(Unitate::getTotalUnitatiCreate() >= 4);

    // Regula distanta consistenta (Manhattan): Mag la (1,1) nu poate converti diagonal la (0,0)
    Soldat inamicDiagonal("Diagonal", 100, 20, 1, 40, Punct2D<int>(0, 0), 2, 5);
    TEST_ASSERT(!mag.converteste(inamicDiagonal));

    // Echilibrare Mag: nu poate converti dupa deplasare in aceeasi tura, iar tinta convertita nu poate actiona imediat
    Soldat inamicAdiacent("Adiacent", 100, 20, 1, 40, Punct2D<int>(2, 2), 2, 5);
    mag.deplaseazaLa(Punct2D<int>(2, 1));
    TEST_ASSERT(!mag.converteste(inamicAdiacent));
    mag.reseteazaActiuniTura();
    TEST_ASSERT(mag.converteste(inamicAdiacent));
    TEST_ASSERT(inamicAdiacent.getIdJucator() == mag.getIdJucator());
    TEST_ASSERT(!inamicAdiacent.poateActiona());

    Cavaler cav("Cavaler Test", 110, 24, 1, 55, Punct2D<int>(1, 2), 1, 8);
    TEST_ASSERT(cav.getSimbolVisual() == "/>");
    TEST_ASSERT(cav.getLiteraHarta() == 'K');
    TEST_ASSERT(cav.calculeazaPutereAtac(1.0, 1) == 32);
    TEST_ASSERT(cav.calculeazaPutereAtac(1.0, 2) == 24);
    auto clonaCav = cav.cloneaza();
    TEST_ASSERT(clonaCav != nullptr);
    TEST_ASSERT(clonaCav->getViata() == cav.getViata());
    TEST_ASSERT(verificaAfisare(cav));

    bool prinsDateInvalide = false;
    try {
        ArboreTehnologic arboreInvalid("assets/fisier_inexistent.json");
    } catch (const ExceptieDateJoc&) {
        prinsDateInvalide = true;
    }
    TEST_ASSERT(prinsDateInvalide);

    bool prinsUnitateInvalida = false;
    try {
        Soldat invalid("", -10, 10, 1, 20, p1, 1, 2);
    } catch (const ExceptieDateJoc&) {
        prinsUnitateInvalida = true;
    }
    TEST_ASSERT(prinsUnitateInvalida);

    bool prinsTipNecunoscut = false;
    try {
        nlohmann::json jsonTipInvalid = {
            {"tip", "dragon"},
            {"nume", "Dragon Test"},
            {"viata", 100},
            {"atac", 25},
            {"raza", 1},
            {"cost", 60}
        };
        auto uInvalida = Unitate::creeazaDinJson(jsonTipInvalid, p1, 1);
        (void)uInvalida;
    } catch (const ExceptieDateJoc&) {
        prinsTipNecunoscut = true;
    }
    TEST_ASSERT(prinsTipNecunoscut);

    bool prinsCampLipsa = false;
    try {
        nlohmann::json jsonIncomplet = {
            {"tip", "soldat"},
            {"nume", "Soldat Incomplet"}
        };
        auto uIncompleta = Unitate::creeazaDinJson(jsonIncomplet, p1, 1);
        (void)uIncompleta;
    } catch (const ExceptieDateJoc&) {
        prinsCampLipsa = true;
    }
    TEST_ASSERT(prinsCampLipsa);

    Tehnologie techTest("TECH_TEST", "Test", 40);
    TEST_ASSERT(verificaAfisare(techTest));

    ArboreTehnologic arboreParam("assets/tehnologii.json");
    TEST_ASSERT(arboreParam.poateFiCercetata("TECH_CATARARE"));
    TEST_ASSERT(verificaAfisare(arboreParam));

    ArboreTehnologic arbore;
    TEST_ASSERT(arbore.initializeazaArborePolytopia());
    TEST_ASSERT(arbore.incepeCercetarea("TECH_CATARARE"));

    arbore.proceseazaTura(50);
    TEST_ASSERT(arbore.esteTehnologieDeblocata("TECH_CATARARE"));

    arbore.echipeazaUnitate(s);
    int razaDupaPrimaEchipare = s.getRaza();
    int viataMaxDupaPrimaEchipare = s.getViataMaxima();

    arbore.echipeazaUnitate(s);
    TEST_ASSERT(s.getRaza() == razaDupaPrimaEchipare);
    TEST_ASSERT(s.getViataMaxima() == viataMaxDupaPrimaEchipare);

    Armata aIncarcata("Legiunea Test", "assets/demons.json", 150, Punct2D<int>(0, 0), 1);
    aIncarcata.incarcaTrupeInitiale();
    TEST_ASSERT(aIncarcata.getNumarUnitati() == 3U);
    TEST_ASSERT(aIncarcata.getNumarSabloane() == 4U);
    TEST_ASSERT(aIncarcata.sablonNecesitaTehnologie(3));
    TEST_ASSERT(aIncarcata.getSablon(3).getCost() > 0);
    TEST_ASSERT(verificaAfisare(aIncarcata));

    Armata aOrcs("Hoarda Orcilor", "assets/orcs.json", 150, Punct2D<int>(0, 0), 1);
    aOrcs.incarcaTrupeInitiale();
    TEST_ASSERT(aOrcs.getNumarUnitati() == 3U);
    TEST_ASSERT(aOrcs.getUnitate(0).getNume() == "Orc Razboinic");

    Armata aDwarfs("Clanul Piticilor", "assets/dwarfs.json", 200, Punct2D<int>(0, 0), 1);
    aDwarfs.incarcaTrupeInitiale();
    TEST_ASSERT(aDwarfs.getNumarUnitati() == 3U);

    const Unitate& catapulta = aDwarfs.getUnitate(2);
    TEST_ASSERT(catapulta.getSimbolVisual() == "[C]");
    TEST_ASSERT(catapulta.getLiteraHarta() == 'C');
    TEST_ASSERT(catapulta.calculeazaPutereAtac(1.0, 2) > catapulta.calculeazaPutereAtac(1.0, 1));
    TEST_ASSERT(verificaAfisare(catapulta));

    auto clonaCatapulta = catapulta.cloneaza();
    TEST_ASSERT(clonaCatapulta != nullptr);
    TEST_ASSERT(clonaCatapulta->getSimbolVisual() == "[C]");
    clonaCatapulta->primesteDaune(20);
    TEST_ASSERT(clonaCatapulta->getViata() < catapulta.getViata());

    // Regula Polytopia 1: nu se poate recruta cat timp baza (0, 0) este ocupata
    bool prinsBazaOcupata = false;
    try {
        aDwarfs.recruteazaUnitate(2);
    } catch (const ExceptieActiuneInvalida&) {
        prinsBazaOcupata = true;
    }
    TEST_ASSERT(prinsBazaOcupata);

    // Eliberam baza (0, 0) -> acum recrutarea trebuie sa reuseasca
    aDwarfs.getUnitate(0).deplaseazaLa(Punct2D<int>(1, 0));
    aDwarfs.recruteazaUnitate(2);
    TEST_ASSERT(aDwarfs.getNumarUnitati() == 4U);
    TEST_ASSERT(aDwarfs.aRecrutatInTuraCurenta());

    // Regula Polytopia 2: o singura recrutare pe tura, chiar daca baza se elibereaza din nou
    aDwarfs.getUnitate(3).deplaseazaLa(Punct2D<int>(1, 1));
    bool prinsADouaRecrutare = false;
    try {
        aDwarfs.recruteazaUnitate(0);
    } catch (const ExceptieActiuneInvalida&) {
        prinsADouaRecrutare = true;
    }
    TEST_ASSERT(prinsADouaRecrutare);

    // La resetarea turei se poate recruta din nou
    aDwarfs.reseteazaActiuniTrupe();
    TEST_ASSERT(!aDwarfs.aRecrutatInTuraCurenta());

    // Sablonul 3 (Mag) necesita tehnologie
    bool prinsResurseMag = false;
    try {
        aIncarcata.recruteazaUnitate(3);
    } catch (const ExceptieResurseInsuficiente&) {
        prinsResurseMag = true;
    }
    TEST_ASSERT(prinsResurseMag);

    Armata aOriginal("Imperiul Original", "assets/demons.json", 200, Punct2D<int>(0, 0), 1);
    aOriginal.adaugaUnitate(std::make_unique<Soldat>("Luptator", 100, 20, 1, 40, Punct2D<int>(0, 0), 1, 0));
    aOriginal.adaugaUnitate(std::make_unique<Mag>("Mag Original", 80, 15, 2, 60, Punct2D<int>(0, 1), 1, 25, false));

    const int viataInitiala0 = aOriginal.getUnitate(0).getViata();
    const int viataInitiala1 = aOriginal.getUnitate(1).getViata();

    Armata aCopie(aOriginal);
    TEST_ASSERT(aCopie.getNumarUnitati() == aOriginal.getNumarUnitati());
    aCopie.getUnitate(0).primesteDaune(40);
    TEST_ASSERT(aOriginal.getUnitate(0).getViata() == viataInitiala0);
    TEST_ASSERT(aCopie.getUnitate(0).getViata() == viataInitiala0 - 40);

    Armata aAtribuita("Temporar", "assets/dwarfs.json", 50, Punct2D<int>(2, 2), 2);
    aAtribuita = aOriginal;
    TEST_ASSERT(aAtribuita.getNume() == "Imperiul Original");
    TEST_ASSERT(aAtribuita.getNumarUnitati() == 2U);
    aAtribuita.getUnitate(1).primesteDaune(20);
    TEST_ASSERT(aOriginal.getUnitate(1).getViata() == viataInitiala1);

    int aurInainte = aCopie.getAur();
    aCopie.colecteazaVenit();
    TEST_ASSERT(aCopie.getAur() > aurInainte);
    TEST_ASSERT(aCopie.cheltuieAur(25));

    Harta harta(8, 8, TipBiom::TEMPERAT);
    Vreme vreme(TipVreme::SENIN, 1);
    TEST_ASSERT(verificaAfisare(harta));
    TEST_ASSERT(verificaAfisare(vreme));

    // Regula Vreme: pe orice tura (1..50), o unitate trebuie sa poata face cel putin un pas pe campie (cost 1)
    Vreme vremeSimulare(TipVreme::SENIN, 1);
    for (int tura = 1; tura <= 50; ++tura) {
        vremeSimulare.actualizeaza(tura);
        TEST_ASSERT(1 + vremeSimulare.getCostSuplimentarMiscare() <= 6);
    }

    ConfigJoc cfg("assets/config.json");
    TEST_ASSERT(cfg.getBugetMiscare() == 6);
    TEST_ASSERT(cfg.getLimitaTure() == 30);
    TEST_ASSERT(verificaAfisare(cfg));

    bool prinsConfigInvalid = false;
    try {
        ConfigJoc cfgInvalid("assets/config_inexistent.json");
    } catch (const ExceptieDateJoc&) {
        prinsConfigInvalid = true;
    }
    TEST_ASSERT(prinsConfigInvalid);

    // Regula Dijkstra: (0,0) -> (1,0) [Campie: 1] -> (2,0) [Padure: 2] = cost total 3
    TEST_ASSERT(harta.getTeren(Punct2D<int>(2, 0)) == TipTeren::PADURE);
    TEST_ASSERT(harta.calculeazaCostTraseuMinim(Punct2D<int>(0, 0), Punct2D<int>(2, 0)) == 3);
    TEST_ASSERT(!harta.existaTraseuAccesibil(Punct2D<int>(0, 0), Punct2D<int>(2, 0), 2));
    TEST_ASSERT(harta.existaTraseuAccesibil(Punct2D<int>(0, 0), Punct2D<int>(2, 0), 3));

    Joc joc(harta, vreme);

    Armata a1("Imperiul 1", "assets/demons.json", 200, Punct2D<int>(0, 0), 1);
    Armata a2("Imperiul 2", "assets/dwarfs.json", 200, Punct2D<int>(0, 1), 2);
    a1.adaugaUnitate(std::make_unique<Soldat>("Luptator 1", 100, 25, 1, 40, Punct2D<int>(0, 0), 1, 5));
    a1.adaugaUnitate(std::make_unique<Mag>("Mag 1", 80, 15, 2, 60, Punct2D<int>(1, 0), 1, 25, false));
    a2.adaugaUnitate(std::make_unique<Arcas>("Arcas 2", 100, 20, 2, 40, Punct2D<int>(0, 1), 2, 5));

    joc.adaugaFactiune(a1);
    joc.adaugaFactiune(a2);
    TEST_ASSERT(joc.getFactiune(0).getUnitate(0).getIdJucator() == 0);
    TEST_ASSERT(joc.getFactiune(1).getUnitate(0).getIdJucator() == 1);
    TEST_ASSERT(verificaAfisare(joc));

    // Nu te poti deplasa pe un tile ocupat de alta unitate
    bool prinsTileOcupat = false;
    try {
        joc.deplaseazaUnitate(0, 0, Punct2D<int>(1, 0));
    } catch (const ExceptieActiuneInvalida&) {
        prinsTileOcupat = true;
    }
    TEST_ASSERT(prinsTileOcupat);

    joc.executaAtac(0, 0, 1, 0);
    TEST_ASSERT(joc.getFactiune(1).getUnitate(0).getViata() < 100);

    bool prinsAlDoileaAtac = false;
    try {
        joc.executaAtac(0, 0, 1, 0);
    } catch (const ExceptieActiuneInvalida&) {
        prinsAlDoileaAtac = true;
    }
    TEST_ASSERT(prinsAlDoileaAtac);

    joc.getFactiune(0).getUnitate(0).primesteDaune(30);
    int viataRanit = joc.getFactiune(0).getUnitate(0).getViata();
    joc.executaVindecareMag(0, 1, 0);
    TEST_ASSERT(joc.getFactiune(0).getUnitate(0).getViata() > viataRanit);

    bool prinsNonMag = false;
    try {
        joc.executaVindecareMag(0, 0, 1);
    } catch (const ExceptieActiuneInvalida&) {
        prinsNonMag = true;
    }
    TEST_ASSERT(prinsNonMag);

    Punct2D<int> pozMunte(3, 4);
    joc.getFactiune(0).adaugaUnitate(std::make_unique<Soldat>("Miner", 100, 10, 1, 30, pozMunte, 1, 3));

    int aurInainteMina = joc.getFactiune(0).getAur();
    joc.construiesteMina(0, pozMunte);
    TEST_ASSERT(joc.getFactiune(0).getAur() == aurInainteMina - 40);

    bool prinsADouaMina = false;
    try {
        joc.construiesteMina(0, pozMunte);
    } catch (const ExceptieActiuneInvalida&) {
        prinsADouaMina = true;
    }
    TEST_ASSERT(prinsADouaMina);

    joc.avanseazaTura();
    TEST_ASSERT(!joc.esteJocTerminat());

    // Regula Polytopia la traseu: inamicul pe (1,0) forteaza ocolire de la cost 3 la cost 5
    TEST_ASSERT(harta.calculeazaCostTraseuMinim(Punct2D<int>(0, 0), Punct2D<int>(2, 0), {Punct2D<int>(1, 0)}) == 5);

    // Regula Domination (stil Polytopia): asediu 1 tura + blocare de catre inamici vs. trecere prin aliati
    Joc jocCucerire(harta, vreme);
    Armata cuceritor("Cuceritor", "assets/orcs.json", 150, Punct2D<int>(0, 0), 1);
    Armata aparator("Aparator", "assets/elves.json", 150, Punct2D<int>(2, 1), 2);
    cuceritor.adaugaUnitate(std::make_unique<Soldat>("Orc Atacator", 130, 28, 1, 45, Punct2D<int>(0, 0), 1, 3));
    cuceritor.adaugaUnitate(std::make_unique<Soldat>("Orc Aliat", 130, 28, 1, 45, Punct2D<int>(1, 0), 1, 3));
    aparator.adaugaUnitate(std::make_unique<Arcas>("Arcas Retras", 85, 24, 2, 45, Punct2D<int>(2, 2), 2, 8));

    jocCucerire.adaugaFactiune(cuceritor);
    jocCucerire.adaugaFactiune(aparator);
    TEST_ASSERT(!jocCucerire.esteJocTerminat());

    // Unitatea 0 trece prin aliatul de pe (1,0) ca sa ajunga pe baza inamica (2,1)
    jocCucerire.deplaseazaUnitate(0, 0, Punct2D<int>(2, 1));
    TEST_ASSERT(jocCucerire.getFactiune(0).getUnitate(0).getPozitie() == Punct2D<int>(2, 1));
    // Asediul a inceput, dar jocul NU s-a terminat inca (aparatorul are 1 tura de reactie)
    TEST_ASSERT(!jocCucerire.esteJocTerminat());

    // Daca unitatea ramane vie pe baza inamica pana la avansarea turei, baza este cucerita
    jocCucerire.avanseazaTura();
    TEST_ASSERT(jocCucerire.getFactiune(1).areUnitatiVii());
    TEST_ASSERT(jocCucerire.esteJocTerminat());
    TEST_ASSERT(jocCucerire.getCastigator() == 0);

    bool prinsRecrutareBazaCucerita = false;
    try {
        jocCucerire.recruteazaInFactiune(1, 0);
    } catch (const ExceptieActiuneInvalida&) {
        prinsRecrutareBazaCucerita = true;
    }
    TEST_ASSERT(prinsRecrutareBazaCucerita);

    // Inamicii blocheaza complet iesirea din coltul (0,0) daca ocupa (1,0) si (0,1)
    Joc jocBlocat(harta, vreme);
    Armata blocat("Blocat", "assets/orcs.json", 150, Punct2D<int>(0, 0), 1);
    Armata gardieni("Gardieni", "assets/dwarfs.json", 150, Punct2D<int>(5, 5), 2);
    blocat.adaugaUnitate(std::make_unique<Soldat>("Izolat", 100, 20, 1, 40, Punct2D<int>(0, 0), 1, 3));
    gardieni.adaugaUnitate(std::make_unique<Soldat>("Gardian 1", 100, 20, 1, 40, Punct2D<int>(1, 0), 2, 3));
    gardieni.adaugaUnitate(std::make_unique<Soldat>("Gardian 2", 100, 20, 1, 40, Punct2D<int>(0, 1), 2, 3));
    jocBlocat.adaugaFactiune(blocat);
    jocBlocat.adaugaFactiune(gardieni);

    bool prinsTraseuBlocatInamici = false;
    try {
        jocBlocat.deplaseazaUnitate(0, 0, Punct2D<int>(2, 0));
    } catch (const ExceptieActiuneInvalida&) {
        prinsTraseuBlocatInamici = true;
    }
    TEST_ASSERT(prinsTraseuBlocatInamici);

    std::cout << "Toate testele de regresie si reguli de joc au trecut cu succes!\n";
    return 0;
}