#ifndef HARTA_H
#define HARTA_H

#include <iostream>
#include <string>
#include <vector>
#include "Punct2D.h"

enum class TipTeren { CAMPIE, PADURE, MUNTE, APA };
enum class TipBiom { TEMPERAT, VULCANIC, ARCTIC, ARHIPELAG };

class Harta {
private:
    int latime;
    int inaltime;
    TipBiom biom;
    std::vector<std::vector<TipTeren>> grila;
    std::vector<std::vector<bool>> mineConstruite;

    void genereazaTerenDupaBiom();
    bool esteInInterior(const Punct2D<int>& p) const;

public:
    Harta(int latime, int inaltime, TipBiom biomAles = TipBiom::TEMPERAT);

    TipTeren getTeren(const Punct2D<int>& p) const;
    static char getSimbolTeren(TipTeren t);
    std::string getNumeBiom() const;
    int getBonusAparare(const Punct2D<int>& p) const;
    int getCostMiscare(const Punct2D<int>& p) const;
    bool esteAccesibil(const Punct2D<int>& p) const;
    int calculeazaCostTraseuMinim(const Punct2D<int>& start,
                                  const Punct2D<int>& destinatie,
                                  const std::vector<Punct2D<int>>& celuleBlocate = {}) const;
    bool existaTraseuAccesibil(const Punct2D<int>& start,
                               const Punct2D<int>& destinatie,
                               int bugetMiscare,
                               const std::vector<Punct2D<int>>& celuleBlocate = {}) const;

    bool areMina(const Punct2D<int>& p) const;
    bool plaseazaMina(const Punct2D<int>& p);

    int getLatime() const;
    int getInaltime() const;

    friend std::ostream& operator<<(std::ostream& os, const Harta& h);
};

#endif