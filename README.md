- Schemat kabli https://wokwi.com/projects/483948472351806465
# Plan rozwoju projektu SRK i makiety kolejowej

## Etap 1: Zaprogramowanie logiki mijanki (Arduino + Pulpit C#)
- [x] **Odcinki torowe:** Pełna obsługa 4 podstawowych odcinków (Rozjazd 1, Tor 1, Tor 2, Rozjazd 2).
- [x] **Czujniki i przyciski:** Działający odczyt w trybie `INPUT_PULLUP` z filtrowaniem drgania styków (`millis()`), wykrywaniem wjazdu (oba odcinki zajęte) i zjazdu (zwolnienie poprzedniego).
- [x] **Semafory i wyjścia:** Sterowanie diodami bezpośrednio przez Arduino oraz przez rejestr przesuwny 74HC595 (`digWrite`).
- [x] **Rozjazdy:** Sterowanie napędami (serwomechanizmami) z blokadą zmiany położenia przy utwierdzonym przebiegu lub zajętym odcinku.
- [x] **Logika przebiegów:**
  - [x] Sprawdzanie wolności drogi przebiegu i ustawienia rozjazdów.
  - [x] Utwierdzanie przebiegu, wyświetlanie sygnałów na semaforach (`S1`, `S2`, `S4`, `Sz`).
  - [x] Samoczynne wygaszenie semafora po wjeździe pociągu i sekwencyjne zwalnianie odcinków.
  - [x] Możliwość ręcznego rozwiązania/zwolnienia przebiegu.
- [x] **Komunikacja z pulpitem C#:** Pełna synchronizacja stanów semaforów, rozjazdów i zajętości torów.

---

## Etap 2: Rozbudowa o pętlę z jedną mijanką (logika i testy)
- [ ] **Topologia układu:** Rozszerzenie tablic odcinków i macierzy przebiegów o odcinek pętli (wyjazd z mijanki → szlak/pętla → powrót do mijanki).
- [ ] **Czujniki na pętli:** Dodanie czujników kontrolujących przejazd po łuku i zbliżanie się do semaforów wjazdowych.
- [ ] **Przepływ ruchu:** Zaprogramowanie ciągłego obiegu pociągu (lub dwóch pociągów mijających się na stacji).
- [ ] **Testy „na sucho”:** Przetestowanie pełnych cykli jazdy na płytce stykowej (przyciski jako czujniki) pod kątem braku konfliktów i błędnych zajętości.

---

## Etap 3: Druk 3D i budowa fizycznej mijanki
- [ ] **Projekt i druk 3D:** Wydrukowanie segmentów torów, podkładów i rozjazdów dopasowanych do napędów.
- [ ] **Montaż mechaniczny:**
  - [ ] Złożenie torowiska mijanki.
  - [ ] Zamontowanie serwomechanizmów pod rozjazdami i wyregulowanie kątów (`na wprost` / `na bok`).
  - [ ] Osadzenie fizycznych semaforów i docelowych czujników zajętości toru.
- [ ] **Okablowanie:** Podłączenie wszystkich elementów na stałe (semafory z osobnymi rezystorami, czujniki, rozjazdy, osobne zasilanie dla serw).
- [ ] **Kalibracja:** Testy przejezdności taboru i poprawności działania całej mijanki pod kontrolą pulpitu SRK.

---

## Etap 4: Inteligentna lokomotywa (ESP32 / Arduino Pro Micro)
- [ ] **Wybór elektroniki i zasilania:** Dobór mikrokontrolera (ESP32 z Wi-Fi jako najbardziej elastyczna opcja lub Pro Micro), mostka H do silnika i akumulatora.
- [ ] **Sterowanie bezprzewodowe (Wi-Fi):**
  - [ ] Zdalna jazda ręczna (kierunek, prędkość, światła/funkcje) np. z poziomu aplikacji w C# lub panelu WWW.
  - [ ] Komunikacja lokomotywy z centralką/pulpitem SRK.
- [ ] **Jazda automatyczna (ATP / powiązanie z semaforami):**
  - [ ] Przekazywanie informacji o sygnale na najbliższym semaforze do lokomotywy.
  - [ ] Automatyczne zatrzymanie przed sygnałem `S1` (Stój).
  - [ ] Dostosowanie prędkości do wyświetlanego sygnału (`S2`, `S4`, `Sz`) i płynne ruszanie po podaniu zezwolenia.
- [ ] **Testy końcowe:** Przejazdy automatyczne i mieszane (ręczne + SRK) po pełnej pętli z mijanką.


## Narzędzia i baza (zakup jednorazowy na całą makietę)

### 1. Narzędzia warsztatowe
- [ ] **Lutownica kolbowa** (z regulacją temperatury, np. 60 W) + gąbka lub czyścik mosiężny do grotu
- [ ] **Odsysacz do cyny** lub **plecionka rozlutownicza** (do poprawek)
- [ ] **Multimetr cyfrowy** (do sprawdzania napięć, ciągłości obwodów i wykrywania zwarć)
- [x] **Ściągacz izolacji** (lub precyzyjne szczypce)
- [x] **Obcinaczki boczne** (precyzyjne, do przycinania nóżek elementów i przewodów)
- [ ] **Pęseta** (do przytrzymywania drobnych elementów przy lutowaniu)
- [ ] **Uchwyt „trzecia ręka”** (do wygodnego lutowania przewodów i diod do semaforów)
- [ ] **Zestaw wkrętaków precyzyjnych** (do śrubek przy serwach SG90 i złączkach śrubowych)
- [x] **Pistolet do kleju na gorąco + laski kleju** (do montażu czujników, przewodów i uchwytów)

### 2. Jednorazowe materiały montażowe i opisowe
- [ ] **Cyna** (z topnikiem) + **kalafonia / topnik**
- [ ] **Koszulki termokurczliwe** (zestaw różnych średnic) i **taśma izolacyjna**
- [x] **Opaski zaciskowe (trytytki)** (do spięcia wiązek pod makietą)
- [ ] **Taśma malarska / etykiety + cienkopis** (do trwałego opisywania kabli i kostek)

### 3. Baza elektroniki (kupowane raz dla całego projektu)
- [ ] **Mikrokontroler główny:** Arduino Mega 2560 (54 piny cyfrowe, 8 KB SRAM — spokojnie wystarczy na rozbudowę całej stacji bez ciągłego dokładania expanderów) + kabel USB
- [ ] **Zasilacz 5 V (min. 2–3 A)** (osobne zasilanie dla serw i diod, żeby nie przeciążać USB i stabilizatora w Arduino)
- [ ] **Moduł zasilania / listwa rozdzielcza 5 V i GND** (szyna, do której raz podpinasz zasilacz i z której rozprowadzasz napięcie pod całą makietę)
- [ ] **Duża płytka stykowa (breadboard 830 otworów)** – do testowania nowych elementów przed wlutowaniem
- [ ] **Zestaw przewodów połączeniowych (jumper wires)** (męsko-męskie, męsko-żeńskie, żeńsko-żeńskie) + szpulka cienkiego przewodu do okablowania pod makietą
- [ ] **Zapas uniwersalnych płytek prototypowych** (do zlutowania głównego modułu sterującego na stałe)
- [ ] 