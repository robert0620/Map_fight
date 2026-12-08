#ifndef CONFIG_JOC_H
#define CONFIG_JOC_H

#include <iostream>
#include <string>

class ConfigJoc {
private:
    int bugetMiscare;
    int dauneMinime;
    int xpAtac;
    int costMina;
    int distantaMinaApropiata;
    int bonusMinaApropiata;
    int bonusMinaIndepartata;
    int stiintaPeTura;
    int limitaTure;

public:
    explicit ConfigJoc(const std::string& caleFisier = "assets/config.json");

    int getBugetMiscare() const;
    int getDauneMinime() const;
    int getXpAtac() const;
    int getCostMina() const;
    int getDistantaMinaApropiata() const;
    int getBonusMinaApropiata() const;
    int getBonusMinaIndepartata() const;
    int getStiintaPeTura() const;
    int getLimitaTure() const;

    friend std::ostream& operator<<(std::ostream& os, const ConfigJoc& c);
};

#endif