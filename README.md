# Map Fight

**Map Fight** este un joc de strategie turn-based în consolă în care doi jucători conduc facțiuni distincte pe o hartă generată procedural, cu scopul de a-și dezvolta economia, a cerceta tehnologii și a obține victoria prin cucerirea bazei adverse, eliminarea armatei inamice sau dominare la scor.

---

## Cum funcționează jocul

La începutul unei partide, jucătorii configurează:
- **Biomul hărții:** Temperat, Vulcanic, Arctic sau Arhipelag (influențează distribuția terenului).
- **Dimensiunea hărții:** între `5x5` și `20x20`.
- **Facțiunile:** fiecare jucător își alege o facțiune definită în `assets/` cu unități, șabloane de recrutare și aur inițial proprii.

### Mecanici principale
- **Teren și hartă tactică:** Harta conține câmpii (`.`), păduri (`#`), munți (`^`), apă (`~`) și mine (`$`). Unitățile Jucătorului 1 sunt afișate cu majuscule (`S`, `A`, `K`, `M`, `C`), iar cele ale Jucătorului 2 cu minuscule. Terenul influențează costul de deplasare (calculat prin traseu minim, ocolind inamicii și apa) și bonusul de apărare.
- **Vreme dinamică:** Vremea se actualizează la începutul fiecărei runde și modifică eficiența atacurilor la distanță și costul de mișcare.
- **Tipuri de unități:**
  - **Soldat (`[S]`):** unitate de linie întâi, cu armură care reduce daunele primite.
  - **Arcaș (`[A]`):** unitate de distanță, cu bonus de atac când lovește de la distanță optimă.
  - **Cavaler (`/>`):** unitate rapidă de șoc, cu bonus la atacul corp la corp.
  - **Catapultă (`[C]`):** unitate de asediu cu rază mare și daune ridicate de la distanță, vulnerabilă de aproape.
  - **Mag (`[M]`):** unitate specială (necesită cercetarea tehnologiilor *Meditație* sau *Filozofie*), capabilă să vindece aliații răniți și să convertească unități inamice adiacente (doar dacă nu s-a deplasat în tura curentă; unitatea convertită nu poate acționa imediat).
  - Unitățile acumulează experiență (**XP**) în luptă și promovează automat prin ranguri (*Recrut* → *Veteran* → *Elită*).
- **Economie și mine:** Fiecare facțiune primește venit în aur la final de rundă. Jucătorii pot construi mine pe munți (cost configurabil în `assets/config.json`, implicit 40 aur) dacă au o unitate aliată adiacentă, crescând permanent producția de aur.
- **Arbore tehnologic:** Facțiunile pot cerceta tehnologii definite în `assets/tehnologii.json` care acordă bonusuri de viață, atac sau rază trupelor și deblochează recrutarea și abilitățile Magilor.
- **Condiții de victorie:** Partida se încheie când:
  1. o facțiune cucerește baza adversă (menținând o unitate pe baza inamică timp de o tură de asediu),
  2. una dintre facțiuni rămâne fără unități în viață, sau
  3. se atinge limita de ture din `assets/config.json` (implicit 30), caz în care câștigă facțiunea cu scorul de putere mai mare.

---

## Comenzi în timpul turei

Selecția unităților pentru deplasare, atac și abilități se face după coordonatele `(X, Y)` de pe harta tactică. În fiecare tură, jucătorul activ are acces la următorul meniu:
1. **Afișează starea completă și harta tactică** (vreme, unități, resurse, progres cercetare)
2. **Deplasează o unitate** (o dată pe tură, în limita punctelor de mișcare și a traseului accesibil)
3. **Atacă o unitate inamică** (o dată pe tură, dacă ținta este în raza de atac)
4. **Recrutează o unitate sau un Mag** în baza facțiunii (o dată pe tură, dacă baza este liberă)
5. **Construiește o mină** pe un munte controlat (40 aur)
6. **Afișează clasamentul triburilor** după scorul de putere
7. **Încheie tura** (la trecerea într-o rundă nouă se procesează asediile de baze și se actualizează vremea, veniturile, cercetarea și acțiunile unităților)
8. **Arbore Tehnologic** (vizualizare și pornire cercetare)
9. **Abilități Mag** (vindecare aliat sau conversie inamic adiacent)
0. **Ieșire din joc**

---

## Biblioteci externe

Proiectul folosește următoarele biblioteci externe, descărcate și integrate automat prin `CMake FetchContent` (nu necesită instalare manuală):
- [nlohmann/json](https://github.com/nlohmann/json) (`v3.11.3`) — parsare fișiere JSON (`assets/config.json`, `assets/factiuni.json`, `assets/tehnologii.json` și fișierele de facțiuni)
- [fmt](https://github.com/fmtlib/fmt) (`v11.1.2`) — formatare mesaje și excepții (`fmt/core.h`)

## Resurse și inspirație
- Regulile de joc (recrutare în bază, cucerire/asediu de 1 tură, arbore tehnologic și mecanica de conversie a Magului) sunt inspirate din [The Battle of Polytopia](https://polytopia.io/).

---

## Compilare și rulare din terminal

```bash
cmake -S . -B build
cmake --build build
./build/oop_main
```

Pentru rularea testelor de regresie:

```bash
./build/oop_test
```