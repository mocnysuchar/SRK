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
const char* nazwOdc[LiczbaOdcinkow] = {
	"Zw1",
	"Tor 1",
	"Tor 2",
	"Zw2"
};
const char* nazwSem[LiczbaSemaforow] = {
	"Semafor A",
	"Semafor B",
	"Semafor C",
	"Semafor D",
	"Semafor E",
	"Semafor F"
};
const char* nazwRoz[LiczbaRozjazdow] = {
	"Zw1",
	"Zw2"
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
	   { A5, A4 }, //semafor5
	   { A2, A3 }  //semafor6
};

//macierz możliwych przebiegów między semaforami, 1 = możliwy przebieg, 0 = brak przebiegu
					   //semafor początkowy, semafor końcowy
const bool mozliwyPrzebieg[LiczbaSemaforow][LiczbaSemaforow] = {
	//SemA, SemB, SemC, SemD, SemE, SemF
		{ 0 ,  0 ,  0 ,  1 ,   1 ,   0 }, //SemA
		{ 1 ,  0 ,  0 ,  0 ,   0 ,   0 }, //SemB
		{ 1 ,  0 ,  0 ,  0 ,   0 ,   0 }, //SemC
		{ 0 ,  0 ,  0 ,  0 ,   0 ,   1 }, //SemD
		{ 0 ,  0 ,  0 ,  0 ,   0 ,   1 }, //SemE
		{ 0 ,  1 ,  1 ,  0 ,   0 ,   0 }  //SemF
};

// [semPocz (wiersz)][semKonc (kolumna)][odcinek]
const int8_t przebiegOdcinki[LiczbaSemaforow][LiczbaSemaforow][4] = {
	//		SemA,		SemB,			SemC,				SemD,				SemE,					SemF
	{ { -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ Rozjazd1,Tor1,-1,-1 },{ Rozjazd1,Tor2,-1,-1 },{ -1,-1,-1,-1 } },		//SemA
	{ { Rozjazd1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 } },					//SemB
	{ { Rozjazd1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 } },					//SemC
	{ { -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ Rozjazd2,-1,-1,-1 } },					//SemD
	{ { -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ Rozjazd2,-1,-1,-1 } },					//SemE
	{ { -1,-1,-1,-1 },{ Rozjazd2,Tor1,-1,-1 },{ Rozjazd2,Tor2,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 },{ -1,-1,-1,-1 } }			//SemF
};

// [semPocz (wiersz)][semKonc (kolumna)][rozjazd]
const int8_t przebiegRozjazdy[LiczbaSemaforow][LiczbaSemaforow][LiczbaRozjazdow] = {
	//	SemA,	SemB,		SemC,		SemD,	SemE,		SemF
	{ { -1,-1 },{ -1,-1 },{ -1,-1 },{ 0,-1 },{ 1,-1 },{ -1,-1 } },		//SemA
	{ { 0,-1 },{ -1,-1 },{ -1,-1 },{ -1,-1 },{ -1,-1 },{ -1,-1 } },		//SemB
	{ { 1,-1 },{ -1,-1 },{ -1,-1 },{ -1,-1 },{ -1,-1 },{ -1,-1 } },		//SemC
	{ { -1,-1 },{ -1,-1 },{ -1,-1 },{ -1,-1 },{ -1,-1 },{ -1, 1 } },		//SemD
	{ { -1,-1 },{ -1,-1 },{ -1,-1 },{ -1,-1 },{ -1,-1 },{ -1, 0 } },		//SemE
	{ { -1,-1 },{ -1, 1 },{ -1, 0 },{ -1,-1 },{ -1,-1 },{ -1,-1 } }		//SemF
};

const int8_t czujnikiOdcinki[LiczbaCzujnikow][2] = {
	{ -1 , Rozjazd1 },
	{ Rozjazd1 , Tor1 },
	{ Rozjazd1 , Tor2 },
	{ Tor1 , Rozjazd2 },
	{ Tor2 , Rozjazd2 },
	{ Rozjazd2 , -1 }
};

