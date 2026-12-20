#include <Servo.h>

enum SemaforID {
    SemA = 0,
    SemB = 1,
    SemC = 2,
    SemD = 3,
    SemE = 4,
    SemF = 5,
    LiczbaSemaforow
};
enum swiatlo {
	Red = 0,
	Green = 1
};
enum RozjazdID {
    Zw1 = 0,
    Zw2 = 1,
    LiczbaRozjazdow
};
enum CzujnikID {
	Cz1 = 0,
	Cz2 = 1,
	Cz3 = 2,
	Cz4 = 3,
	Cz5 = 4,
	Cz6 = 5,
	LiczbaCzujnikow
};
enum odcinekID {
	Rozjazd1 = 0,
	Tor1 = 1,
	Tor2 = 2,
	Rozjazd2 = 3,
    LiczbaOdcinkow
};

const int dataPin = 2; //pin do expandera pinów
const int latchPin = 3; //pin do expandera pinów
const int clockPin = 4; //pin do expandera pinów
byte stanRejestru = 0b00000000; //stan rejestru, 8 bitów, każdy bit odpowiada za jeden pin expandera

Servo napedzwrotnicy[LiczbaRozjazdow];
const int pinySerw[LiczbaRozjazdow] = { A0,A1 }; //piny serw do sterowania rozjazdami

const int katyRozjazdow[LiczbaRozjazdow][2] = {
    //na wprost, na bok
       { 90   ,   135 },
       { 90   ,   135 } };                      //kąty serw do sterowania rozjazdami

const int sygnalyPiny[LiczbaSemaforow][2] = {
	//pin czerwony, pin zielony
	   { 100, 101 }, //semafor1
	   { 102 , 103 }, //semafor2
       { 104 , 105 }, //semafor3    
	   { 106 , 107 }, //semafor4
	   { A2, A3 }, //semafor5
	   { A4, A5 }  //semafor6
};

const int czujnikiOdcinki
//macierz możliwych przebiegów między semaforami, 1 = możliwy przebieg, 0 = brak przebiegu
					   //semafor początkowy, semafor końcowy
const bool mozliwyPrzebieg[LiczbaSemaforow][LiczbaSemaforow] = {
//SemA, SemB, SemC, SemD, SemE, SemF
	{ 0 , 1 , 1 , 0 , 0 , 0 }, //SemA
	{ 0 , 0 , 0 , 0 , 0 , 1 }, //SemB
	{ 0 , 0 , 0 , 0 , 0 , 1 }, //SemC
	{ 1 , 0 , 0 , 0 , 0 , 0 }, //SemD
	{ 1 , 0 , 0 , 0 , 0 , 0 }, //SemE
	{ 0 , 0 , 0 , 1 , 1 , 0 }  //SemF
}; 

/*
int Red1 = 11;                //semafor1 czerwona komora
int Orange1 = 12;             //semafor1 pomaranczowa komora
int Green1 = 10;              //semafor1 zielona komora
int White1 = 13;              //semafor1 biała komora
int rozjazd1 = 3;             //pin serva rozjazdu1
int rozjazd2 = 2;  
int utwierdzenieprzebieg1 = 9;  przycisk od ustawiania przebiegu1
int zmianarozjazd1 = 8;         przycisk od zmiany stanu rozjazdu1
int czujnik1 = 7;               pin czujnika przy semaforze, wjazd na rozjazd
int czujnik2 = 6;               pin czujnika przy wyjeździe z strefy rozjazdu
int zwalnianieprzebiegu = 5     przycisk od zwalniania przebiegu
int utwardzenieprzebiegSz=4     przycisk od ustawiania przebiegu Sz
*/
const int LiczbaCzujnikow = 6; //liczba przycisków /czujników 
const int czujnikiPiny[LiczbaCzujnikow] = { 7 ,8 ,9 ,10 ,11 ,12 }; //piny konkretych czujnikow/przyciskow
bool aktualnyprzycisk[LiczbaCzujnikow] = { HIGH,HIGH,HIGH,HIGH,HIGH,HIGH }; //aktualny stan danego czujnika/przycisku
bool ostatniprzycisk[LiczbaCzujnikow] = { HIGH,HIGH,HIGH,HIGH,HIGH,HIGH }; //poprzedni stan danego czujnika/przycisku
unsigned long ostatniczasprzycisk[LiczbaCzujnikow] = { 0,0,0,0,0,0 };

bool semSz[LiczbaSemaforow] = { 0 };                //zmienne wyświetlania sygnału Sz dla każdego semafora
unsigned long semSzCzas[LiczbaSemaforow] = { 0 };   //zmienne wyświetlania sygnału Sz, odczytywanie czasu migania
bool semSzmig[LiczbaSemaforow] = { 0 };             //zmienne wyświetlania migania sygnału Sz

