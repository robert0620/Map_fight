#ifndef CATAPULTA_H
#define CATAPULTA_H

#include "Unitate.h"

class Catapulta : public Unitate {
private:
    int bonusAsediu;
    static const bool inregistrat;

protected:
    int calculeazaDauneSpecifice(double modificatorVreme, int distantaTinta) const override;
    int ajusteazaDaunePrimite(int daune) const override;
    std::string simbolVisual() const override;
    char literaHarta() const override;
    void afiseazaDetalii(std::ostream& os) const override;

public:
    Catapulta(const std::string& numeInit, int viataInit, int atacInit, int razaInit, int costInit,
              const Punct2D<int>& startPoz, int idJucatorInit = 0, int bonusAsediuInit = 12);

    std::unique_ptr<Unitate> cloneaza() const override;
};

#endif