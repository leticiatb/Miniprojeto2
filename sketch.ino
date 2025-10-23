#include <TM1637Display.h>

const int CLK = 9; 
const int DIO = 8; 
const int BOTAO_PIN = 2; 
const int LED_VITORIA = A1; 

TM1637Display display(CLK, DIO);

unsigned long tempo_inicio = 0;
unsigned long tempo_decorrido = 0;
const unsigned long ALVO_TEMPO = 5000; 
const unsigned long TEMPO_MAX = 9999;

volatile bool cronometro_rodando = false;
volatile bool vitoria = false;
volatile unsigned long ultimo_debounce_tempo = 0;
const unsigned long DEBOUNCE_DELAY = 200; 


void setup() {
  display.setBrightness(0x0a); 
  display.showNumberDec(0, false);

  pinMode(BOTAO_PIN, INPUT_PULLUP);
  pinMode(LED_VITORIA, OUTPUT);
  digitalWrite(LED_VITORIA, LOW);

  attachInterrupt(digitalPinToInterrupt(BOTAO_PIN), handle_button_press, CHANGE);
}

void handle_button_press() {
  unsigned long tempo_agora = millis(); 

  if ((tempo_agora - ultimo_debounce_tempo) > DEBOUNCE_DELAY) {
    if (digitalRead(BOTAO_PIN) == LOW) {
        cronometro_rodando = !cronometro_rodando;

        if (cronometro_rodando) { 
          tempo_inicio = tempo_agora;
          vitoria = false; 
        } else {
          tempo_decorrido = tempo_agora - tempo_inicio;
        }
        
        ultimo_debounce_tempo = tempo_agora;
    }
  }
}

void loop() {
  unsigned long tempo_atual = millis();

  if (cronometro_rodando) {
    tempo_decorrido = tempo_atual - tempo_inicio;
    
    if (tempo_decorrido > TEMPO_MAX) {
      tempo_decorrido = TEMPO_MAX;
      cronometro_rodando = false; 
    }
  } 
  else { 
    if (vitoria || tempo_decorrido == ALVO_TEMPO) {
        vitoria = true; 
        digitalWrite(LED_VITORIA, HIGH); 
    } else {
        digitalWrite(LED_VITORIA, LOW);
    }
  }

  uint8_t decimal_mask = 0; 
  
  display.showNumberDecEx((int)tempo_decorrido, decimal_mask, false, 4, 0); 
}