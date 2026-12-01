#include "Exceptii.h"
#include <fmt/core.h>

ExceptieJoc::ExceptieJoc(const std::string& mesajInit) : mesaj(mesajInit) {}

const char* ExceptieJoc::what() const noexcept {
    return mesaj.c_str();
}

ExceptieDateJoc::ExceptieDateJoc(const std::string& sursa, const std::string& detaliu)
    : ExceptieJoc(fmt::format("[Eroare Date - {}] {}", sursa, detaliu)) {}

ExceptieResurseInsuficiente::ExceptieResurseInsuficiente(const std::string& resursa, int necesar, int disponibil)
    : ExceptieJoc(fmt::format("[Resurse Insuficiente] {} necesar: {}, disponibil: {}", resursa, necesar, disponibil)) {}

ExceptieResurseInsuficiente::ExceptieResurseInsuficiente(const std::string& cerintaLipsa)
    : ExceptieJoc(fmt::format("[Resurse Insuficiente] Cerinta neindeplinita: {}", cerintaLipsa)) {}

ExceptieActiuneInvalida::ExceptieActiuneInvalida(const std::string& actiune, const std::string& motiv)
    : ExceptieJoc(fmt::format("[Actiune Invalida - {}] {}", actiune, motiv)) {}