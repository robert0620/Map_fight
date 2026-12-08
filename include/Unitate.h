#ifndef UNITATE_H
#define UNITATE_H

#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <nlohmann/json_fwd.hpp>
#include "Punct2D.h"

enum class Rang { RECRUT, VETERAN, ELITA };

class Unitate {
public:
    using CreatorUnitate = std::function<std::unique_ptr<Unitate>(const nlohmann::json&, const Punct2D<int>&, int)>;

private:
    std::string nume;
    int viata;
    int viataMaxima;
    int atac;
    int raza;
    int cost;
    Punct2D<int> pozitie;
    int xp;
    Rang rang;
    int idJucator;

    int bonusViataAplicat;
    int bonusAtacAplicat;
    int bonusRazaAplicat;

    bool deplasatInTura;
    bool actionatInTura;

    static int totalUnitatiCreate;
    static int unitatiActive;

    static std::map<std::string, CreatorUnitate>& getRegistru();
    void verificaPromovare();

protected:
    Unitate(const Unitate& alta);
    Unitate& operator=(const Unitate& alta) = default;

    virtual int calculeazaDauneSpecifice(double modificatorVreme, int distantaTinta) const = 0;
    virtual int ajusteazaDaunePrimite(int daune) const = 0;
    virtual std::string simbolVisual() const = 0;
    virtual char literaHarta() const = 0;
    virtual void afiseazaDetalii(std::ostream& os) const = 0;

public:
    Unitate(const std::string& numeInit, int viataInit, int atacInit, int razaInit, int costInit,
            const Punct2D<int>& startPoz = Punct2D<int>(0, 0), int idJucatorInit = 0);
    virtual ~Unitate();

    virtual std::unique_ptr<Unitate> cloneaza() const = 0;

    static bool inregistreazaTip(const std::string& tip, CreatorUnitate creator);
    static std::unique_ptr<Unitate> creeazaDinJson(const nlohmann::json& date, const Punct2D<int>& poz, int idJucatorInit);
    static int getTotalUnitatiCreate();
    static int getUnitatiActive();

    const std::string& getNume() const;
    int getViata() const;
    int getViataMaxima() const;
    int getAtac() const;
    int getRaza() const;
    int getCost() const;
    const Punct2D<int>& getPozitie() const;
    int getIdJucator() const;
    std::string getNumeRang() const;

    bool esteVie() const;
    bool esteLaViataMaxima() const;
    bool esteAliatCu(const Unitate& alta) const;
    int distantaManhattanFataDe(const Punct2D<int>& tinta) const;
    bool esteInRazaDeAtac(const Unitate& tinta) const;
    bool sePoateDeplasa() const;
    bool poateActiona() const;

    void seteazaPozitie(const Punct2D<int>& nouaPoz);
    void deplaseazaLa(const Punct2D<int>& nouaPoz);
    void schimbaFactiune(int idNou);
    void marcheazaActionat();
    void reseteazaActiuniTura();
    void sincronizeazaBonusuriTech(int totalBonusViata, int totalBonusAtac, int totalBonusRaza);

    void primesteDaune(int daune);
    void primesteVindecare(int cantitate);
    void castigaXP(int cantitate);
    int calculeazaPutereAtac(double modificatorVreme, int distantaTinta = 1) const;
    std::string getSimbolVisual() const;
    char getLiteraHarta() const;

    friend std::ostream& operator<<(std::ostream& os, const Unitate& u);
};

#endif