int8_t czujnikStronaPoc[LiczbaCzujnikow] = { -1, -1, -1, -1, -1, -1 }; //zmienna przechowująca stronę skąd przyjeżdza pociąg na czujnik, 0 = lewa strona, 1 = prawa strona

int8_t stanOdcinka[4] = { 0 };                     //zmienna stanu zajętości odcinka, 0 = wolny, 1 = przebieg, 2 = zajęty

String stanSemafor[LiczbaSemaforow] = { "" };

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

bool stanRozjazdu[LiczbaRozjazdow] = { 0,0 };       //zmienna stanu rozjazdu
String komenda = "";
int kierunekPociagu[LiczbaOdcinkow] = { 0 };		// 0 = Lewo, 1 = Prawo, -1 = Brak pociągu

void setup() {
	Serial.begin(115200);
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
		stanRozjazdu[n] = 1;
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
	else if (sygnal == "S1") {
		semafor(sem, "off");
		digWrite(sygnalyPiny[sem][Red], HIGH);
		Serial.print(F("//semafor:"));
		Serial.print(sem);
		Serial.println(F(":S1"));
		stanSemafor[sem] = "S1";
	}
	else if (sygnal == "S2") {
		semafor(sem, "off");
		digWrite(sygnalyPiny[sem][Green], HIGH);
		Serial.print(F("//semafor:"));
		Serial.print(sem);
		Serial.println(F(":S2"));
		stanSemafor[sem] = "S2";
	}
	else if (sygnal == "Sz") {
		semafor(sem, "off");
		digWrite(sygnalyPiny[sem][Red], HIGH);
		semSz[sem] = 1;
		Serial.print(F("//semafor:"));
		Serial.print(sem);
		Serial.println(F(":Sz"));
		stanSemafor[sem] = "Sz";
	}
	else if (sygnal == "S4") {
		semafor(sem, "off");
		semS4[sem] = 1;
		Serial.print(F("//semafor:"));
		Serial.print(sem);
		Serial.println(F(":S4"));
		stanSemafor[sem] = "S4";
	}
}

void rozjazd(int roz, bool pos) {
	if (roz == 0) {
		if (stanOdcinka[0] == 0) {
			if (!stanRozjazdu[roz]) {
				napedzwrotnicy[roz].write(135);
				stanRozjazdu[roz] = 1;
				Serial.println(F("Rozjazd 1 w pozycji bocznej"));
				Serial.println(F("//rozjazd:0:1"));        //wysyłanie informacji o stanie rozjazdu do PulpituPC
			}
			else {
				napedzwrotnicy[roz].write(90);
				stanRozjazdu[roz] = 0;
				Serial.println(F("Rozjazd 1 w pozycji zasadniczej"));
				Serial.println(F("//rozjazd:0:0"));        //wysyłanie informacji o stanie rozjazdu do PulpituPC
			}
		}
		else {
			Serial.println(F("Nie można zmienić rozjazdu z powodu przebiegu lub zajęcia odcinka"));
		}
	}
	if (roz == 1) {
		if (stanOdcinka[3] == 0) {
			if (!stanRozjazdu[roz]) {
				napedzwrotnicy[roz].write(135);
				stanRozjazdu[roz] = 1;
				Serial.println(F("Rozjazd 2 w pozycji bocznej"));
				Serial.println(F("//rozjazd:1:1"));        //wysyłanie informacji o stanie rozjazdu do PulpituPC
			}
			else {
				napedzwrotnicy[roz].write(90);
				stanRozjazdu[roz] = 0;
				Serial.println(F("Rozjazd 2 w pozycji zasadniczej"));
				Serial.println(F("//rozjazd:1:0"));        //wysyłanie informacji o stanie rozjazdu do PulpituPC
			}
		}
		else {
			Serial.println(F("Nie można zmienić rozjazdu z powodu przebiegu lub zajęcia odcinka"));
		}
	}
}

