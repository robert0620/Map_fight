#ifndef SOLDAT_H
#define SOLDAT_H

#include <iostream>
#include <memory>
#include <string>
#include "Punct2D.h"
#include "Unitate.h"

class Soldat : public Unitate {
private:
    int armura;
    static const bool inregistrat;

protected:
    int calculeazaDauneSpecifice(double modificatorVreme, int distantaTinta) const override;
    int ajusteazaDaunePrimite(int daune) const override;
    std::string simbolVisual() const override;
    char literaHarta() const override;
    void afiseazaDetalii(std::ostream& os) const override;

public:
    Soldat(const std::string& numeInit, int viataInit, int atacInit, int razaInit, int costInit,
           const Punct2D<int>& startPoz = Punct2D<int>(0, 0),
           int idJucatorInit = 0, int armuraInit = 5);

    std::unique_ptr<Unitate> cloneaza() const override;
};

#endif