#ifndef ARCAS_H
#define ARCAS_H

#include <iostream>
#include <memory>
#include <string>
#include "Punct2D.h"
#include "Unitate.h"

class Arcas : public Unitate {
private:
    int bonusPrecizie;
    static const bool inregistrat;

protected:
    int calculeazaDauneSpecifice(double modificatorVreme, int distantaTinta) const override;
    int ajusteazaDaunePrimite(int daune) const override;
    std::string simbolVisual() const override;
    char literaHarta() const override;
    void afiseazaDetalii(std::ostream& os) const override;

public:
    Arcas(const std::string& numeInit, int viataInit, int atacInit, int razaInit, int costInit,
          const Punct2D<int>& startPoz = Punct2D<int>(0, 0),
          int idJucatorInit = 0, int bonusPrecizieInit = 6);

    std::unique_ptr<Unitate> cloneaza() const override;
};

#endif