void przebieg(int semPocz, int semKonc) {
	bool prozjazd = 0;
	if (mozliwyPrzebieg[semPocz][semKonc] == 1) {
		for (int i = 0; i < 4; i++) {						//sprawdzenie czy można ustalić przebieg
			if (przebiegOdcinki[semPocz][semKonc][i] == -1) {
				break;
			}
			if (stanOdcinka[przebiegOdcinki[semPocz][semKonc][i]] != 0) {
				Serial.println(F("Nie można utwierdzić przebiegu z powodu zajęcia odcinków"));
				return;
			}
		}
		for (int n = 0; n < 2; n++) {
			if (przebiegRozjazdy[semPocz][semKonc][n] == -1) {
				continue;
			}
			if (przebiegRozjazdy[semPocz][semKonc][n] != stanRozjazdu[n]) {
				Serial.print(F("Rozjazd "));
				Serial.print(nazwRoz[n]);
				Serial.println(F(" nie pozwala ustawić przebiegu"));
				return;
			}
			if (przebiegRozjazdy[semPocz][semKonc][n] == 1) prozjazd = 1;
		}
		for (int k = 0; k < 4; k++) {
			int8_t idOdc = przebiegOdcinki[semPocz][semKonc][k];
			if (idOdc != -1) {
				Serial.print(F("//odcinek:"));
				Serial.print(idOdc);
				Serial.println(F(":1"));
				stanOdcinka[idOdc] = 1;
			}
			else {
				break;
			}
		}
		if (prozjazd == 0) {
			semafor(semPocz, "S2");
		}
		else {
			semafor(semPocz, "S4");
		}

		Serial.print(F("Przebieg między "));
		Serial.print(nazwSem[semPocz]);
		Serial.print(F(" a semaforem "));
		Serial.print(nazwSem[semKonc]);
		Serial.println(F(" został utwiedzony"));
		//if (stanOdcinka[0] == 0 && stanOdcinka[3] == 0) {
		//	if (stanRozjazdu[0] == 0 && stanRozjazdu[1] == 0) {
		//		semafor(semPocz, "S4");
		//		semafor(semKonc, "S4");
		//		Serial.println("Przebieg między semaforem " + String(nazwSem[semPocz]) + " a semaforem " + String(nazwSem[semKonc]) + " został utwiedzony");
		//	}
		//	else {
		//		Serial.println("Nie można utwierdzić przebiegu z powodu ustawienia rozjazdów");
		//	}
		//}
		//else {
		//	Serial.println("Nie można utwierdzić przebiegu z powodu zajęcia odcinków");
		//}
	}
	else {
		Serial.println(F("Nie można utwierdzić przebiegu z powodu braku możliwości przebiegu między tymi semaforami"));
	}
}

void przebiegC(int semPocz, int semKonc) {
	if (mozliwyPrzebieg[semPocz][semKonc] == 1) {
		for (int i = 0; i < 4; i++) {						//sprawdzenie czy można ustalić przebieg
			if (przebiegOdcinki[semPocz][semKonc][i] == -1) {
				break;
			}
			if (stanOdcinka[przebiegOdcinki[semPocz][semKonc][i]] != 1) {
				Serial.print(F("Nie można anulować przebiegu z powodu zajęcia odcinka "));
				Serial.println(nazwOdc[przebiegOdcinki[semPocz][semKonc][i]]);
				return;
			}
		}
		for (int k = 0; k < 4; k++) {
			if (przebiegOdcinki[semPocz][semKonc][k] != -1) {
				Serial.print(F("//odcinek:"));
				Serial.print(przebiegOdcinki[semPocz][semKonc][k]);
				Serial.println(F(":0"));
				stanOdcinka[przebiegOdcinki[semPocz][semKonc][k]] = 0;
			}
			else {
				break;
			}
		}
		semafor(semPocz, "S1");
		Serial.println(F("Pomyślnie anulowano przebieg"));
	}
}

