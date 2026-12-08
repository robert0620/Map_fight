#ifndef MAG_H
#define MAG_H

#include <iostream>
#include <memory>
#include <string>
#include "Punct2D.h"
#include "Unitate.h"

class Mag : public Unitate {
private:
    int putereVindecareBaza;
    int bonusVindecareAplicat;
    bool conversieActiva;
    static const bool inregistrat;

protected:
    int calculeazaDauneSpecifice(double modificatorVreme, int distantaTinta) const override;
    int ajusteazaDaunePrimite(int daune) const override;
    std::string simbolVisual() const override;
    char literaHarta() const override;
    void afiseazaDetalii(std::ostream& os) const override;

public:
    Mag(const std::string& numeInit, int viataInit, int atacInit, int razaInit, int costInit,
        const Punct2D<int>& startPoz = Punct2D<int>(0, 0),
        int idJucatorInit = 0, int putereVindecareInit = 25, bool conversieActivaInit = false);

    std::unique_ptr<Unitate> cloneaza() const override;

    int getPutereVindecare() const;
    void sincronizeazaBonusVindecare(int totalBonusVindecare);
    void setConversieActiva(bool activa);

    bool vindeca(Unitate& aliat);
    bool converteste(Unitate& inamic);
};

#endif