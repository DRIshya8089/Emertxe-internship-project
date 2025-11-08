// inbuilt led
/*

void setup() {
  // put your setup code here, to run once:
  pinMode(13,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(13,HIGH);
  delay(1000);
  digitalWrite(13,LOW);
  delay(1000);
}
*/

/* extrenal led
#define LED 3

void setup() {
  // put your setup code here, to run once:
  pinMode(LED,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  for(unsigned char duty=0; duty<=255; duty++)
  {
    analogWrite(LED,duty);
    delay(100);
  }
}

*/
#define LDR A0
#define LED 3

void setup() {
  // put your setup code here, to run once:
  pinMode(LED,OUTPUT);
  pinMode(LDR,INPUT);
}

unsigned int Light_intensity, duty;

void loop() {
  // put your main code here, to run repeatedly:
  Light_intensity = analogRead(LDR);
  duty = 255-(Light_intensity/4);
  analogWrite(LED,duty);
  delay(100);
}










