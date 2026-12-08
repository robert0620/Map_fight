#include <exception>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <nlohmann/json.hpp>
#include "ArboreTehnologic.h"
#include "Armata.h"
#include "Exceptii.h"
#include "Harta.h"
#include "Joc.h"
#include "Punct2D.h"
#include "Unitate.h"
#include "Vreme.h"

static bool citesteInt(int& valoare) {
    while (!(std::cin >> valoare)) {
        if (std::cin.eof()) {
            return false;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << ">> Valoare invalida. Introdu un numar intreg: ";
    }
    return true;
}

static bool citesteSizeT(std::size_t& valoare) {
    int temp = 0;
    while (true) {
        if (!citesteInt(temp)) {
            return false;
        }
        if (temp >= 0) {
            valoare = static_cast<std::size_t>(temp);
            return true;
        }
        std::cout << ">> Valoare invalida. Introdu un numar nenegativ: ";
    }
}

static bool citesteCoordonate(int& x, int& y) {
    return citesteInt(x) && citesteInt(y);
}

static std::size_t gasesteUnitateLa(const Armata& armata, const Punct2D<int>& poz, const std::string& context) {
    for (std::size_t i = 0; i < armata.getNumarUnitati(); ++i) {
        const Unitate& u = armata.getUnitate(i);
        if (u.esteVie() && u.getPozitie() == poz) {
            return i;
        }
    }
    throw ExceptieActiuneInvalida(context, "nu exista nicio unitate a acestei factiuni la coordonatele introduse");
}

static nlohmann::json incarcaListaFactiuni(const std::string& caleFisier) {
    std::ifstream fisier(caleFisier);
    if (!fisier.is_open()) {
        throw ExceptieDateJoc(caleFisier, "nu s-a putut deschide fisierul cu factiuni");
    }
    nlohmann::json date = nlohmann::json::parse(fisier, nullptr, false);
    if (date.is_discarded() || !date.is_array() || date.empty()) {
        throw ExceptieDateJoc(caleFisier, "format JSON invalid sau lista de factiuni este goala");
    }
    return date;
}

static TipBiom selecteazaBiom(int optiune) {
    switch (optiune) {
        case 1: return TipBiom::TEMPERAT;
        case 2: return TipBiom::VULCANIC;
        case 3: return TipBiom::ARCTIC;
        case 4: return TipBiom::ARHIPELAG;
        default: return TipBiom::TEMPERAT;
    }
}

static void ruleazaBuclaJoc(Joc& sesiune) {
    std::size_t jucatorActiv = 0;
    bool jocActiv = true;

    while (jocActiv) {
        if (sesiune.esteJocTerminat()) {
            int castigator = sesiune.getCastigator();
            if (castigator >= 0) {
                std::cout << "\n=========================================\n";
                std::cout << "VICTORIE! Jucatorul " << (castigator + 1) << " ("
                          << sesiune.getFactiune(static_cast<std::size_t>(castigator)).getNume()
                          << ") a cucerit harta!\n";
                std::cout << "=========================================\n";
            }
            break;
        }

        std::cout << "\n-----------------------------------------\n";
        std::cout << "TURA JUCATORULUI " << (jucatorActiv + 1) << " ("
                  << sesiune.getFactiune(jucatorActiv).getNume() << ") - MENIU COMENZI:\n";
        std::cout << "1. Afiseaza starea completa si harta tactica\n";
        std::cout << "2. Deplaseaza o unitate (1 data / tura)\n";
        std::cout << "3. Ataca o unitate inamica (1 data / tura)\n";
        std::cout << "4. Recruteaza o unitate in baza (1 data / tura)\n";
        std::cout << "5. Construieste o mina pe munte controlat (40 aur)\n";
        std::cout << "6. Afiseaza clasamentul triburilor\n";
        std::cout << "7. Incheie tura\n";
        std::cout << "8. Arbore Tehnologic (Cercetare)\n";
        std::cout << "9. Abilitati Mag din armata (Vindecare / Conversie)\n";
        std::cout << "0. Iesire din joc\n";
        std::cout << "Alege comanda: ";

        int comanda = 0;
        if (!citesteInt(comanda)) {
            break;
        }

        try {
            switch (comanda) {
                case 1: {
                    std::cout << sesiune;
                    sesiune.afiseazaHartaTactica();
                    sesiune.getFactiune(jucatorActiv).getArboreTehnologic().afiseazaStatusCercetare();
                    break;
                }
                case 2: {
                    int sx = 0;
                    int sy = 0;
                    int dx = 0;
                    int dy = 0;
                    std::cout << "Coordonatele unitatii tale X si Y (ex: 0 0): ";
                    if (!citesteCoordonate(sx, sy)) {
                        jocActiv = false;
                        break;
                    }
                    std::cout << "Coordonata destinatie X si Y (ex: 1 1): ";
                    if (!citesteCoordonate(dx, dy)) {
                        jocActiv = false;
                        break;
                    }
                    std::size_t idxUnitate = gasesteUnitateLa(sesiune.getFactiune(jucatorActiv), Punct2D<int>(sx, sy), "Deplasare");
                    std::cout << sesiune.deplaseazaUnitate(jucatorActiv, idxUnitate, Punct2D<int>(dx, dy)) << "\n";
                    sesiune.afiseazaHartaTactica();
                    break;
                }
                case 3: {
                    int ax = 0;
                    int ay = 0;
                    int tx = 0;
                    int ty = 0;
                    std::size_t inamic = (jucatorActiv == 0) ? 1 : 0;
                    std::cout << "Coordonatele unitatii tale care ataca X si Y: ";
                    if (!citesteCoordonate(ax, ay)) {
                        jocActiv = false;
                        break;
                    }
                    std::cout << "Coordonatele unitatii inamice tinta X si Y: ";
                    if (!citesteCoordonate(tx, ty)) {
                        jocActiv = false;
                        break;
                    }
                    std::size_t idxUnitProprie = gasesteUnitateLa(sesiune.getFactiune(jucatorActiv), Punct2D<int>(ax, ay), "Atac");
                    std::size_t idxUnitInamica = gasesteUnitateLa(sesiune.getFactiune(inamic), Punct2D<int>(tx, ty), "Atac");
                    std::cout << sesiune.executaAtac(jucatorActiv, idxUnitProprie, inamic, idxUnitInamica) << "\n";
                    break;
                }
                case 4: {
                    const Armata& armataActiva = sesiune.getFactiune(jucatorActiv);
                    std::cout << "Sabloane disponibile pentru recrutare (Aur: " << armataActiva.getAur() << "):\n";
                    for (std::size_t i = 0; i < armataActiva.getNumarSabloane(); ++i) {
                        const Unitate& sablon = armataActiva.getSablon(i);
                        std::cout << "  [" << i << "] " << sablon.getSimbolVisual() << " "
                                  << sablon.getNume() << " - " << sablon.getCost() << " aur";
                        if (armataActiva.sablonNecesitaTehnologie(i)) {
                            std::cout << " (necesita TECH_MEDITATIE / TECH_FILOZOFIE)";
                        }
                        std::cout << "\n";
                    }
                    std::size_t tipSablon = 0;
                    std::cout << "Alege indexul sablonului: ";
                    if (!citesteSizeT(tipSablon)) {
                        jocActiv = false;
                        break;
                    }
                    std::cout << sesiune.recruteazaInFactiune(jucatorActiv, tipSablon) << "\n";
                    break;
                }
                case 5: {
                    int mx = 0;
                    int my = 0;
                    std::cout << "Coordonatele muntelui X si Y (ex: 3 4): ";
                    if (!citesteInt(mx) || !citesteInt(my)) {
                        jocActiv = false;
                        break;
                    }
                    sesiune.construiesteMina(jucatorActiv, Punct2D<int>(mx, my));
                    std::cout << ">> Mina a fost construita cu succes! Productia de aur a crescut.\n";
                    break;
                }
                case 6: {
                    sesiune.afiseazaClasament();
                    break;
                }
                case 7: {
                    jucatorActiv = (jucatorActiv == 0) ? 1 : 0;
                    if (jucatorActiv == 0) {
                        for (const auto& ev : sesiune.avanseazaTura()) {
                            std::cout << ev << "\n";
                        }
                        std::cout << ">> O noua runda a inceput! Vremea, cercetarea, actiunile si veniturile au fost actualizate.\n";
                    } else {
                        std::cout << ">> Tura a trecut la Jucatorul 2.\n";
                    }
                    break;
                }
                case 8: {
                    const ArboreTehnologic& arbore = sesiune.getFactiune(jucatorActiv).getArboreTehnologic();
                    arbore.afiseazaStatusCercetare();
                    arbore.afiseazaTehnologiiDisponibile();
                    std::cout << "Introdu ID-ul tehnologiei de cercetat (ex: TECH_CATARARE sau 0 pentru anulare): ";
                    std::string idTech;
                    if (!(std::cin >> idTech)) {
                        jocActiv = false;
                        break;
                    }
                    if (idTech != "0") {
                        sesiune.incepeCercetareInFactiune(jucatorActiv, idTech);
                        std::cout << ">> Cercetarea pentru " << idTech << " a inceput si va avansa la fiecare runda!\n";
                    }
                    break;
                }
                case 9: {
                    std::size_t inamicIdx = (jucatorActiv == 0) ? 1 : 0;
                    int mx = 0;
                    int my = 0;
                    std::cout << "Coordonatele Magului din armata ta X si Y: ";
                    if (!citesteCoordonate(mx, my)) {
                        jocActiv = false;
                        break;
                    }
                    std::size_t idxMag = gasesteUnitateLa(sesiune.getFactiune(jucatorActiv), Punct2D<int>(mx, my), "Abilitate Mag");
                    std::cout << "1. Vindeca o unitate aliata ranita\n2. Converteste o unitate inamica adiacenta (necesita TECH_FILOZOFIE)\nOptiune: ";
                    int actiuneMag = 0;
                    if (!citesteInt(actiuneMag)) {
                        jocActiv = false;
                        break;
                    }

                    if (actiuneMag == 1) {
                        int ax = 0;
                        int ay = 0;
                        std::cout << "Coordonatele unitatii aliate de vindecat X si Y: ";
                        if (!citesteCoordonate(ax, ay)) {
                            jocActiv = false;
                            break;
                        }
                        std::size_t idxAliat = gasesteUnitateLa(sesiune.getFactiune(jucatorActiv), Punct2D<int>(ax, ay), "Vindecare Mag");
                        sesiune.executaVindecareMag(jucatorActiv, idxMag, idxAliat);
                        std::cout << ">> Unitatea aliata a fost vindecata!\n";
                    } else if (actiuneMag == 2) {
                        int tx = 0;
                        int ty = 0;
                        std::cout << "Coordonatele unitatii inamice adiacente X si Y: ";
                        if (!citesteCoordonate(tx, ty)) {
                            jocActiv = false;
                            break;
                        }
                        std::size_t idxInamic = gasesteUnitateLa(sesiune.getFactiune(inamicIdx), Punct2D<int>(tx, ty), "Conversie Mag");
                        sesiune.executaConversieMag(jucatorActiv, idxMag, inamicIdx, idxInamic);
                        std::cout << ">> Unitatea inamica a fost convertita si mutata in armata ta!\n";
                    }
                    break;
                }
                case 0: {
                    std::cout << "Jocul s-a incheiat.\n";
                    jocActiv = false;
                    break;
                }
                default: {
                    std::cout << "Comanda necunoscuta!\n";
                    break;
                }
            }
        } catch (const ExceptieResurseInsuficiente& e) {
            std::cout << ">> " << e.what() << "\n";
        } catch (const ExceptieActiuneInvalida& e) {
            std::cout << ">> " << e.what() << "\n";
        } catch (const ExceptieJoc& e) {
            std::cout << ">> " << e.what() << "\n";
        }
    }
}

int main() {
    std::cout << "=========================================\n";
    std::cout << "       BINE AI VENIT IN MAP FIGHT 4X     \n";
    std::cout << "=========================================\n";

    nlohmann::json factiuni;
    try {
        factiuni = incarcaListaFactiuni("assets/factiuni.json");
    } catch (const ExceptieDateJoc& e) {
        std::cerr << "Eroare critica la incarcarea datelor: " << e.what() << "\n";
        return 1;
    } catch (const ExceptieJoc& e) {
        std::cerr << "Eroare in joc: " << e.what() << "\n";
        return 1;
    }

    std::cout << "Alege tipul de biom:\n";
    std::cout << "1. Temperat\n2. Vulcanic\n3. Arctic\n4. Arhipelag\nOptiune biom: ";
    int optBiom = 1;
    if (!citesteInt(optBiom)) {
        optBiom = 1;
    }

    std::cout << "Introdu dimensiunea hartii (intre 5 si 20): ";
    int dimensiune = 8;
    if (!citesteInt(dimensiune) || dimensiune < 5 || dimensiune > 20) {
        dimensiune = 8;
    }

    std::cout << "\nFactiuni disponibile:\n";
    for (std::size_t i = 0; i < factiuni.size(); ++i) {
        std::cout << (i + 1) << ". " << factiuni[i].value("nume", "") << "\n";
    }

    std::cout << "Alege factiunea pentru Jucatorul 1 (1-" << factiuni.size() << "): ";
    std::size_t optJ1 = 1;
    if (!citesteSizeT(optJ1) || optJ1 < 1 || optJ1 > factiuni.size()) {
        optJ1 = 1;
    }

    std::cout << "Alege factiunea pentru Jucatorul 2 (1-" << factiuni.size() << "): ";
    std::size_t optJ2 = (factiuni.size() >= 2) ? 2 : 1;
    if (!citesteSizeT(optJ2) || optJ2 < 1 || optJ2 > factiuni.size()) {
        optJ2 = (factiuni.size() >= 2) ? 2 : 1;
    }

    const auto& dateJ1 = factiuni[optJ1 - 1];
    const auto& dateJ2 = factiuni[optJ2 - 1];

    std::string nume1 = dateJ1.value("nume", "");
    std::string fisier1 = dateJ1.value("fisier", "");
    int aur1 = dateJ1.value("aurInitial", 0);

    std::string nume2 = dateJ2.value("nume", "");
    std::string fisier2 = dateJ2.value("fisier", "");
    int aur2 = dateJ2.value("aurInitial", 0);

    Harta hartaJoc(dimensiune, dimensiune, selecteazaBiom(optBiom));
    Vreme vremeInitiala(TipVreme::SENIN, 1);

    Joc sesiune(hartaJoc, vremeInitiala);

    try {
        Punct2D<int> bazaJ1(0, 0);
        Punct2D<int> bazaJ2(hartaJoc.getLatime() - 1, hartaJoc.getInaltime() - 1);

        Armata armata1(nume1, fisier1, aur1, bazaJ1, 0);
        Armata armata2(nume2, fisier2, aur2, bazaJ2, 1);

        armata1.incarcaTrupeInitiale();
        armata2.incarcaTrupeInitiale();

        sesiune.adaugaFactiune(armata1);
        sesiune.adaugaFactiune(armata2);
    } catch (const ExceptieDateJoc& e) {
        std::cerr << "Eroare critica la incarcarea datelor: " << e.what() << "\n";
        return 1;
    } catch (const ExceptieJoc& e) {
        std::cerr << "Eroare in joc: " << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Eroare neasteptata: " << e.what() << "\n";
        return 1;
    }

    sesiune.afiseazaHartaTactica();
    ruleazaBuclaJoc(sesiune);

    return 0;
}