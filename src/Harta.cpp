#include "Harta.h"
#include <functional>
#include <limits>
#include <queue>

Harta::Harta(int latime, int inaltime, TipBiom biomAles)
    : latime(latime),
      inaltime(inaltime),
      biom(biomAles),
      grila(inaltime, std::vector<TipTeren>(latime, TipTeren::CAMPIE)),
      mineConstruite(inaltime, std::vector<bool>(latime, false)) {
    genereazaTerenDupaBiom();
}

void Harta::genereazaTerenDupaBiom() {
    for (int y = 0; y < inaltime; ++y) {
        for (int x = 0; x < latime; ++x) {
            if ((x == 0 && y < 3) || (x == latime - 1 && y >= inaltime - 3)) {
                grila[y][x] = TipTeren::CAMPIE;
                continue;
            }

            if (biom == TipBiom::VULCANIC) {
                if ((x + y) % 3 == 0) {
                    grila[y][x] = TipTeren::MUNTE;
                } else if ((x * y) % 7 == 0) {
                    grila[y][x] = TipTeren::PADURE;
                }
            } else if (biom == TipBiom::ARCTIC) {
                if ((x + y) % 4 == 0) {
                    grila[y][x] = TipTeren::PADURE;
                } else if ((x + y) % 6 == 0) {
                    grila[y][x] = TipTeren::MUNTE;
                }
            } else if (biom == TipBiom::ARHIPELAG) {
                if ((x + y) % 4 == 0 && x > 1 && x < latime - 2) {
                    grila[y][x] = TipTeren::APA;
                } else if ((x * y) % 5 == 0) {
                    grila[y][x] = TipTeren::PADURE;
                } else if ((x + y) % 7 == 0) {
                    grila[y][x] = TipTeren::MUNTE;
                }
            } else {
                if ((x + y) % 7 == 0) {
                    grila[y][x] = TipTeren::MUNTE;
                } else if ((x * y) % 5 == 0 && x > 1) {
                    grila[y][x] = TipTeren::PADURE;
                } else if (x == latime / 2 && y == inaltime / 2) {
                    grila[y][x] = TipTeren::APA;
                }
            }
        }
    }
}

bool Harta::esteInInterior(const Punct2D<int>& p) const {
    return p.getX() >= 0 && p.getX() < latime && p.getY() >= 0 && p.getY() < inaltime;
}

char Harta::getSimbolTeren(TipTeren t) {
    switch (t) {
        case TipTeren::CAMPIE: return '.';
        case TipTeren::PADURE: return '#';
        case TipTeren::MUNTE: return '^';
        case TipTeren::APA: return '~';
        default: return '?';
    }
}

std::string Harta::getNumeBiom() const {
    switch (biom) {
        case TipBiom::TEMPERAT: return "Temperat";
        case TipBiom::VULCANIC: return "Vulcanic";
        case TipBiom::ARCTIC: return "Arctic";
        case TipBiom::ARHIPELAG: return "Arhipelag";
        default: return "Necunoscut";
    }
}

TipTeren Harta::getTeren(const Punct2D<int>& p) const {
    if (!esteInInterior(p)) {
        return TipTeren::APA;
    }
    return grila[p.getY()][p.getX()];
}

int Harta::getBonusAparare(const Punct2D<int>& p) const {
    TipTeren t = getTeren(p);
    if (t == TipTeren::PADURE) {
        return 5;
    }
    if (t == TipTeren::MUNTE) {
        return 10;
    }
    return 0;
}

int Harta::getCostMiscare(const Punct2D<int>& p) const {
    TipTeren t = getTeren(p);
    if (t == TipTeren::PADURE) {
        return 2;
    }
    if (t == TipTeren::MUNTE) {
        return 3;
    }
    return 1;
}

bool Harta::esteAccesibil(const Punct2D<int>& p) const {
    return esteInInterior(p) && getTeren(p) != TipTeren::APA;
}

int Harta::calculeazaCostTraseuMinim(const Punct2D<int>& start,
                                     const Punct2D<int>& destinatie,
                                     const std::vector<Punct2D<int>>& celuleBlocate) const {
    if (!esteAccesibil(start) || !esteAccesibil(destinatie)) {
        return -1;
    }
    if (start == destinatie) {
        return 0;
    }

    std::vector<std::vector<bool>> blocat(inaltime, std::vector<bool>(latime, false));
    for (const auto& p : celuleBlocate) {
        if (esteInInterior(p)) {
            blocat[p.getY()][p.getX()] = true;
        }
    }
    if (blocat[destinatie.getY()][destinatie.getX()]) {
        return -1;
    }

    struct NodTraseu {
        int cost;
        int x;
        int y;

        bool operator>(const NodTraseu& alt) const {
            return cost > alt.cost;
        }
    };

    const int INF = std::numeric_limits<int>::max();
    std::vector<std::vector<int>> dist(inaltime, std::vector<int>(latime, INF));
    std::priority_queue<NodTraseu, std::vector<NodTraseu>, std::greater<NodTraseu>> pq;

    dist[start.getY()][start.getX()] = 0;
    pq.push({0, start.getX(), start.getY()});

    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    while (!pq.empty()) {
        NodTraseu curent = pq.top();
        pq.pop();

        if (curent.cost > dist[curent.y][curent.x]) {
            continue;
        }
        if (curent.x == destinatie.getX() && curent.y == destinatie.getY()) {
            return curent.cost;
        }

        for (int dir = 0; dir < 4; ++dir) {
            Punct2D<int> vecin(curent.x + dx[dir], curent.y + dy[dir]);
            if (!esteAccesibil(vecin) || blocat[vecin.getY()][vecin.getX()]) {
                continue;
            }
            int costNou = curent.cost + getCostMiscare(vecin);
            if (costNou < dist[vecin.getY()][vecin.getX()]) {
                dist[vecin.getY()][vecin.getX()] = costNou;
                pq.push({costNou, vecin.getX(), vecin.getY()});
            }
        }
    }

    return -1;
}

bool Harta::existaTraseuAccesibil(const Punct2D<int>& start,
                                  const Punct2D<int>& destinatie,
                                  int bugetMiscare,
                                  const std::vector<Punct2D<int>>& celuleBlocate) const {
    if (bugetMiscare <= 0) {
        return false;
    }
    int costMinim = calculeazaCostTraseuMinim(start, destinatie, celuleBlocate);
    return costMinim >= 0 && costMinim <= bugetMiscare;
}

bool Harta::areMina(const Punct2D<int>& p) const {
    if (!esteInInterior(p)) {
        return false;
    }
    return mineConstruite[p.getY()][p.getX()];
}

bool Harta::plaseazaMina(const Punct2D<int>& p) {
    if (!esteInInterior(p) || getTeren(p) != TipTeren::MUNTE || mineConstruite[p.getY()][p.getX()]) {
        return false;
    }
    mineConstruite[p.getY()][p.getX()] = true;
    return true;
}

int Harta::getLatime() const {
    return latime;
}

int Harta::getInaltime() const {
    return inaltime;
}

std::ostream& operator<<(std::ostream& os, const Harta& h) {
    os << "Harta [" << h.getNumeBiom() << "] (" << h.latime << "x" << h.inaltime << "):\n";
    for (int y = 0; y < h.inaltime; ++y) {
        for (int x = 0; x < h.latime; ++x) {
            if (h.mineConstruite[y][x]) {
                os << "$ ";
            } else {
                os << Harta::getSimbolTeren(h.grila[y][x]) << ' ';
            }
        }
        os << '\n';
    }
    return os;
}