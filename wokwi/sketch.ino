#include <Servo.h>

const byte PIN_SERVO_ESQUERDO = 9;
const byte PIN_SERVO_DIREITO = 10;
const byte PIN_LED_STATUS = 13;

// Angulos pensados para os dois servos no Wokwi com rotate: 270.
const int ANGULO_NOROESTE = 45;
const int ANGULO_CIMA = 90;
const int ANGULO_NORDESTE = 135;
const int ANGULO_BAIXO = 180;

Servo servoEsquerdo;
Servo servoDireito;

int posicaoEsquerda = ANGULO_CIMA;
int posicaoDireita = ANGULO_CIMA;

void moverServosSuave(int destinoEsquerdo, int destinoDireito) {
  while (posicaoEsquerda != destinoEsquerdo || posicaoDireita != destinoDireito) {
    if (posicaoEsquerda < destinoEsquerdo) {
      posicaoEsquerda++;
    } else if (posicaoEsquerda > destinoEsquerdo) {
      posicaoEsquerda--;
    }

    if (posicaoDireita < destinoDireito) {
      posicaoDireita++;
    } else if (posicaoDireita > destinoDireito) {
      posicaoDireita--;
    }

    servoEsquerdo.write(posicaoEsquerda);
    servoDireito.write(posicaoDireita);
    delay(12);
  }
}

void aplicarPose(const char *nome, int anguloEsquerdo, int anguloDireito) {
  Serial.print(nome);
  Serial.print(F(" | esquerdo: "));
  Serial.print(anguloEsquerdo);
  Serial.print(F(" graus, direito: "));
  Serial.print(anguloDireito);
  Serial.println(F(" graus."));

  moverServosSuave(anguloEsquerdo, anguloDireito);
}

void piscarStatus(byte vezes) {
  for (byte i = 0; i < vezes; i++) {
    digitalWrite(PIN_LED_STATUS, HIGH);
    delay(120);
    digitalWrite(PIN_LED_STATUS, LOW);
    delay(120);
  }
}

void imprimirMenu() {
  Serial.println();
  Serial.println(F("Braco Robotico de Coleta - Docking & Retrieval"));
  Serial.println(F("Comandos pelo Monitor Serial:"));
  Serial.println(F("U = Up / os dois servos apontam para cima"));
  Serial.println(F("D = Down / os dois servos apontam para baixo"));
  Serial.println(F("O = Open / esquerdo aponta para NO e direito para NE"));
  Serial.println(F("C = Close / esquerdo aponta para NE e direito para NO"));
  Serial.println();
}

void setup() {
  pinMode(PIN_LED_STATUS, OUTPUT);

  servoEsquerdo.attach(PIN_SERVO_ESQUERDO);
  servoDireito.attach(PIN_SERVO_DIREITO);

  servoEsquerdo.write(posicaoEsquerda);
  servoDireito.write(posicaoDireita);

  Serial.begin(9600);
  imprimirMenu();
  piscarStatus(3);
}

void loop() {
  if (!Serial.available()) {
    return;
  }

  char comando = toupper(Serial.read());

  switch (comando) {
    case 'U':
      aplicarPose("UP: ambos apontando para cima", ANGULO_CIMA, ANGULO_CIMA);
      piscarStatus(1);
      break;

    case 'D':
      aplicarPose("DOWN: ambos apontando para baixo", ANGULO_BAIXO, ANGULO_BAIXO);
      piscarStatus(1);
      break;

    case 'O':
      aplicarPose("OPEN: dedos separados", ANGULO_NOROESTE, ANGULO_NORDESTE);
      piscarStatus(2);
      break;

    case 'C':
      aplicarPose("CLOSE: dedos unidos", ANGULO_NORDESTE, ANGULO_NOROESTE);
      digitalWrite(PIN_LED_STATUS, HIGH);
      delay(300);
      digitalWrite(PIN_LED_STATUS, LOW);
      break;

    case '\n':
    case '\r':
      break;

    default:
      Serial.print(F("Comando desconhecido: "));
      Serial.println(comando);
      imprimirMenu();
      piscarStatus(4);
      break;
  }
}
