/*
 Name:		SRK___Arduino.ino
 Created:	11.12.2026 19:26:48
 Author:	Jakub
*/

// the setup function runs once when you press reset or power the board
void setup() {
	Serial.begin(9600);
	pinMode(LED_BUILTIN, OUTPUT);
}

// the loop function runs over and over again until power down or reset
void loop() {
	digitalWrite(LED_BUILTIN, HIGH);
	Serial.println("Dioda LED włączona");
	delay(10000);
	digitalWrite(LED_BUILTIN, LOW);
	Serial.println("Dioda LED wyłączona");
	delay(10000);
}
