// Importação de bibliotecas
#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"

// Variáveis de controle do ciclo
int ContadorInicio = 0;

// Definição de pinos
byte SensorToque = 3;
byte PinoRele = 6;
byte SwRX = 10; // RX software
byte SwTX = 11; // TX software

// Regulagem do tempo de ciclo
int TempoCiclo = 300; // Tempo em segundos

// Criação de objetos e instâncias
DFRobotDFPlayerMini myDFPlayer; // Instanciando player
SoftwareSerial SerialDFPlayer(SwRX, SwTX); // Criando porta serial SW

void (*resetFunc)(void) = 0; // Declaração do ponteiro para a função que aponta para o endereço 0

void setup() {
  // Inicializa serial e sensores.
  //Serial.begin(9600);
  Serial.println("inicializou");
  pinMode(SensorToque, INPUT);
  pinMode(PinoRele, OUTPUT);
  digitalWrite(PinoRele, LOW);

  SerialDFPlayer.begin(9600); // Inicializa a serial virtual do DFPlayer
  delay(100); // Aguarda para garantir que a porta esteja pronta

  if (!myDFPlayer.begin(SerialDFPlayer)) {
    Serial.println("Falha na inicialização do DFPlayer Mini");
  } else {
    Serial.println("DFPlayer Mini inicializado com sucesso");
  }

  myDFPlayer.volume(30); // Define o volume inicial
  delay(200);
}

void loop() {
  // Verifica se sensor de toque está ativo
  if (digitalRead(SensorToque) == HIGH) {
    // Ativo: Incrementa acumulador de tempo ativo
    Serial.print("Mão detectada por ");
    Serial.print((ContadorInicio + 1) * 0.2);
    Serial.println(" segundos");
    ContadorInicio++;
  } else {
    // Inativo: Resseta acumulador de início
    ContadorInicio = 0;
  }

  // Se acumulou 2 segundos ativos inicia o ciclo de queima
  if (ContadorInicio >= 10) {
    Memini();
  }

  // Aguarda 200ms para nova verificação
  delay(200);
}

void Memini() {
  Serial.println("...Luzes Acesas, Áudio Tocando, Foto Queimando...");
  // Liga as luzes
  digitalWrite(PinoRele, HIGH);

  // Inicia reprodução do Mp3
  TocaMp3();

  // Espera os 20 segundos
  for (int i = 0; i < TempoCiclo; i++) {
    Serial.print("Interação iniciada a ");
    Serial.print(i);
    Serial.println(" segundos...");
    delay(1000); // Espera 1 segundo
  }

  Serial.println("Fim ciclo");
  digitalWrite(PinoRele, LOW);

  // Para a reprodução do som antes de reiniciar
 // PararSom();

  // Reinicia o Arduino ao final do ciclo
  reiniciaArduino();
}

void TocaMp3() {
  // Inicia a reprodução do arquivo MP3
  myDFPlayer.play(1); // Inicia reprodução do arquivo 0001.mp3
  Serial.println("Tocando Mp3");
}

void PararSom() {
  // Comando para parar a reprodução do áudio
  myDFPlayer.stop();
  Serial.println("Reprodução de som parada");
}

void reiniciaArduino() {
  Serial.println("Reiniciando Arduino...");
  delay(100); // Aguarda para garantir que a mensagem seja impressa
  resetFunc(); // Chama a função que aponta para o endereço 0, efetivamente reiniciando o Arduino
}
