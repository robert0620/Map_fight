#ifndef CAVALER_H
#define CAVALER_H

#include "Unitate.h"

class Cavaler : public Unitate {
private:
    int bonusSarja;
    static const bool inregistrat;

protected:
    int calculeazaDauneSpecifice(double modificatorVreme, int distantaTinta) const override;
    int ajusteazaDaunePrimite(int daune) const override;
    std::string simbolVisual() const override;
    char literaHarta() const override;
    void afiseazaDetalii(std::ostream& os) const override;

public:
    Cavaler(const std::string& numeInit, int viataInit, int atacInit, int razaInit, int costInit,
            const Punct2D<int>& startPoz, int idJucatorInit = 0, int bonusSarjaInit = 8);

    std::unique_ptr<Unitate> cloneaza() const override;
};

#endif