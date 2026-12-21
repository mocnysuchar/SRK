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
enum stanOdc {
	Wolny = 0,
	Przebieg = 1,
	Zajety = 2
};
enum stronyCzujnika {
	Lewo = 0,
	Prawo = 1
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
	   { 101, 102 }, //semafor1
	   { 104 , 103 }, //semafor2
       { 106 , 105 }, //semafor3    
	   { 107 , 100 }, //semafor4
	   { A2, A3 }, //semafor5
	   { A4, A5 }  //semafor6
};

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

const int czujnikiOdcinki[LiczbaCzujnikow][2] = {
    { -1 , Rozjazd1 },
    { Rozjazd1 , Tor1 },
    { Rozjazd1 , Tor2 },
    { Tor1 , Rozjazd2 },
    { Tor2 , Rozjazd2 },
    { Rozjazd2 , -1 }
};

bool czujnikStronaPoc[LiczbaCzujnikow] = { 0 }; //zmienna przechowująca stronę skąd przyjeżdza pociąg na czujnik, 0 = lewa strona, 1 = prawa strona

int stanOdcinka[4] = { 0 };                     //zmienna stanu zajętości odcinka, 0 = wolny, 1 = przebieg, 2 = zajęty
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
		semafor(k, "S1");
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
}

void semafor(int sem, String sygnal) {
    if (sygnal == "off") {
        digWrite(sygnalyPiny[sem][Red], LOW);
		digWrite(sygnalyPiny[sem][Green], LOW);
        semSz[sem] = 0;
        semS4[sem] = 0;

    }
    else if (sygnal == "S1") 
    { 
        semafor(sem, "off"); 
        digWrite(sygnalyPiny[sem][Red], HIGH);
		Serial.println("//semafor:" + String(sem) + ":S1");
    }
    else if (sygnal == "S2") 
    { 
        semafor(sem, "off"); 
        digWrite(sygnalyPiny[sem][Green], HIGH); 
		Serial.println("//semafor:" + String(sem) + ":S2");
    }
    else if (sygnal == "Sz") 
    { 
        semafor(sem, "off"); 
        digWrite(sygnalyPiny[sem][Red], HIGH); 
        semSz[sem] = 1;
		Serial.println("//semafor:" + String(sem) + ":Sz");
    }
    else if (sygnal == "S4") 
    { 
        semafor(sem, "off"); 
        semS4[sem] = 1; 
		Serial.println("//semafor:" + String(sem) + ":S4");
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
            if (komenda1 == "semafor") {
                int sem = komenda2.toInt();
                String sygnal = komenda3;
                semafor(sem, sygnal);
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
    if (czujnikiOdcinki[i][Lewo] == -1) {
        if (akt) {
            if (stanOdcinka[czujnikiOdcinki[i][Prawo]] == 0 || stanOdcinka[czujnikiOdcinki[i][Prawo]] == 1) {
                czujnikStronaPoc[i] = Prawo;
                Serial.println("Pociąg wjeżdza na odcinek " + String(czujnikiOdcinki[i][Prawo]));
                Serial.println("//odcinek:" + String(czujnikiOdcinki[i][Prawo]) + ":2");
                stanOdcinka[czujnikiOdcinki[i][Prawo]] = 2;
            }
            else {
                czujnikStronaPoc[i] = Lewo;
                Serial.println("Pociąg wyjeżdza na szlak");
            }
		}
        else if (!akt) {
            if (czujnikStronaPoc[i] == Prawo) {
                Serial.println("Pociąg wjechał na odcinek " + String(czujnikiOdcinki[i][Prawo]));
            }
            else if (czujnikStronaPoc[i] == Lewo) {
                Serial.println("Pociąg wyjechał na szlak");
                Serial.println("//odcinek:" + String(czujnikiOdcinki[i][Prawo]) + ":0");
                stanOdcinka[czujnikiOdcinki[i][Prawo]] = 0;
            }
        }
    }
    else if (czujnikiOdcinki[i][Prawo] == -1) {
        if (akt) {
            if (stanOdcinka[czujnikiOdcinki[i][Lewo]] == 0 || stanOdcinka[czujnikiOdcinki[i][Lewo]] == 1) {
                czujnikStronaPoc[i] = Lewo;
                Serial.println("Pociąg wjeżdza na odcinek " + String(czujnikiOdcinki[i][Lewo]));
                Serial.println("//odcinek:" + String(czujnikiOdcinki[i][Lewo]) + ":2");
                stanOdcinka[czujnikiOdcinki[i][Lewo]] = 2;
            }
            else {
                czujnikStronaPoc[i] = Prawo;
                Serial.println("Pociąg wyjeżdza na szlak");
            }
        }
        else if (!akt) {
            if (czujnikStronaPoc[i] == Lewo) {
                Serial.println("Pociąg wjechał na odcinek " + String(czujnikiOdcinki[i][Lewo]));
            }
            else if (czujnikStronaPoc[i] == Prawo) {
                Serial.println("Pociąg wyjechał na szlak");
                Serial.println("//odcinek:" + String(czujnikiOdcinki[i][Lewo]) + ":0");
                stanOdcinka[czujnikiOdcinki[i][Lewo]] = 0;
            }
        }
    }
    else if (czujnikiOdcinki[i][Lewo] != -1 && czujnikiOdcinki[i][Prawo] != -1) {
        if (akt) {
            if (stanOdcinka[czujnikiOdcinki[i][Lewo]] == 2 && stanOdcinka[czujnikiOdcinki[i][Prawo]] != 2) {
                czujnikStronaPoc[i] = Prawo;
                Serial.println("Pociąg wjeżdza na odcinek " + String(czujnikiOdcinki[i][Prawo]));
                Serial.println("//odcinek:" + String(czujnikiOdcinki[i][Prawo]) + ":2");
                stanOdcinka[czujnikiOdcinki[i][Prawo]] = 2;
            }
            else if (stanOdcinka[czujnikiOdcinki[i][Lewo]] != 2 && stanOdcinka[czujnikiOdcinki[i][Prawo]] == 2) {
                czujnikStronaPoc[i] = Lewo;
                Serial.println("Pociąg wjeżdza na odcinek " + String(czujnikiOdcinki[i][Lewo]));
                Serial.println("//odcinek:" + String(czujnikiOdcinki[i][Lewo]) + ":2");
                stanOdcinka[czujnikiOdcinki[i][Lewo]] = 2;
            }
        }
        else if (!akt) {
            if (czujnikStronaPoc[i] == Prawo) {
                Serial.println("Pociąg wjechał na odcinek " + String(czujnikiOdcinki[i][Prawo]));
                Serial.println("//odcinek:" + String(czujnikiOdcinki[i][Lewo]) + ":0");
                stanOdcinka[czujnikiOdcinki[i][Lewo]] = 0;
            }
            else if (czujnikStronaPoc[i] == Lewo) {
                Serial.println("Pociąg wjechał na odcinek " + String(czujnikiOdcinki[i][Lewo]));
                Serial.println("//odcinek:" + String(czujnikiOdcinki[i][Prawo]) + ":0");
                stanOdcinka[czujnikiOdcinki[i][Prawo]] = 0;
            }
        }
    }
}