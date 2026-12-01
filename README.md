# Map Fight 

**Map Fight** este un joc de strategie turn-based în consolă în care doi jucători conduc facțiuni distincte pe o hartă generată procedural, cu scopul de a-și dezvolta economia, a cerceta tehnologii și a elimina armata adversă.

---

## Cum funcționează jocul

La începutul unei partide, jucătorii configurează:
- **Biomul hărții:** Temperat, Vulcanic, Arctic sau Arhipelag (influențează distribuția terenului).
- **Dimensiunea hărții:** între `5x5` și `20x20`.
- **Facțiunile:** fiecare jucător își alege o facțiune cu unități și aur inițial proprii.

### Mecanici principale
- **Teren și hartă tactică:** Harta conține câmpii (`.`), păduri (`P`), munți (`^`), apă (`~`) și mine (`$`). Terenul influențează costul de deplasare și bonusul de apărare al unităților.
- **Vreme dinamică:** Vremea se actualizează la începutul fiecărei runde și modifică eficiența atacurilor la distanță și costul de mișcare.
- **Tipuri de unități:**
  - **Soldat (`[S]`):** unitate de linie întâi, cu armură care reduce daunele primite.
  - **Arcaș (`[A]`):** unitate de distanță, cu bonus de atac când lovește de la distanță optimă.
  - **Mag (`[M]`):** unitate specială (necesită cercetarea tehnologiilor *Meditație* sau *Filozofie*), capabilă să vindece aliații răniți și să convertească unități inamice adiacente.
  - Unitățile acumulează experiență (**XP**) în luptă și promovează automat prin ranguri (*Recrut* → *Veteran* → *Elită*).
- **Economie și mine:** Fiecare facțiune primește venit în aur la final de rundă. Jucătorii pot construi mine pe munți (40 aur) dacă au o unitate aliată adiacentă, crescând permanent producția de aur.
- **Arbore tehnologic:** Facțiunile pot cerceta tehnologii care acordă bonusuri de viață, atac sau rază trupelor și deblochează recrutarea și abilitățile Magilor.
- **Condiție de victorie:** Partida se încheie când una dintre facțiuni rămâne fără unități în viață.

---
## Comenzi în timpul turei

În fiecare tură, jucătorul activ are acces la următorul meniu:
1. **Afișează starea completă și harta tactică** (vreme, unități, resurse, progres cercetare)
2. **Deplasează o unitate** (o dată pe tură, în limita punctelor de mișcare și a traseului accesibil)
3. **Atacă o unitate inamică** (o dată pe tură, dacă ținta este în raza de atac)
4. **Recrutează o unitate sau un Mag** în baza facțiunii
5. **Construiește o mină** pe un munte controlat (40 aur)
6. **Afișează clasamentul triburilor** după scorul de putere
7. **Încheie tura** (la trecerea într-o rundă nouă se actualizează vremea, veniturile, cercetarea și acțiunile unităților)
8. **Arbore Tehnologic** (vizualizare și pornire cercetare)
9. **Abilități Mag** (vindecare aliat sau conversie inamic adiacent)
0. **Ieșire din joc**

---

## Biblioteci externe utilizate

Proiectul folosește următoarele biblioteci externe, descărcate și integrate automat prin `CMake FetchContent` (nu necesită instalare manuală):

- **[nlohmann/json](https://github.com/nlohmann/json)** — încărcarea și parsarea datelor de joc din fișiere JSON (facțiuni, statistici de unități, arbore tehnologic).
- **[{fmt}](https://github.com/fmtlib/fmt)** — formatarea textului pentru mesajele de luptă, clasament și mesajele de eroare.

---

### Compilare și rulare din terminal

```bash
cmake -S . -B build
cmake --build build