void checkdataReceived() {
	if (Serial.available() > 0) {
		String komenda = Serial.readStringUntil('\n');
		komenda.trim();
		Serial.print(F("<< "));
		Serial.print(komenda);
		Serial.println(F(" + PC"));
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
				int semaforPocz = komenda2.toInt();
				int semaforKonc = komenda3.toInt();
				przebieg(semaforPocz, semaforKonc);
			}
			else if (komenda1 == "data") {
				int dane = komenda2.toInt();
				if (dane == 0) {
					wyslijStan();
				}
			}
			else if (komenda1 == "przebiegC") {
				int semaforPocz = komenda2.toInt();
				int semaforKonc = komenda3.toInt();
				przebiegC(semaforPocz, semaforKonc);
			}
			else if (komenda1 == "alarm") {
				Serial.println(F("!  Alarm  !"));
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
		if (aktualnyprzycisk[i] != ostatniprzycisk[i] && millis() - ostatniczasprzycisk[i] > 2000) {
			ostatniczasprzycisk[i] = millis();
			if (ostatniprzycisk[i] == HIGH) {       //moment aktywacji czujnika
				Serial.print(F("?Czujnik "));
				Serial.print(i);
				Serial.println(F(" aktywowany"));
				Sensor(i, true);
			}
			else {                                   //moment dezaktywacji czujnika
				Serial.print(F("?Czujnik "));
				Serial.print(i);
				Serial.println(F(" dezaktywowany"));
				Sensor(i, false);
			}
			ostatniprzycisk[i] = aktualnyprzycisk[i];
		}
	}
}

void Sensor(int i, bool akt) {
	int LewyOdc = czujnikiOdcinki[i][Lewo];
	int PrawyOdc = czujnikiOdcinki[i][Prawo];
	if (LewyOdc == -1) {
		if (akt) {
			if (stanOdcinka[PrawyOdc] == 0 || stanOdcinka[PrawyOdc] == 1) {
				czujnikStronaPoc[i] = Prawo;
				Serial.print(F("Pociąg wjeżdza na odcinek "));
				Serial.println(nazwOdc[PrawyOdc]);
				odc(i, Prawo, 2);
				semafor(i, "S1");
				kierunekPociagu[PrawyOdc] = Prawo;
			}
			else {
				czujnikStronaPoc[i] = Lewo;
				Serial.println(F("Pociąg wyjeżdza na szlak"));
			}
		}
		else if (!akt) {
			if (czujnikStronaPoc[i] == Prawo) {
				Serial.print(F("Pociąg wjechał na odcinek "));
				Serial.println(nazwOdc[PrawyOdc]);
			}
			else if (czujnikStronaPoc[i] == Lewo) {
				Serial.println(F("Pociąg wyjechał na szlak"));
				odc(i, Prawo, 0);
				kierunekPociagu[PrawyOdc] = -1;
			}
			czujnikStronaPoc[i] = -1;
		}
	}
	else if (PrawyOdc == -1) {
		if (akt) {
			if (stanOdcinka[LewyOdc] == 0 || stanOdcinka[LewyOdc] == 1) {
				czujnikStronaPoc[i] = Lewo;
				Serial.print(F("Pociąg wjeżdza na odcinek "));
				Serial.println(nazwOdc[LewyOdc]);
				odc(i, Lewo, 2);
				semafor(i, "S1");
				kierunekPociagu[LewyOdc] = Lewo;
			}
			else {
				czujnikStronaPoc[i] = Prawo;
				Serial.println(F("Pociąg wyjeżdza na szlak"));
			}
		}
		else if (!akt) {
			if (czujnikStronaPoc[i] == Lewo) {
				Serial.print(F("Pociąg wjechał na odcinek "));
				Serial.println(nazwOdc[LewyOdc]);
			}
			else if (czujnikStronaPoc[i] == Prawo) {
				Serial.println(F("Pociąg wyjechał na szlak"));
				odc(i, Lewo, 0);
				kierunekPociagu[LewyOdc] = -1;
			}
			czujnikStronaPoc[i] = -1;
		}
	}
	else if (LewyOdc != -1 && PrawyOdc != -1) {
		if (akt) {
			if (!sprawdzZgodnoscRozjazdu(i)) {
				Serial.print(F("ALARM: Niezgodne położenie rozjazdu na czujniku "));
				Serial.print(i);
				Serial.println(F("!"));
			}
			if (stanOdcinka[LewyOdc] == 2 && stanOdcinka[PrawyOdc] != 2) {
				czujnikStronaPoc[i] = Prawo;
				Serial.print(F("Pociąg wjeżdza na odcinek "));
				Serial.println(nazwOdc[PrawyOdc]);
				odc(i, Prawo, 2);
				semafor(i, "S1");
				kierunekPociagu[PrawyOdc] = Prawo;
				if (kierunekPociagu[LewyOdc] == Lewo) Serial.println(F("Pociąg cofnął się na torze!!!"));
			}
			else if (stanOdcinka[LewyOdc] != 2 && stanOdcinka[PrawyOdc] == 2) {
				czujnikStronaPoc[i] = Lewo;
				Serial.print(F("Pociąg wjeżdza na odcinek "));
				Serial.println(nazwOdc[LewyOdc]);
				odc(i, Lewo, 2);
				semafor(i, "S1");
				kierunekPociagu[LewyOdc] = Lewo;
				if (kierunekPociagu[PrawyOdc] == Prawo) Serial.println(F("Pociąg cofnął się na torze!!!"));
			}
		}
		else if (!akt) {
			if (czujnikStronaPoc[i] == Prawo) {
				Serial.print(F("Pociąg wjechał na odcinek "));
				Serial.println(nazwOdc[PrawyOdc]);
				odc(i, Lewo, 0);
				kierunekPociagu[LewyOdc] = -1;
			}
			else if (czujnikStronaPoc[i] == Lewo) {
				Serial.print(F("Pociąg wjechał na odcinek "));
				Serial.println(nazwOdc[LewyOdc]);
				odc(i, Prawo, 0);
				kierunekPociagu[PrawyOdc] = -1;
			}
			czujnikStronaPoc[i] = -1;
		}
	}
}

