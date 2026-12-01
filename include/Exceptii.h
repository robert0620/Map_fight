#ifndef EXCEPTII_H
#define EXCEPTII_H

#include <exception>
#include <string>

class ExceptieJoc : public std::exception {
private:
    std::string mesaj;

public:
    explicit ExceptieJoc(const std::string& mesajInit);
    const char* what() const noexcept override;
};

class ExceptieDateJoc : public ExceptieJoc {
public:
    ExceptieDateJoc(const std::string& sursa, const std::string& detaliu);
};

class ExceptieResurseInsuficiente : public ExceptieJoc {
public:
    ExceptieResurseInsuficiente(const std::string& resursa, int necesar, int disponibil);
    explicit ExceptieResurseInsuficiente(const std::string& cerintaLipsa);
};

class ExceptieActiuneInvalida : public ExceptieJoc {
public:
    ExceptieActiuneInvalida(const std::string& actiune, const std::string& motiv);
};

#endif