bool semS4[LiczbaSemaforow] = { 0 };                //zmienne wyświetlania sygnału S4 dla każdego semafora
unsigned long semS4Czas[LiczbaSemaforow] = { 0 };   //zmienne wyświetlania sygnału S4, odczytywanie czasu migania
bool semS4mig[LiczbaSemaforow] = { 0 };             //zmienne wyświetlania migania sygnału S4

bool rozjazdnabok[LiczbaRozjazdow] = { 0,0 };       //zmienna stanu rozjazdu
bool przebiegutwierdzony[1] = { 0 };                //zmienna stanu przebiegu, utwierdzony/brak przebiegu
int stanOdcinka[4] = {0};                           //zmienna stanu zajętości odcinka, 0 = wolny, 1 = przebieg, 2 = zajęty
String komenda = "";

void setup() {
    Serial.begin(9600);
    pinMode(dataPin, OUTPUT);
    pinMode(latchPin, OUTPUT);
    pinMode(clockPin, OUTPUT);
	for (int k = 0; k < LiczbaSemaforow; k++) {
        if (sygnalyPiny[k][Red] < 100) {
            pinMode(sygnalyPiny[k][Red], OUTPUT);
        }
        if (sygnalyPiny[k][Green] < 100) {
            pinMode(sygnalyPiny[k][Green], OUTPUT);
        }
		sem(k, "S1");
	}

    for (int i = 0; i < LiczbaCzujnikow; i++) {
        pinMode(czujnikiPiny[i], INPUT_PULLUP);
    }

    for (int n = 0; n < LiczbaRozjazdow; n++) {
		napedzwrotnicy[n].attach(pinySerw[n]);
        //napedzwrotnicy[n].write(katyRozjazdow[n][0]); //ustawienie rozjazdów w pozycji zasadniczej]
		rozjazdnabok[n] = 1;
		rozjazd(n, 0); //ustawienie rozjazdów w pozycji zasadniczej)

    }
}

void loop() {
    checkdataReceived();
    checkSensor();
        /*   
        if (Serial.available() > 0) {
            komenda = Serial.readStringUntil('\n');
            komenda.trim();
            komenda.toLowerCase();
            Serial.println("<< " + komenda + " + PC");
            if (komenda == "t1z") {
                stanOdcinka[0] = 1;
                Serial.println("// t1z");
            }
            else if (komenda == "t1w") {
                stanOdcinka[0] = 0;
                Serial.println("// t1w");
            }
            else if (komenda == "przebieg_train") {
                przebieg(0, "Train");
                Serial.println("// przebieg_train");
            }
            else if (komenda == "zmien_rozjazd") {
                if (!przebiegutwierdzony[0]) {
                    if (!rozjazdnabok[0]) {
                        rozjazd(1, 1);
                        Serial.println("Rozjazd 1 w pozycji bocznej");
                    }
                    else {
                        rozjazd(1, 0);
                        Serial.println("Rozjazd 1 w pozycji zasadniczej");
                    }
                }
                else {
                    Serial.println("Nie można zmienić rozjazdu z powodu przebiegu");
                }
            }
            else if(komenda == "czujnik_sem1") {              //czujnik wjazdu za semafor1
                if (!przebiegutwierdzony[0]) {
                    Serial.println("Pociąg przejechał sygnał S1 Stój!");
                }
                else {
                    if (!stanOdcinka[0]) {
                        sem(1, "S1");
                        stanOdcinka[0] = 1;
                        Serial.println("Pociąg wjechał za semafor1");
                    }
                    else {
                        Serial.println("Inny pociąg wjechał na zajęty odcinek!!!");
                    }
                }

            }
            else if(komenda == "czujnik_rozjkps") {              //czujnik wyjazdu z strefy rozjazdu
                if (stanOdcinka[0]) {
                    stanOdcinka[0] = 0;
                    przebiegutwierdzony[0] = 0;
                    Serial.println("Pociąg opuścił strefę rozjazdu, przebieg został rozwiązany");
                }
                else {
                    Serial.println("Błąd czujnika, nie ma pociagu w strefie rozjazdowej");
                }
            }
            else if (komenda == "przebieg_sz") {
                przebieg(0, "Sz");
                Serial.println("// przebieg_sz");
            }
            else if (komenda == "zwolnij_przebieg") {
                przebieg(0, "Cancel");
                Serial.println("// zwolnij_przebieg");
            }
        }
        */
    for (int p = 0; p < LiczbaSemaforow; p++) {
        if (semSz[p]) {
            if (millis() - semSzCzas[p] >= 500) {
                semSzCzas[p] = millis();
                if (semSzmig[p]) {
                    digWrite(sygnalyPiny[p][Red], HIGH);
                    semSzmig[p] = 0;
                }
                else {
                    digWrite(sygnalyPiny[p][Red], LOW);
                    semSzmig[p] = 1;
                }
            }
        }
        if (semS4[p]) {
            if (millis() - semS4Czas[p] >= 500) {
                semS4Czas[p] = millis();
                if (semS4mig[p]) {
                    digWrite(sygnalyPiny[p][Green], HIGH);
                    semS4mig[p] = 0;
                }
                else {
                    digWrite(sygnalyPiny[p][Green], LOW);
                    semS4mig[p] = 1;
                }
            }
        }
    }
/*
    for (int i = 0; i < LiczbaCzujnikow;i++) 
    { 
        czujnik(i); 
    }
*/
}

