#include <exception>
#include <fstream>
#include <iostream>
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

int main() {
    try {
        std::cout << "=========================================\n";
        std::cout << "       BINE AI VENIT IN MAP FIGHT 4X     \n";
        std::cout << "=========================================\n";

        nlohmann::json factiuni = incarcaListaFactiuni("assets/factiuni.json");

        std::cout << "Alege tipul de biom:\n";
        std::cout << "1. Temperat\n2. Vulcanic\n3. Arctic\n4. Arhipelag\nOptiune biom: ";
        int optBiom = 1;
        if (!(std::cin >> optBiom)) {
            optBiom = 1;
        }

        std::cout << "Introdu dimensiunea hartii (intre 5 si 20): ";
        int dimensiune = 8;
        if (!(std::cin >> dimensiune) || dimensiune < 5 || dimensiune > 20) {
            dimensiune = 8;
        }

        std::cout << "\nFactiuni disponibile:\n";
        for (std::size_t i = 0; i < factiuni.size(); ++i) {
            std::cout << (i + 1) << ". " << factiuni[i].value("nume", "") << "\n";
        }

        std::cout << "Alege factiunea pentru Jucatorul 1 (1-" << factiuni.size() << "): ";
        std::size_t optJ1 = 1;
        if (!(std::cin >> optJ1) || optJ1 < 1 || optJ1 > factiuni.size()) {
            optJ1 = 1;
        }

        std::cout << "Alege factiunea pentru Jucatorul 2 (1-" << factiuni.size() << "): ";
        std::size_t optJ2 = (factiuni.size() >= 2) ? 2 : 1;
        if (!(std::cin >> optJ2) || optJ2 < 1 || optJ2 > factiuni.size()) {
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

        Punct2D<int> bazaJ1(0, 0);
        Punct2D<int> bazaJ2(hartaJoc.getLatime() - 1, hartaJoc.getInaltime() - 1);

        Armata armata1(nume1, fisier1, aur1, bazaJ1, 1);
        Armata armata2(nume2, fisier2, aur2, bazaJ2, 2);

        armata1.incarcaTrupeInitiale();
        armata2.incarcaTrupeInitiale();

        Joc sesiune(hartaJoc, vremeInitiala);
        sesiune.adaugaFactiune(armata1);
        sesiune.adaugaFactiune(armata2);

        sesiune.afiseazaHartaTactica();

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
            std::cout << "4. Recruteaza o unitate sau un Mag in baza\n";
            std::cout << "5. Construieste o mina pe munte controlat (40 aur)\n";
            std::cout << "6. Afiseaza clasamentul triburilor\n";
            std::cout << "7. Incheie tura\n";
            std::cout << "8. Arbore Tehnologic (Cercetare)\n";
            std::cout << "9. Abilitati Mag din armata (Vindecare / Conversie)\n";
            std::cout << "0. Iesire din joc\n";
            std::cout << "Alege comanda: ";

            int comanda = 0;
            if (!(std::cin >> comanda)) {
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
                        std::size_t idxUnitate = 0;
                        int x = 0;
                        int y = 0;
                        std::cout << "Indexul unitatii tale (incepand de la 0): ";
                        std::cin >> idxUnitate;
                        std::cout << "Coordonata destinatie X si Y (ex: 1 2): ";
                        std::cin >> x >> y;
                        sesiune.deplaseazaUnitate(jucatorActiv, idxUnitate, Punct2D<int>(x, y));
                        sesiune.afiseazaHartaTactica();
                        break;
                    }
                    case 3: {
                        std::size_t idxUnitProprie = 0;
                        std::size_t idxUnitInamica = 0;
                        std::size_t inamic = (jucatorActiv == 0) ? 1 : 0;
                        std::cout << "Indexul unitatii tale care ataca: ";
                        std::cin >> idxUnitProprie;
                        std::cout << "Indexul unitatii inamice tinta: ";
                        std::cin >> idxUnitInamica;
                        sesiune.executaAtac(jucatorActiv, idxUnitProprie, inamic, idxUnitInamica);
                        break;
                    }
                    case 4: {
                        std::size_t tipSablon = 0;
                        int costMag = sesiune.getFactiune(jucatorActiv).getCostMag();
                        std::cout << "Alege tipul de unitate (0, 1, 2 pentru sabloane sau 3 pentru Mag - "
                                  << costMag << " aur, necesita Meditatie/Filozofie): ";
                        std::cin >> tipSablon;
                        if (tipSablon == 3) {
                            sesiune.recruteazaMagInFactiune(jucatorActiv);
                        } else {
                            sesiune.recruteazaInFactiune(jucatorActiv, tipSablon);
                        }
                        break;
                    }
                    case 5: {
                        int mx = 0;
                        int my = 0;
                        std::cout << "Coordonatele muntelui X si Y (ex: 3 4): ";
                        std::cin >> mx >> my;
                        if (sesiune.construiesteMina(jucatorActiv, Punct2D<int>(mx, my))) {
                            std::cout << ">> Mina a fost construita cu succes! Productia de aur a crescut.\n";
                        }
                        break;
                    }
                    case 6: {
                        sesiune.afiseazaClasament();
                        break;
                    }
                    case 7: {
                        jucatorActiv = (jucatorActiv == 0) ? 1 : 0;
                        if (jucatorActiv == 0) {
                            sesiune.avanseazaTura();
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
                        std::cin >> idTech;
                        if (idTech != "0") {
                            sesiune.incepeCercetareInFactiune(jucatorActiv, idTech);
                            std::cout << ">> Cercetarea pentru " << idTech << " a inceput si va avansa la fiecare runda!\n";
                        }
                        break;
                    }
                    case 9: {
                        std::size_t inamicIdx = (jucatorActiv == 0) ? 1 : 0;
                        std::size_t idxMag = 0;
                        std::cout << "Indexul Magului din armata ta: ";
                        std::cin >> idxMag;
                        std::cout << "1. Vindeca o unitate aliata ranita\n2. Converteste o unitate inamica adiacenta (necesita TECH_FILOZOFIE)\nOptiune: ";
                        int actiuneMag = 0;
                        std::cin >> actiuneMag;

                        if (actiuneMag == 1) {
                            std::size_t idxAliat = 0;
                            std::cout << "Indexul unitatii aliate pe care vrei sa o vindeci: ";
                            std::cin >> idxAliat;
                            sesiune.executaVindecareMag(jucatorActiv, idxMag, idxAliat);
                            std::cout << ">> Unitatea aliata a fost vindecata!\n";
                        } else if (actiuneMag == 2) {
                            std::size_t idxInamic = 0;
                            std::cout << "Indexul unitatii inamice adiacente: ";
                            std::cin >> idxInamic;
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

    return 0;
}