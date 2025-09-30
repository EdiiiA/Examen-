constexpr int Led_verde = 7;
constexpr int Led_ambar = 6;
constexpr int Led_rojo = 5;
constexpr int boton = 2;

volatile bool alert = false; 
unsigned long previous_time = 0;
int semaforo = 0; 

unsigned long lastInterruptTime = 0;
const unsigned long debounceTime = 50; 

void setup() {
  Serial.begin(9600);
  pinMode(Led_verde, OUTPUT);
  pinMode(Led_ambar, OUTPUT);
  pinMode(Led_rojo, OUTPUT);
  pinMode(boton, INPUT_PULLUP); 

  attachInterrupt(digitalPinToInterrupt(boton), foo_interruption, FALLING);
}

void loop() {
  unsigned long current_time = millis();

  if (alert) { 
    if ((current_time - previous_time) >= 200) {
      previous_time = current_time;
      digitalWrite(Led_rojo, HIGH); 
      digitalWrite(Led_verde, !digitalRead(Led_verde));
      digitalWrite(Led_ambar, !digitalRead(Led_ambar));
      estado();
    }
  } 
  else { 
    if ((current_time - previous_time) >= 1000) { 
      previous_time = current_time;

      switch(semaforo) {
        case 0:
          digitalWrite(Led_verde, HIGH);
          digitalWrite(Led_ambar, LOW);
          digitalWrite(Led_rojo, LOW);
          break;
        case 1:
          digitalWrite(Led_verde, LOW);
          digitalWrite(Led_ambar, HIGH);
          digitalWrite(Led_rojo, LOW);
          break;
        case 2: 
          digitalWrite(Led_verde, LOW);
          digitalWrite(Led_ambar, LOW);
          digitalWrite(Led_rojo, HIGH);
          break;
      }

      semaforo = (semaforo + 1) % 3;
      estado();
    }
  }
}

void estado() {
  if (alert) {
    Serial.println("Modo alerta");
  } else {
    Serial.print("Encendido: ");
    if (digitalRead(Led_verde)) Serial.print("Verde ");
    if (digitalRead(Led_ambar)) Serial.print("Ámbar ");
    if (digitalRead(Led_rojo)) Serial.print("Rojo ");
    Serial.println();
  }
}

void foo_interruption() {
  unsigned long currentTime = millis();
  if (currentTime - lastInterruptTime > debounceTime) {
    alert = !alert; 
    lastInterruptTime = currentTime;
  }
}