void sem(int semafor, String sygnal) {
    if (sygnal == "off") {
        digWrite(sygnalyPiny[semafor][Red], LOW);
		digWrite(sygnalyPiny[semafor][Green], LOW);
        semSz[semafor] = 0;
        semS4[semafor] = 0;

    }
    else if (sygnal == "S1") 
    { 
        sem(semafor, "off"); 
        digWrite(sygnalyPiny[semafor][Red], HIGH);
		Serial.println("//semafor:" + String(semafor) + ":S1");
    }
    else if (sygnal == "S2") 
    { 
        sem(semafor, "off"); 
        digWrite(sygnalyPiny[semafor][Green], HIGH); 
		Serial.println("//semafor:" + String(semafor) + ":S2");
    }
    else if (sygnal == "Sz") 
    { 
        sem(semafor, "off"); 
        digWrite(sygnalyPiny[semafor][Red], HIGH); 
        semSz[semafor] = 1;
		Serial.println("//semafor:" + String(semafor) + ":Sz");
    }
    else if (sygnal == "S4") 
    { 
        sem(semafor, "off"); 
        semS4[semafor] = 1; 
		Serial.println("//semafor:" + String(semafor) + ":S4");
    }
}

void rozjazd(int roz, bool pos) {
    /*
    if (pos == 0) {
        napedzwrotnicy.write(90);
        rozjazdnabok[roz] = 0;
        Serial.println("Rozjazd 1 w pozycji zasadniczej");
    }
    if (pos == 1) {
        napedzwrotnicy.write(135);
        rozjazdnabok[roz] = 1;
        Serial.println("Rozjazd 1 w pozycji bocznej");
    }
    */
    if (roz == 0) {
        if (stanOdcinka[0] == 0) {
            if (!rozjazdnabok[roz]) {
                napedzwrotnicy[roz].write(135);
                rozjazdnabok[roz] = 1;
                Serial.println("Rozjazd 1 w pozycji bocznej");
                Serial.println("//rozjazd:0:1");        //wysyłanie informacji o stanie rozjazdu do PulpituPC
            }
            else {
                napedzwrotnicy[roz].write(90);
                rozjazdnabok[roz] = 0;
                Serial.println("Rozjazd 1 w pozycji zasadniczej");
                Serial.println("//rozjazd:0:0");        //wysyłanie informacji o stanie rozjazdu do PulpituPC
            }
        }
        else {
            Serial.println("Nie można zmienić rozjazdu z powodu przebiegu lub zajęcia odcinka");
        }
    }
    if (roz == 1) {
        if (stanOdcinka[3] == 0) {
            if (!rozjazdnabok[roz]) {
                napedzwrotnicy[roz].write(135);
                rozjazdnabok[roz] = 1;
                Serial.println("Rozjazd 2 w pozycji bocznej");
                Serial.println("//rozjazd:1:1");        //wysyłanie informacji o stanie rozjazdu do PulpituPC
            }
            else {
                napedzwrotnicy[roz].write(90);
                rozjazdnabok[roz] = 0;
                Serial.println("Rozjazd 2 w pozycji zasadniczej");
                Serial.println("//rozjazd:1:0");        //wysyłanie informacji o stanie rozjazdu do PulpituPC
            }
        }
        else {
            Serial.println("Nie można zmienić rozjazdu z powodu przebiegu lub zajęcia odcinka");
        }
    }
}

void przebieg(int SemaforPocz, String typ) {

    }

