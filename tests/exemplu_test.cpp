#include <iostream>
#include <memory>
#include <sstream>
#include <string>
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
    TEST_ASSERT(verificaAfisare(s));

    Arcas arcas("Arcas Test", 85, 24, 3, 45, Punct2D<int>(0, 2), 1, 6);
    TEST_ASSERT(arcas.calculeazaPutereAtac(1.0, 2) > arcas.calculeazaPutereAtac(1.0, 1));
    TEST_ASSERT(verificaAfisare(arcas));

    Mag mag("Mag Test", 80, 15, 2, 60, Punct2D<int>(1, 1), 1, 25, false);
    auto clonaMag = mag.cloneaza();
    TEST_ASSERT(clonaMag != nullptr);
    TEST_ASSERT(clonaMag->getViata() == mag.getViata());
    TEST_ASSERT(verificaAfisare(mag));
    TEST_ASSERT(Unitate::getUnitatiActive() >= 4);
    TEST_ASSERT(Unitate::getTotalUnitatiCreate() >= 4);

    Cavaler cav("Cavaler Test", 110, 24, 1, 55, Punct2D<int>(1, 2), 1, 8);
    TEST_ASSERT(cav.getSimbolVisual() == "/>");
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
    TEST_ASSERT(aIncarcata.incarcaTrupeInitiale());
    TEST_ASSERT(aIncarcata.getNumarUnitati() == 3U);
    TEST_ASSERT(aIncarcata.getCostMag() > 0);
    TEST_ASSERT(verificaAfisare(aIncarcata));

    Armata aDwarfs("Clanul Piticilor", "assets/dwarfs.json", 150, Punct2D<int>(0, 0), 1);
    TEST_ASSERT(aDwarfs.incarcaTrupeInitiale());
    TEST_ASSERT(aDwarfs.getNumarUnitati() == 3U);

    const Unitate& catapulta = aDwarfs.getUnitate(2);
    TEST_ASSERT(catapulta.getSimbolVisual() == "[C]");
    TEST_ASSERT(catapulta.calculeazaPutereAtac(1.0, 2) > catapulta.calculeazaPutereAtac(1.0, 1));
    TEST_ASSERT(verificaAfisare(catapulta));

    auto clonaCatapulta = catapulta.cloneaza();
    TEST_ASSERT(clonaCatapulta != nullptr);
    TEST_ASSERT(clonaCatapulta->getSimbolVisual() == "[C]");
    clonaCatapulta->primesteDaune(20);
    TEST_ASSERT(clonaCatapulta->getViata() < catapulta.getViata());

    TEST_ASSERT(aDwarfs.recruteazaUnitate(2));
    TEST_ASSERT(aDwarfs.getNumarUnitati() == 4U);

    bool prinsResurseMag = false;
    try {
        aIncarcata.recruteazaMag();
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

    Joc joc(harta, vreme);

    Armata a1("Imperiul 1", "assets/demons.json", 200, Punct2D<int>(0, 0), 1);
    Armata a2("Imperiul 2", "assets/dwarfs.json", 200, Punct2D<int>(0, 1), 2);
    a1.adaugaUnitate(std::make_unique<Soldat>("Luptator 1", 100, 25, 1, 40, Punct2D<int>(0, 0), 1, 5));
    a1.adaugaUnitate(std::make_unique<Mag>("Mag 1", 80, 15, 2, 60, Punct2D<int>(1, 0), 1, 25, false));
    a2.adaugaUnitate(std::make_unique<Arcas>("Arcas 2", 100, 20, 2, 40, Punct2D<int>(0, 1), 2, 5));

    joc.adaugaFactiune(a1);
    joc.adaugaFactiune(a2);
    TEST_ASSERT(verificaAfisare(joc));

    TEST_ASSERT(joc.executaAtac(0, 0, 1, 0) == true);

    bool prinsAlDoileaAtac = false;
    try {
        joc.executaAtac(0, 0, 1, 0);
    } catch (const ExceptieActiuneInvalida&) {
        prinsAlDoileaAtac = true;
    }
    TEST_ASSERT(prinsAlDoileaAtac);

    joc.getFactiune(0).getUnitate(0).primesteDaune(30);
    TEST_ASSERT(joc.executaVindecareMag(0, 1, 0) == true);

    bool prinsNonMag = false;
    try {
        joc.executaVindecareMag(0, 0, 1);
    } catch (const ExceptieActiuneInvalida&) {
        prinsNonMag = true;
    }
    TEST_ASSERT(prinsNonMag);

    Punct2D<int> pozMunte(3, 4);
    joc.getFactiune(0).adaugaUnitate(std::make_unique<Soldat>("Miner", 100, 10, 1, 30, pozMunte, 1, 3));

    TEST_ASSERT(joc.construiesteMina(0, pozMunte) == true);

    bool prinsADouaMina = false;
    try {
        joc.construiesteMina(0, pozMunte);
    } catch (const ExceptieActiuneInvalida&) {
        prinsADouaMina = true;
    }
    TEST_ASSERT(prinsADouaMina);

    joc.avanseazaTura();
    TEST_ASSERT(!joc.esteJocTerminat());

    std::cout << "Toate testele de regresie si reguli de joc au trecut cu succes!\n";
    return 0;
}