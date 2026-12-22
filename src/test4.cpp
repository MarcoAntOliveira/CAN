#include <LiquidCrystal_I2C.h>
#include  <Arduino.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define R_EN 7
#define L_EN 8
#define R_PWM 9
#define L_PWM 10

const int buttonLiga = 2;
const int buttonSecDez = 12;
const int buttonSecCent = 13;
const int buttonRPMDez = 3;
const int buttonRPMCent = 4;
int ligaState = 0;
int countRPM = 0;
int countSec = 0;

unsigned long millisInicial = 0;
int PWM = 0;

bool MotorLigado = false;
int UltimoEstado = LOW;

float normalizar(int countRPM){
  float normalizado = (float)countRPM/120.0;

  return normalizado;
}

void ligaMotor(int PWM){
  digitalWrite(R_EN, HIGH);
  digitalWrite(L_EN, HIGH);

  analogWrite(R_PWM, PWM);
  analogWrite(L_PWM, 0);
}

void desligaMotor(){
  analogWrite(R_PWM, 0);
  analogWrite(L_PWM, 0);

  digitalWrite(R_EN, LOW);
  digitalWrite(L_EN, LOW);
}

void mostrar(int rpm, int tempoDecorrido) {
  lcd.setCursor(0, 0);
  lcd.print("RPM: ");
  lcd.print(rpm);
  lcd.print("   ");

  lcd.setCursor(0, 1);
  lcd.print("Tempo: ");
  lcd.print(tempoDecorrido);
  lcd.print("   ");
}

void setup() {
  lcd.init();
  lcd.backlight();

  pinMode(buttonLiga, INPUT);
  pinMode(buttonSecDez, INPUT);
  pinMode(buttonSecCent, INPUT);
  pinMode(buttonRPMDez, INPUT);
  pinMode(buttonRPMCent, INPUT);
  pinMode(R_EN, OUTPUT);
  pinMode(L_EN, OUTPUT);
  pinMode(R_PWM, OUTPUT);
  pinMode(L_PWM, OUTPUT);

  Serial.begin(9600);
}

void loop() {


  ligaState = digitalRead(buttonLiga);

  if (digitalRead(buttonSecDez) && !MotorLigado) countSec += 10;
  delay(50);
  if (digitalRead(buttonSecCent)&& !MotorLigado) countSec += 100;
  delay(50);
  if (digitalRead(buttonRPMDez) && !MotorLigado){
    if (countRPM+10 > 120) countRPM = 0;
    else countRPM += 10;
  }
  delay(50);
  if (digitalRead(buttonRPMCent) && !MotorLigado){
    if (countRPM+100 > 120) countRPM = countRPM;
    else countRPM += 100;
  }
  delay(50);

  int tempoDecorrido = countSec - (millis() - millisInicial)/1000;

  if (tempoDecorrido <= 0 && countSec > 0 && MotorLigado){
    MotorLigado = !MotorLigado;
    countRPM = 0;
    countSec = 0;
    desligaMotor();
  }

  if (ligaState == LOW && UltimoEstado == HIGH) {

    MotorLigado = !MotorLigado;

    if (MotorLigado && countRPM > 0) {
      millisInicial = millis();
      PWM = normalizar(countRPM)*255;
      ligaMotor(PWM);

    } else {
      countRPM = 0;
      countSec = 0;
      desligaMotor();
      MotorLigado = !MotorLigado;
    }

    delay(50); // debounce simples
  }

  UltimoEstado = ligaState;

  if (MotorLigado) {
    if (tempoDecorrido >= 0) mostrar(countRPM, tempoDecorrido);
    else mostrar(countRPM, 0);
  } else {
    mostrar(countRPM, countSec);
  }
}

  
  
  /*
  int PWM = 255;
  int rpmEstimado = PWM * 120L / 255; 

  // Frente
  digitalWrite(R_EN, HIGH);
  digitalWrite(L_EN, HIGH);   
  analogWrite(R_PWM, PWM);
  analogWrite(L_PWM, 0);
  mostrar(rpmEstimado);
  delay(1000);
  */
  // Parado
  /*
  analogWrite(R_PWM, 0);
  analogWrite(L_PWM, 0);
  digitalWrite(R_EN, LOW);
  digitalWrite(L_EN, LOW);
  mostrar(0);
  delay(1000);
  */