void czujnik() {

    /*
    aktualnyprzycisk[czuj] = digitalRead(pinCzujniki[czuj]);
    if (aktualnyprzycisk[czuj] == HIGH && ostatniprzycisk[czuj] == LOW && millis() - ostatniczasprzycisk[czuj] > 300) {
        ostatniczasprzycisk[czuj] = millis();
        if (czuj == 0) {              //utwardzenie przebiegu
            przebieg(0, "Train");
        }
        if (czuj == 1) {              //zmiana stanu rozjazdu
            if (!przebiegutwierdzony[0]) {
                if (!rozjazdnabok[0]) {
                    rozjazd(1, 1);
                    Serial.println("Rozjazd 1 w pozycji bocznej");
                }
                else {
                    rozjazd(1, 0);
                    Serial.println("Rozjazd 1 w pozycji zasadniczej");
                }
            }
            else {
                Serial.println("Nie można zmienić rozjazdu z powodu przebiegu");
            }
        }
        if (czuj == 2) {              //czujnik wjazdu za semafor1
            if (!przebiegutwierdzony[0]) {
                Serial.println("Pociąg przejechał sygnał S1 Stój!");
            }
            else {
                if (!stanOdcinka[0]) {
                    sem(1, "S1");
                    stanOdcinka[0] = 1;
                    Serial.println("Pociąg wjechał za semafor1");
                }
                else {
                    Serial.println("Inny pociąg wjechał na zajęty odcinek!!!");
                }
            }

        }
        if (czuj == 3) {              //czujnik wyjazdu z strefy rozjazdu
            if (stanOdcinka[0]) {
                stanOdcinka[0] = 0;
                przebiegutwierdzony[0] = 0;
                Serial.println("Pociąg opuścił strefę rozjazdu, przebieg został rozwiązany");
            }
            else {
                Serial.println("Błąd czujnika, nie ma pociagu w strefie rozjazdowej");
            }
        }
        if (czuj == 4) {              //zwolnienie przebiegu
            przebieg(0, "Cancel");
        }
        if (czuj == 5) {              //sygnal zastepczy
            przebieg(0, "Sz");
        }
    }
    ostatniprzycisk[czuj] = aktualnyprzycisk[czuj];
    */
}

void checkdataReceived() {
    if (Serial.available() > 0) {
        String komenda = Serial.readStringUntil('\n');
        komenda.trim();
        Serial.println("<< " + komenda + " + PC");
        int dwukropekIndex = komenda.indexOf(':');
        int dwukropekIndex2 = komenda.indexOf(':', dwukropekIndex + 1);
        if (dwukropekIndex != -1 && dwukropekIndex2 != -1) {
            String komenda1 = komenda.substring(0, dwukropekIndex);
            String komenda2 = komenda.substring(dwukropekIndex + 1, dwukropekIndex2);
            String komenda3 = komenda.substring(dwukropekIndex2 + 1);
            if (komenda1 == "sem") {
                int semafor = komenda2.toInt();
                String sygnal = komenda3;
                sem(semafor, sygnal);
            }
            else if (komenda1 == "rozjazd") {
                int rozjazdID = komenda2.toInt();
                bool pos = komenda3.toInt();
                rozjazd(rozjazdID, pos);
            }
            else if (komenda1 == "przebieg") {
                int przebiegID = komenda2.toInt();
                String typ = komenda3;
                przebieg(przebiegID, typ);
            }
        }
    }
}

void digWrite(uint8_t pin, uint8_t value) {

    if (pin < 100) 
    {
        digitalWrite(pin, value);
    }
	else if (pin >= 100 && pin < 108)
	{
        int bit = pin - 100;
        bitWrite(stanRejestru, bit, value);

        digitalWrite(latchPin, LOW);
        shiftOut(dataPin, clockPin, MSBFIRST, stanRejestru);
        digitalWrite(latchPin, HIGH);
	}
}
void checkSensor() {
    for (int i = 0; i < LiczbaCzujnikow; i++) {
        aktualnyprzycisk[i] = digitalRead(czujnikiPiny[i]);
        if (aktualnyprzycisk[i] != ostatniprzycisk[i] && millis() - ostatniczasprzycisk[i] > 300) {
            ostatniczasprzycisk[i] = millis();
            if (ostatniprzycisk[i] == HIGH) {       //moment aktywacji czujnika
				Serial.println("Czujnik " + String(i) + " aktywowany");
                Sensor(i, true);
            }
            else {                                   //moment dezaktywacji czujnika
                Serial.println("Czujnik " + String(i) + " dezaktywowany");
                Sensor(i, false);
            }
            ostatniprzycisk[i] = aktualnyprzycisk[i];
        }
    }
}
void Sensor(int i, bool akt) {

}