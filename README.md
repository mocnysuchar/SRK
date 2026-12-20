- Schemat kabli https://wokwi.com/projects/483948472351806465
# Plan rozwoju projektu SRK i makiety kolejowej

## Etap 1: Zaprogramowanie logiki mijanki (Arduino + Pulpit C#)
- [x] **Odcinki torowe:** Pełna obsługa 4 podstawowych odcinków (Rozjazd 1, Tor 1, Tor 2, Rozjazd 2).
- [x] **Czujniki i przyciski:** Działający odczyt w trybie `INPUT_PULLUP` z filtrowaniem drgania styków (`millis()`), wykrywaniem wjazdu (oba odcinki zajęte) i zjazdu (zwolnienie poprzedniego).
- [x] **Semafory i wyjścia:** Sterowanie diodami bezpośrednio przez Arduino oraz przez rejestr przesuwny 74HC595 (`digWrite`).
- [x] **Rozjazdy:** Sterowanie napędami (serwomechanizmami) z blokadą zmiany położenia przy utwierdzonym przebiegu lub zajętym odcinku.
- [ ] **Logika przebiegów:**
  - [ ] Sprawdzanie wolności drogi przebiegu i ustawienia rozjazdów.
  - [ ] Utwierdzanie przebiegu, wyświetlanie sygnałów na semaforach (`S1`, `S2`, `S4`, `Sz`).
  - [ ] Samoczynne wygaszenie semafora po wjeździe pociągu i sekwencyjne zwalnianie odcinków.
  - [ ] Możliwość ręcznego rozwiązania/zwolnienia przebiegu.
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