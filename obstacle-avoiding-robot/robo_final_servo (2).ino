/*
  ROBÔ 4WD — DESVIO DE OBSTÁCULOS COM SENSOR EM SERVO (CÓDIGO FINAL)
  Módulo III — Projeto Aula 12

  Hardware:
    - Arduino Uno
    - Ponte H L293D (chip avulso, DIP16)
    - 4 motores DC (2 em paralelo por lado)
    - Sensor ultrassônico HC-SR04, montado sobre um micro servo
    - LED embutido do Arduino (pino 13)

  Ligações:
    D6  (ENA) -> Pino 1 do L293D  — velocidade do lado esquerdo (PWM)
    D8  (IN1) -> Pino 2 do L293D  — direção A, esquerdo
    D7  (IN2) -> Pino 7 do L293D  — direção B, esquerdo
    D3  (ENB) -> Pino 9 do L293D  — velocidade do lado direito (PWM)
    D5  (IN3) -> Pino 10 do L293D — direção A, direito
    D4  (IN4) -> Pino 15 do L293D — direção B, direito
    D11 -> TRIG do ultrassônico
    D12 -> ECHO do ultrassônico
    D13 -> LED embutido (aceso = obstáculo detectado)
    D2  -> fio de sinal do servo (laranja/amarelo)
    5V, GND -> alimentação do servo (vermelho, marrom/preto)

  IMPORTANTE: ENA e ENB foram movidos de D9/D10 para D6/D3 porque a
  biblioteca Servo usa o Timer1 internamente, o que desativa o PWM
  (analogWrite) nos pinos 9 e 10 do Uno.
*/

#include <Servo.h>

#define ENA 6
#define IN1 8
#define IN2 7
#define ENB 3
#define IN3 5
#define IN4 4

const int PIN_TRIG = 11;
const int PIN_ECHO = 12;
const int PIN_LED = 13;
const int PIN_SERVO = 2;

// ---------- parâmetros ajustáveis ----------
const int VELOCIDADE = 150;          // 0-255
const int DISTANCIA_LIMITE_CM = 15;  // abaixo disso, desvia
const int TEMPO_RE_MS = 400;
const int TEMPO_VIRAR_MS = 400;
const unsigned long INTERVALO_LEITURA_MS = 100;

// ângulos da varredura do servo (0-180). 90 = centro/frente
const int ANGULO_ESQUERDA = 150;
const int ANGULO_CENTRO = 90;
const int ANGULO_DIREITA = 30;
const int TEMPO_ACOMODAR_SERVO_MS = 250;  // tempo pro servo chegar no ângulo antes de ler

Servo servoSensor;
unsigned long ultimaLeitura = 0;

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_LED, OUTPUT);

  servoSensor.attach(PIN_SERVO);
  servoSensor.write(ANGULO_CENTRO);
  delay(400);
}

void loop() {
  if (millis() - ultimaLeitura >= INTERVALO_LEITURA_MS) {
    ultimaLeitura = millis();
    float distancia = lerDistanciaCm();

    if (distancia > 0 && distancia < DISTANCIA_LIMITE_CM) {
      desviarObstaculo();
    } else {
      moverFrente();
      digitalWrite(PIN_LED, LOW);
    }
  }
}

// ---------- leitura do sensor ----------
float lerDistanciaCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long duracao = pulseIn(PIN_ECHO, HIGH, 20000);
  if (duracao == 0) return -1;
  return duracao * 0.0343 / 2;
}

// lê a distância com o servo já apontado num ângulo específico
float lerDistanciaNoAngulo(int angulo) {
  servoSensor.write(angulo);
  delay(TEMPO_ACOMODAR_SERVO_MS);
  return lerDistanciaCm();
}

// ---------- controle dos motores ----------
void moverFrente() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, VELOCIDADE);
  analogWrite(ENB, VELOCIDADE);
}

void moverRe() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, VELOCIDADE);
  analogWrite(ENB, VELOCIDADE);
}

void virarEsquerda() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, VELOCIDADE);
  analogWrite(ENB, VELOCIDADE);
}

void virarDireita() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, VELOCIDADE);
  analogWrite(ENB, VELOCIDADE);
}

void pararMotores() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// ---------- manobra de desvio, agora com varredura ----------
void desviarObstaculo() {
  digitalWrite(PIN_LED, HIGH);
  pararMotores();
  moverRe();
  delay(TEMPO_RE_MS);
  pararMotores();

  // varre esquerda e direita pra escolher o lado com mais espaço
  float distEsquerda = lerDistanciaNoAngulo(ANGULO_ESQUERDA);
  float distDireita = lerDistanciaNoAngulo(ANGULO_DIREITA);
  servoSensor.write(ANGULO_CENTRO);  // devolve o sensor pro centro

  bool temEspacoEsquerda = (distEsquerda < 0) || (distEsquerda > distDireita);

  if (temEspacoEsquerda) {
    virarEsquerda();
  } else {
    virarDireita();
  }
  delay(TEMPO_VIRAR_MS);
  pararMotores();
}