bool sprawdzZgodnoscRozjazdu(int i) {
	if (i == Cz2) return (stanRozjazdu[Zw1] == 0); // Zw1 <-> Tor 1 (prosto)
	if (i == Cz3) return (stanRozjazdu[Zw1] == 1); // Zw1 <-> Tor 2 (bok)
	if (i == Cz4) return (stanRozjazdu[Zw2] == 1); // Zw2 <-> Tor 1 (bok)
	if (i == Cz5) return (stanRozjazdu[Zw2] == 0); // Zw2 <-> Tor 2 (prosto)
	return true; // pozostałe czujniki (Cz1, Cz6) nie leżą na odgałęzieniu rozjazdu
}

void odc(int i, int str, int zaj) {  //funkcja zmiany zajęcia odcinka w zależności od strony po której tor przylega do danego czujnika i o stanie zajęcia tego odcinka
	Serial.print(F("//odcinek:"));
	Serial.print(czujnikiOdcinki[i][str]);
	Serial.print(F(":"));
	Serial.println(zaj);
	stanOdcinka[czujnikiOdcinki[i][str]] = zaj;
}

void wyslijStan() {
	for (int k = 0; k < LiczbaRozjazdow; k++) {
		Serial.print(F("//rozjazd:"));
		Serial.print(k);
		Serial.print(F(":"));
		Serial.println(stanRozjazdu[k]);
	}
	for (int i = 0; i < LiczbaSemaforow; i++) {
		Serial.print(F("//semafor:"));
		Serial.print(i);
		Serial.print(F(":"));
		Serial.println(stanSemafor[i]);
	}
	for (int n = 0; n < LiczbaOdcinkow; n++) {
		Serial.print(F("//odcinek:"));
		Serial.print(n);
		Serial.print(F(":"));
		Serial.println(stanOdcinka[n]);
	}
}