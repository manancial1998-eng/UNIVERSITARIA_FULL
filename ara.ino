#include <Preferences.h>

Preferences prefs;
int aux = 0;
int Corrente[2] = {39, 36}; // MOTOR, BATERIA VN E VP

float offset[2] = {2.5, 2.5};          // Offsets padrão
float sensibilidade[2] = {0.066, 0.066}; // Sensibilidade [MOTOR, BATERIA]

unsigned long lastReadTime = 0;
const unsigned long interval = 1000;//estava 2000


volatile uint32_t pulseStart[7] = {0};  // Armazena o tempo de início do pulso para cada switch/potenciômetro
volatile uint32_t pulseWidth[7] = {0};  // Armazena a largura do pulso para cada switch/potenciômetro
//static uint32_t localPulseWidth[7]; //COPIA PROTEGIDA DOS VALORES

// Definições RPM
const int RPM = 15;  // GPIOs para sensores de RPM

volatile int pulseCount[2] = {0, 0};

unsigned long lastTime = 0;
float rpm[2] = {0.0, 0.0};
float filteredRpm[2] = {0.0, 0.0};
const float alpha = 0.1; // fator de suavização (quanto menor, mais suave)
const int intervalo = 1000; // intervalo de leitura em ms

//----------------------------------

const int REG = 3;
const int Q_POT = 2;
const int Q_SW = 4;
volatile uint32_t PpulseStart[7] = {0};
volatile uint32_t PpulseWidth[7] = {0};

int AceleradorState = 0;
int AceleradorPState = 0;
int SwState[Q_SW] = {0};
int SwPState[Q_SW] = {0};
int PotState[Q_POT] = {0};
int PotPState[Q_POT] = {0};
int j = 0;
int a = 0;
int re = 0;
int pos = 0;
int prog = 0;
int eps = 3;
int controle = 0;
int k = 0;
int l = 1;
int m = 0;
const int numReadings = 10; // Número de leituras para média móvel
int readings[numReadings]; // Array para armazenar leituras
int readIndex = 0;         // Índice atual do array
int total = 0;            // Soma das leituras
int average = 0;          // Média das leituras

// Definir os pinos para switches e potenciômetros
int Sw[4] = {27, 26, 25, 33};  // Pinos para switches
int Pot[2] = {12, 14};         // Pinos para potenciômetros
int Ace = 13;

//PONTE H
int RPWM = 22;
int LPWM = 23;

//SENSOR DE TENSÃO
int Tensao[3] = {32,35,34}; //VP e VN, VP É TENSÃO DA BATERIA E VN É DO MOTOR O FIO QUEIMOU LINHA 5V, MOTOR, BATERIA

const int numSensores = sizeof(Tensao) / sizeof(Tensao[0]);

// Parâmetros de medição
const float tensaoMaxADC = 3.3;
const int resolucaoADC = 4095;
const int numLeituras = 50;
const float alphaEMA = 0.2;
const float deltaMinimo = 0.005;
unsigned long intervaloMedicao = 1000; //estava 500
unsigned long ultimaMedicao = 0;

// ⚠️ Fatores de divisão baseados no divisor resistivo (ainda necessário)
float fatorDivisor[] = {5.48, 5.32, 5.48};

float valoresTensao[numSensores] = {0};
float ultimaTensao[numSensores] = {0};

//REGISTRADOR
const int LATCH_PIN[REG] = {4, 17, 19}; // Pino ST_CP (latch) 
const int CLOCK_PIN[REG] = {5, 5, 21}; // Pino SH_CP (clock) 
const int DATA_PIN_1[REG] = {2, 16, 18}; // Pino DS do primeiro
byte valor[REG] = {0b11111111, 0b11111111, 0b11111111};
byte estadoRegistrador = B11111111;

// Funções de interrupção Sensor de RPM
void IRAM_ATTR pulseCounter0() {
    pulseCount[0]++;
}

void IRAM_ATTR pulseCounter1() {
    pulseCount[1]++;
}

// Funções de interrupção para os switches e potenciômetros
void IRAM_ATTR handleInterruptSwitch0() {
  if (digitalRead(Sw[0]) == HIGH) {
    pulseStart[0] = micros();
  } else {
    pulseWidth[0] = micros() - pulseStart[0];
  }
}

void IRAM_ATTR handleInterruptSwitch1() {
  if (digitalRead(Sw[1]) == HIGH) {
    pulseStart[1] = micros();
  } else {
    pulseWidth[1] = micros() - pulseStart[1];
  }
}

void IRAM_ATTR handleInterruptSwitch2() {
  if (digitalRead(Sw[2]) == HIGH) {
    pulseStart[2] = micros();
  } else {
    pulseWidth[2] = micros() - pulseStart[2];
  }
}

void IRAM_ATTR handleInterruptSwitch3() {
  if (digitalRead(Sw[3]) == HIGH) {
    pulseStart[3] = micros();
  } else {
    pulseWidth[3] = micros() - pulseStart[3];
  }
}

// Funções de interrupção para os potenciômetros
void IRAM_ATTR handleInterruptPot0() {
  if (digitalRead(Pot[0]) == HIGH) {
    pulseStart[4] = micros();
  } else {
    pulseWidth[4] = micros() - pulseStart[4];
  }
}

void IRAM_ATTR handleInterruptPot1() {
  if (digitalRead(Pot[1]) == HIGH) {
    pulseStart[5] = micros();
  } else {
    pulseWidth[5] = micros() - pulseStart[5];
  }
}

void IRAM_ATTR handleInterruptAce() {
  if (digitalRead(Ace) == HIGH) {
    pulseStart[6] = micros();
  } else {
    pulseWidth[6] = micros() - pulseStart[6];
  }
}

//Zera registradores de deslocamento, desligando todos os reles e desabilitando a entrada de habilitação da ponte H
void regzera(){
    digitalWrite(LATCH_PIN[0], LOW);
    digitalWrite(LATCH_PIN[1], LOW);
    digitalWrite(LATCH_PIN[2], LOW);
    shiftOut(DATA_PIN_1[0], CLOCK_PIN[0], MSBFIRST, 0b11111111); // HIGH = desligado (nível baixo ativa)
    shiftOut(DATA_PIN_1[1], CLOCK_PIN[1], MSBFIRST, 0b11111111); // HIGH = desligado (nível baixo ativa)
    shiftOut(DATA_PIN_1[2], CLOCK_PIN[2], MSBFIRST, 0b11111100); // HIGH = desligado (nível baixo ativa)
    digitalWrite(LATCH_PIN[0], HIGH);
    digitalWrite(LATCH_PIN[1], HIGH);
    digitalWrite(LATCH_PIN[1], HIGH);
    Serial.println("ENTROU NO VOID");
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12); // ESP32 usa resolução de 12 bits (0–4095)
  prefs.begin("currentCFG", true);
  offset[0] = prefs.getFloat("offset0", offset[0]);
  offset[1] = prefs.getFloat("offset1", offset[1]);
  sensibilidade[0] = prefs.getFloat("sens0", sensibilidade[0]);
  sensibilidade[1] = prefs.getFloat("sens1", sensibilidade[1]);
  prefs.end();
 
  //PINOS PONTE H
  pinMode(RPWM, OUTPUT);
  pinMode(LPWM, OUTPUT);

  //PINOS SENSOR RPM
  pinMode(RPM, INPUT_PULLUP);


  // Configura os pinos dos switches e potenciômetros como entrada
  for (int i = 0; i < 4; i++) {
    pinMode(Sw[i], INPUT_PULLUP);
  }
  for (int i = 0; i < 2; i++) {
    pinMode(Pot[i], INPUT_PULLUP);
  }
  pinMode(Ace, INPUT_PULLUP);

  for(int i = 0 ; i < REG ; i++){
    pinMode(DATA_PIN_1[i], OUTPUT);
    pinMode(LATCH_PIN[i], OUTPUT);
    pinMode(CLOCK_PIN[i], OUTPUT);
  }
  digitalWrite(LATCH_PIN[2], LOW);
  shiftOut(DATA_PIN_1[2], CLOCK_PIN[2], MSBFIRST, 0b00000000); // HIGH = desligado (nível baixo ativa)
  digitalWrite(LATCH_PIN[2], HIGH);

  // Configura as interrupções para os switches
  attachInterrupt(digitalPinToInterrupt(Sw[0]), handleInterruptSwitch0, CHANGE);
  attachInterrupt(digitalPinToInterrupt(Sw[1]), handleInterruptSwitch1, CHANGE);
  attachInterrupt(digitalPinToInterrupt(Sw[2]), handleInterruptSwitch2, CHANGE);
  attachInterrupt(digitalPinToInterrupt(Sw[3]), handleInterruptSwitch3, CHANGE);

  // Configura as interrupções para os potenciômetros
  attachInterrupt(digitalPinToInterrupt(Pot[0]), handleInterruptPot0, CHANGE);
  attachInterrupt(digitalPinToInterrupt(Pot[1]), handleInterruptPot1, CHANGE);
  
  // Configura as interrupção para o Acelerador
  attachInterrupt(digitalPinToInterrupt(Ace), handleInterruptAce, CHANGE);

  // Configura as interrupção para o Sensor de RPM
  attachInterrupt(digitalPinToInterrupt(RPM), pulseCounter0, RISING);
//  attachInterrupt(digitalPinToInterrupt(RPM[1]), pulseCounter1, RISING);
}

void loop() {

    handleSerialCommands();

    if (millis() - lastReadTime >= interval) {
        lastReadTime = millis();

        float corrente[3];
        for (int i = 0; i < 2; i++) {
            corrente[i] = readCurrent(Corrente[i], valoresTensao[0]/2, sensibilidade[i]);
        }

// Aplicar interpolação cúbica (com base nos seus últimos dados)
//y = 0,0007x5 + 0,0177x4 + 0,1141x3 + 0,1369x2 + 0,441x + 2,4276
float correnteCorrigidaMotor = 0.0007 * pow(corrente[0],5) +
                              0.0177 * pow(corrente[0],4) +
                              0.1141 * pow(corrente[0],3) +
                              0.1369 * pow(corrente[0],2) +
                              0.441 * corrente[0] +
                              2.2476;
        // Correção polinomial para a corrente da BATERIA (pino 1)
        //y = -0,0123x5 - 0,3197x4 - 3,2552x3 - 16,221x2 - 40,479x - 40,814

        float correnteCorrigidaBateria = -0.0123 * pow(corrente[1],5) +
                              -0.3197 * pow(corrente[1],4) +
                              -3.2552 * pow(corrente[1],3) +
                              -16.221 * pow(corrente[1],2) +
                              -40.479 * corrente[1] +
                              -40.214;
      /*  Serial.print("Corrente MOTOR (pino ");
        Serial.print(Corrente[0]);
        Serial.print("): ");
        Serial.print(correnteCorrigidaMotor, 2);
        Serial.println(" A");

        Serial.print("Corrente BATERIA (pino ");
        Serial.print(Corrente[1]);
        Serial.print("): ");
        Serial.print(correnteCorrigidaBateria, 2);
        Serial.println(" A");

        Serial.println();*/
    }

  //tensao
  unsigned long agora = millis();

  if (agora - ultimaMedicao >= intervaloMedicao) {
    ultimaMedicao = agora;

    for (int i = 0; i < numSensores; i++) {
      float leituraNova = lerTensaoCorrigida(Tensao[i], fatorDivisor[i]);
      valoresTensao[i] = filtroEMA(valoresTensao[i], leituraNova, alphaEMA);
    }

    bool houveMudanca = false;
    for (int i = 0; i < numSensores; i++) {
      if (abs(valoresTensao[i] - ultimaTensao[i]) >= deltaMinimo) {
        houveMudanca = true;
        break;
      }
    }

    if (houveMudanca) {
      for (int i = 0; i < numSensores; i++) {
      /*  Serial.print("Tensao ");
        Serial.print(i + 1);
        Serial.print(": ");
        Serial.print(valoresTensao[i], 3);
        Serial.print(" V  ");
        ultimaTensao[i] = valoresTensao[i];*/
      }
      //Serial.println();
    }
  }

  //RPM
      unsigned long currentTime = millis();
    if (currentTime - lastTime >= intervalo) {
        noInterrupts();
        int pulses[2] = {pulseCount[0], pulseCount[1]};
        pulseCount[0] = 0;
        pulseCount[1] = 0;
        interrupts();

        for (int i = 0; i < 1; i++) {
            rpm[i] = (pulses[i] * 60.0) / (intervalo / 1000.0);
            filteredRpm[i] = alpha * rpm[i] + (1 - alpha) * filteredRpm[i]; // EMA

           /* Serial.print("RPM ");
            Serial.print(i + 1);
            Serial.print(": ");
            Serial.println(filteredRpm[i], 1); // mostra com 1 casa decimal*/
        }

        lastTime = currentTime;
    }
  
  
 receptor();
yield();

}
// Leitura média + fator divisor + correção polinomial
float lerTensaoCorrigida(int pino, float fator) {
  long soma = 0;
  for (int i = 0; i < numLeituras; i++) {
    soma += analogRead(pino);
  }
  float mediaADC = soma / (float)numLeituras;
  float tensaoBruta = (mediaADC * tensaoMaxADC) / resolucaoADC;
  float tensaoEscalada = tensaoBruta * fator;

  // Correção polinomial baseada na curva experimental
  float x = tensaoEscalada;
  float tensaoCorrigida = -0.0016 * x * x * x + 0.0351 * x * x + 0.7302 * x + 1.083;

  // Verificar se a leitura está muito próxima de zero e ajustar o valor
  if (tensaoCorrigida < 1.084) {
    tensaoCorrigida = 0;  // Se a leitura for muito baixa, define como 0
  }

  return tensaoCorrigida;
}
float filtroEMA(float anterior, float novaLeitura, float alpha) {
  return alpha * novaLeitura + (1.0 - alpha) * anterior;
}


float readCurrent(int pin, float offset, float sens) {
  const int samples = 1000;
  float soma = 0;

  for (int i = 0; i < samples; i++) {
    int adc = analogRead(pin);
    float tensao = (adc / 4095.0) * 3.3;
    soma += (tensao - offset) / sens;
  }

  return soma / samples;
}

void handleSerialCommands() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.startsWith("set ")) {
      int esp1 = input.indexOf(' ');
      int esp2 = input.indexOf(' ', esp1 + 1);

      String nome = input.substring(esp1 + 1, esp2);
      float valor = input.substring(esp2 + 1).toFloat();

      if (nome == "offset0") offset[0] = valor;
      else if (nome == "sens0") sensibilidade[0] = valor;
      else if (nome == "offset1") offset[1] = valor;
      else if (nome == "sens1") sensibilidade[1] = valor;
      else {
        Serial.println("Variável desconhecida.");
        return;
      }

      Serial.print("Atualizado: ");
      Serial.print(nome);
      Serial.print(" = ");
      Serial.println(valor,3);
    }

    else if (input == "save") {
      prefs.begin("currentCFG", false);
      prefs.putFloat("offset0", offset[0]);
      prefs.putFloat("sens0", sensibilidade[0]);
      prefs.putFloat("offset1", offset[1]);
      prefs.putFloat("sens1", sensibilidade[1]);
      prefs.end();

      Serial.println("Configurações salvas com sucesso!");
    }

    else if (input == "show") {
      Serial.println("--- Configurações Atuais ---");
      for (int i = 0; i < 2; i++) {
        Serial.print("offset");
        Serial.print(i);
        Serial.print(" = ");
        Serial.println(offset[i],3);

        Serial.print("sens");
        Serial.print(i);
        Serial.print(" = ");
        Serial.println(sensibilidade[i],3);
      }
    }

    else {
      Serial.println("Comando inválido.");
    }
  }
}


void receptor(){
  
uint32_t localPulseWidth[7];
  // Cópia protegida dos valores
  noInterrupts();  // Desliga interrupções
  for (int i = 0; i < 7; i++) {
    localPulseWidth[i] = pulseWidth[i];
  }
  interrupts();   // Liga interrupções de novo

//--------------------------------------------------SWITCHS---------------------------------------------------------------------

  //SWITCH 3(SOBERANO SOBRE TODOS OS SWITCHS E CANAIS DO CONTROLE)
  
  //PARA RETIRAR AS OSCILAÇÕES INDESEJADAS ELE SUBTRAI O VALOR ANTERIOR DO VALOR ATUAL SE ESSA VARIAÇÃO FOR SUPERIOR A 20 ELE ENTRA NO IF.
  if (abs((int32_t)(localPulseWidth[2] - PpulseWidth[2])) > 20) {
    PpulseWidth[2] = localPulseWidth[2];
    //Serial.print("Sw2: ");
    //Serial.println(localPulseWidth[2]);

    //FAZ O MAPEAMENTO, ALTERAÇÃO DOS VALORES 0, 127 OU 255
    if (localPulseWidth[2] < 1300){
      SwState[2] = 0;
      controle = 0;
    }
    else if ((localPulseWidth[2] > 1300) && (localPulseWidth[2] < 1600)){
      SwState[2] = 127;
      controle = 1;
    }
    else if (localPulseWidth[2] > 1600){
      SwState[2] = 255;
      controle = -1;
    }
    
    //COMO AS VEZES ACABA LENDO O MEIO DO SWITCH QUE É UM ESTAGIO NÃO DESEJADO PARA SWITCHS DE 2 ESTAGIOS, ELE VAI COMPARAR SE O VALOR ATUAL É DIFERENTE DO VALOR ANTERIOR, SE FOR, ENTRA NO IF
    if (SwState[2] != SwPState[2]){
      Serial.print("Switch 2: ");
      Serial.println(SwState[2]);
      SwPState[2] = SwState[2];
    }
  }
  
 //SÓ LÊ OU ENVIA DADOS SE O SWITCH 2 ESTIVER NO MEIO OU NO FIM DO CURSO
 if(SwState[2] != 0){

  //SWITCH 1 (PROGRAMAÇÃO ESTAVEL OU ÁGIL)
  
  //PARA RETIRAR AS OSCILAÇÕES INDESEJADAS ELE SUBTRAI O VALOR ANTERIOR DO VALOR ATUAL SE ESSA VARIAÇÃO FOR SUPERIOR A 20 ELE ENTRA NO IF.
  if (abs((int32_t)(localPulseWidth[0] - PpulseWidth[0])) > 20) {
    PpulseWidth[0] = localPulseWidth[0];
    //Serial.print("Sw0: ");
    //Serial.println(localPulseWidth[0]);
    
    //FAZ O MAPEAMENTO, ALTERAÇÃO DOS VALORES 0 OU 255
    if (localPulseWidth[0] < 1400){
      SwState[0] = 0;
      prog = 0;
    }
    else if (localPulseWidth[0] > 1600){
      SwState[0] = 255;
      prog = 1;
    }
    
    //COMO AS VEZES ACABA LENDO O MEIO DO SWITCH QUE É UM ESTAGIO NÃO DESEJADO PARA SWITCHS DE 2 ESTAGIOS, ELE VAI COMPARAR SE O VALOR ATUAL É DIFERENTE DO VALOR ANTERIOR, SE FOR, ENTRA NO IF
    if (SwState[0] != SwPState[0]){
      Serial.print("Switch 0: ");
      Serial.println(SwState[0]);
      SwPState[0] = SwState[0];
    }
  }
  
  //SWITCH 2(TIPO DE PROGAMAÇÃO DO ACELERADOR)
  
  //PARA RETIRAR AS OSCILAÇÕES INDESEJADAS ELE SUBTRAI O VALOR ANTERIOR DO VALOR ATUAL SE ESSA VARIAÇÃO FOR SUPERIOR A 20 ELE ENTRA NO IF.
  if (abs((int32_t)(localPulseWidth[1] - PpulseWidth[1])) > 20) {
    PpulseWidth[1] = localPulseWidth[1];
    //Serial.print("Sw1: ");
    //Serial.println(localPulseWidth[1]);

    //FAZ O MAPEAMENTO, ALTERAÇÃO DOS VALORES 0 OU 255
    if (localPulseWidth[1] < 1400){
      SwState[1] = 0;
      pos = 0;
    }
    else if (localPulseWidth[1] > 1600){
      SwState[1] = 255;
      pos = 1;
    }

    //COMO AS VEZES ACABA LENDO O MEIO DO SWITCH QUE É UM ESTAGIO NÃO DESEJADO PARA SWITCHS DE 2 ESTAGIOS, ELE VAI COMPARAR SE O VALOR ATUAL É DIFERENTE DO VALOR ANTERIOR, SE FOR, ENTRA NO IF
    if (SwState[1] != SwPState[1]){
      Serial.print("Switch 1: ");
      Serial.println(SwState[1]);
      SwPState[1] = SwState[1];  
    }  
  }

  //SWITCH 4 (RÉ)
  
  //PARA RETIRAR AS OSCILAÇÕES INDESEJADAS ELE SUBTRAI O VALOR ANTERIOR DO VALOR ATUAL SE ESSA VARIAÇÃO FOR SUPERIOR A 20 ELE ENTRA NO IF.
  if (abs((int32_t)(localPulseWidth[3] - PpulseWidth[3])) > 20) {
    PpulseWidth[3] = localPulseWidth[3];
    //Serial.print("Sw3: ");
    //Serial.println(localPulseWidth[3]);

    //FAZ O MAPEAMENTO, ALTERAÇÃO DOS VALORES 0 OU 255
    if (localPulseWidth[3] < 1400){
      SwState[3] = 0;
      re = 1;
    }
    else if (localPulseWidth[3] > 1600){
      SwState[3] = 255;
      re = -1;
    }

    //COMO AS VEZES ACABA LENDO O MEIO DO SWITCH QUE É UM ESTAGIO NÃO DESEJADO PARA SWITCHS DE 2 ESTAGIOS, ELE VAI COMPARAR SE O VALOR ATUAL É DIFERENTE DO VALOR ANTERIOR, SE FOR, ENTRA NO IF
    if (SwState[3] != SwPState[3]){
      Serial.print("Switch 3: ");
      Serial.println(SwState[3]);
      SwPState[3] = SwState[3];  
    }  
  }

  //------------------------------------------POTENCIOMETROS---------------------------------------------------

  //POTENCIOMETRO 1
  
  //PARA RETIRAR AS OSCILAÇÕES INDESEJADAS ELE SUBTRAI O VALOR ANTERIOR DO VALOR ATUAL SE ESSA VARIAÇÃO FOR SUPERIOR A 20 ELE ENTRA NO IF.
  if (abs((int32_t)(localPulseWidth[4] - PpulseWidth[4])) > 20) {
    PpulseWidth[4] = localPulseWidth[4];
    //Serial.print("Pot0: ");
    //Serial.println(localPulseWidth[4]);

    //MAPEAMENTO, AO INVÉS DE FUNCIONAR DE 1000-2000 ELE VAI FUNCIONAR DE 0-8
    PotState[0] = map(localPulseWidth[4], 1000, 2000, 0, 9);  // Vai de 0 a 8
    PotState[0] = constrain(PotState[0], 0, 8);

    //PARA NÃO IMPRIMIR OU REPETIR O MESMO NÚMERO, PORQUE COMO MAPEEI, O INTERVALO ENTRE O NUMERO ATUAL E O PROXIMO É MAIOR, E COMO O IF PRINCIPAL TEM COMO CONDIÇÃO, O ABSOLUTO DA SUBTRAÇÃO DOS PULSOS TEM QUE SER SUPERIOR A 20, IRIA ENTRAR NESSE IF EM TODO O MOMENTO.
    if ( PotState[0] != PotPState[0]){
      Serial.print("PotState0: ");
      Serial.println(PotState[0]);
      PotPState[0] = PotState[0];
      a = 0;
      reg(a);

    }
  }

  //POTENCIOMETRO 2

  //PARA RETIRAR AS OSCILAÇÕES INDESEJADAS ELE SUBTRAI O VALOR ANTERIOR DO VALOR ATUAL SE ESSA VARIAÇÃO FOR SUPERIOR A 20 ELE ENTRA NO IF.
  if (abs((int32_t)(localPulseWidth[5] - PpulseWidth[5])) > 20) {
    PpulseWidth[5] = localPulseWidth[5];
    //Serial.print("Pot1: ");
    //Serial.println(localPulseWidth[5]);

    //MAPEAMENTO, AO INVÉS DE FUNCIONAR DE 1000-2000 ELE VAI FUNCIONAR DE 0-8
    PotState[1] = map(localPulseWidth[5], 1000, 2000, 0, 9);  // Vai de 0 a 8
    PotState[1] = constrain(PotState[1], 0, 8);

    //PARA NÃO IMPRIMIR OU REPETIR O MESMO NÚMERO, PORQUE COMO MAPEEI, O INTERVALO ENTRE O NUMERO ATUAL E O PROXIMO É MAIOR, E COMO O IF PRINCIPAL TEM COMO CONDIÇÃO, O ABSOLUTO DA SUBTRAÇÃO DOS PULSOS TEM QUE SER SUPERIOR A 20, IRIA ENTRAR NESSE IF EM TODO O MOMENTO.
    if ( PotState[1] != PotPState[1]){
      Serial.print("PotState0: ");
      Serial.println(PotState[1]);
      PotPState[1] = PotState[1];
      a = 1;
      
      reg(a);
      
    }
  }
 }

  //------------------------------------------ACELERADOR-----------------------------------------

   //ACELERADOR SÓ FUNCIONA QUANDO O SWITCH 2 ESTIVER NO MEIO, PORQUE ESSA É A POSIÇÃO QUE A PONTE H IRÁ FUNCIONAR
  if((SwState[2] == 127) && (aux != 127)){
       //bitSet(estadoRegistrador, 3); // coloca bit 3 em HIGH

      // Exemplo: desativar o pino 1
      bitSet(estadoRegistrador, 0); // coloca bit 0 em HIGH EN R
      bitSet(estadoRegistrador, 1); // coloca bit 1 em HIGH EN L
      bitSet(estadoRegistrador, 2); // coloca bit 4 em HIGH MR1
      bitSet(estadoRegistrador, 3); // coloca bit 4 em HIGH MR2
      bitSet(estadoRegistrador, 4); // coloca bit 4 em HIGH
      bitSet(estadoRegistrador, 5); // coloca bit 5 em HIGH
      bitClear(estadoRegistrador, 6); // coloca bit 6 em LOW
      bitClear(estadoRegistrador, 7); // coloca bit 7 em LOW
      
      digitalWrite(LATCH_PIN[2], LOW);
      shiftOut(DATA_PIN_1[2], CLOCK_PIN[2], MSBFIRST, estadoRegistrador);
      digitalWrite(LATCH_PIN[2], HIGH);
      Serial.println("ENTROU PRIMEIRA CONDIÇÃO");
      aux = 127;
  }
    
    int mult;
    //Filtragem com média móvel
    total = total - readings[readIndex];
    readings[readIndex] = localPulseWidth[6];
    total = total + readings[readIndex];
    average = total / numReadings;
    AceleradorState = constrain(map(average, 104 , 194, -SwState[1] , 255), -SwState[1] , 255);
  
    
    // SE O SWITCH 2 ESTIVER NO MAXIMO, O ACELERADOR VAI DE -255 A 255
    if (pos == 1){
      mult = 2;
  
      //COMO TEM VALORES QUE OSCILAM RAPIDO ENTRE eps*mult*2 UNIDADES E O VALOR ACABA VARIANDO EM +/-12 O IF É PARA DEIXAR UMA ZONA MORTA NO MEIO DO ACELERADOR
      if (abs(AceleradorState) <= 20){
        AceleradorState = 0; 
        re = 0; 
      }
  
      //AS VEZES O VALOR NÃO ALCANÇA O -255, ESSE IF É PARA FORÇAR O -255 POR CONTA DAS OSCILAÇÕES
      else if (AceleradorState <= -255 + (eps*mult)){
        AceleradorState = -255; 
        re = -1; 
      }
  
      
      //AS VEZES O VALOR NÃO ALCANÇA O 255, ESSE IF É PARA FORÇAR O 255 POR CONTA DAS OSCILAÇÕES
      else if (AceleradorState >= 255 - (eps*mult)){
        AceleradorState = 255; 
        re = 1; 
      }
    }
  
    //SE O SWITCH 2 ESTIVER NO MINIMO O ACELERADOR VAI DE 0 A 255
      else if (pos == 0){
        mult = 1;
  
        //COMO TEM VALORES QUE OSCILAM RAPIDO ENTRE eps*mult UNIDADES E O VALOR ACABA VARIANDO EM +/-3 O IF É PARA FORÇAR O 0 CASO ESTEJA PROXIMO
        if (AceleradorState <= 20){
          AceleradorState = 0;  
        }
  
        //AS VEZES O VALOR NÃO ALCANÇA O 255, ESSE IF É PARA FORÇAR O 255 POR CONTA DAS OSCILAÇÕES
        else if (AceleradorState >= 255 - (eps*mult)){
          AceleradorState = 255;  
        }
        AceleradorState = AceleradorState*re;
      }
  
      //PROGRAMAÇÃO ESTAVEL
      if (prog == 0){
        
        //PARA NÃO REPETIR OS VALORES CASO FOREM IGUAIS OU PRÓXIMOS, COMPARA O ESTADO ATUAL E O ESTADO ANTERIOR
        if (abs((int32_t)(AceleradorState - AceleradorPState)) > eps*mult){ 
          AceleradorPState = AceleradorState;
          Serial.print("Acelerador: ");
          Serial.println(AceleradorState);
          ponteh();
        }  
      }
      //PROGRAMAÇÃO SENSÍVEL
      else if (prog == 1){
        Serial.print("Acelerador: ");
        Serial.println(AceleradorState);
        ponteh();
      }
      
  
  if ((SwState[2] == 255)){
    if ((re == 1) && (aux != 255)){
        bitClear(estadoRegistrador, 0); // coloca bit 0 em LOW
        bitClear(estadoRegistrador, 1); // coloca bit 1 em LOW
        bitClear(estadoRegistrador, 2); // coloca bit 2 em LOW
        bitSet(estadoRegistrador, 3); // coloca bit 3 em HIGH
        bitSet(estadoRegistrador, 4); // coloca bit 4 em LOW
        bitClear(estadoRegistrador, 5); // coloca bit 5 em LOW
        bitSet(estadoRegistrador, 6); // coloca bit 6 em HIGH
        bitClear(estadoRegistrador, 7); // coloca bit 7 em LOW
        
        digitalWrite(LATCH_PIN[2], LOW);
        shiftOut(DATA_PIN_1[2], CLOCK_PIN[2], MSBFIRST, estadoRegistrador);
        digitalWrite(LATCH_PIN[2], HIGH);
        Serial.println("ENTROU SEGUNDA CONDIÇÃO");
        aux = 255;
    }
   else if((re == -1) && (aux != -255)){
        bitClear(estadoRegistrador, 0); // coloca bit 0 em LOW
        bitClear(estadoRegistrador, 1); // coloca bit 1 em LOW
        bitSet(estadoRegistrador, 2); // coloca bit 2 em LOW //
        bitClear(estadoRegistrador, 3); // coloca bit 3 em HIGH//
        bitSet(estadoRegistrador, 4); // coloca bit 4 em LOW
        bitClear(estadoRegistrador, 5); // coloca bit 5 em LOW
        bitClear(estadoRegistrador, 6); // coloca bit 6 em HIGH
        bitSet(estadoRegistrador, 7); // coloca bit 7 em LOW
        
        digitalWrite(LATCH_PIN[2], LOW);
        shiftOut(DATA_PIN_1[2], CLOCK_PIN[2], MSBFIRST, estadoRegistrador);
        digitalWrite(LATCH_PIN[2], HIGH);
        Serial.println("ENTROU TERCEIRA CONDIÇÃO");
        aux = -255;
  
    }
    else if((re == 0) && (aux != 10)){
        bitClear(estadoRegistrador, 0); // coloca bit 0 em LOW
        bitClear(estadoRegistrador, 1); // coloca bit 1 em LOW
        bitSet(estadoRegistrador, 2); // coloca bit 2 em HIGH //
        bitSet(estadoRegistrador, 3); // coloca bit 3 em HIGH//
        bitSet(estadoRegistrador, 4); // coloca bit 4 em LOW
        bitClear(estadoRegistrador, 5); // coloca bit 5 em LOW
        bitClear(estadoRegistrador, 6); // coloca bit 6 em LOW
        bitClear(estadoRegistrador, 7); // coloca bit 7 em LOW
        
        digitalWrite(LATCH_PIN[2], LOW);
        shiftOut(DATA_PIN_1[2], CLOCK_PIN[2], MSBFIRST, estadoRegistrador);
        digitalWrite(LATCH_PIN[2], HIGH);
        Serial.println("ENTROU TERCEIRA CONDIÇÃO");
        aux = 10;
  
    }  
  }
  else if ((SwState[2] == 0) && (aux != 0)){
        bitClear(estadoRegistrador, 0); // coloca bit 0 em LOW
        bitClear(estadoRegistrador, 1); // coloca bit 1 em LOW
        bitSet(estadoRegistrador, 2); // coloca bit 0 em HIGH
        bitSet(estadoRegistrador, 3); // coloca bit 1 em HIGH
        bitClear(estadoRegistrador, 4); // coloca bit 4 em LOW
        bitClear(estadoRegistrador, 5); // coloca bit 5 em LOW
        bitClear(estadoRegistrador, 6); // coloca bit 6 em LOW
        bitClear(estadoRegistrador, 7); // coloca bit 7 em LOW
        
        digitalWrite(LATCH_PIN[2], LOW);
        shiftOut(DATA_PIN_1[2], CLOCK_PIN[2], MSBFIRST, estadoRegistrador);
        digitalWrite(LATCH_PIN[2], HIGH);  
        Serial.println("ENTROU CONDIÇÃO quarta");
        aux = 0;

        
  }
}


void reg(int a){

    if (PotState[a] == 0){
        valor[a] = 0b00000000; // TODAS EM HIGH
    }
    else if (PotState[a] == 1){
      valor[a] = 0b00000001;  // Q0  em LOW, todos os outros em HIGH
    }
    else if (PotState[a] == 2){
      valor[a] = 0b00000011;  // Q0 E Q1  em LOW, todos os outros em HIGH
    }
    else if (PotState[a] == 3){
      valor[a] = 0b00000111;  // Q0, Q1, Q2  em LOW, todos os outros em HIGH
    }
    else if (PotState[a] == 4){
      valor[a] = 0b00001111;  // Q0, Q1, Q2, Q3  em LOW, todos os outros em HIGH
    }
    else if (PotState[a] == 5){
      valor[a] = 0b00011111;  // Q0, Q1, Q2, Q3, Q4  em LOW, todos os outros em HIGH
    }
    else if (PotState[a] == 6){
      valor[a] = 0b00111111;  // Q0, Q1, Q2, Q3, Q4, Q5  em LOW, todos os outros em HIGH
    }
    else if (PotState[a] == 7){
      valor[a] = 0b01111111;  // Q0, Q1, Q2, Q3, Q4, Q5, Q6  em LOW, todos os outros em HIGH
    }
    else if (PotState[a] == 8){
      valor[a] = 0b11111111;  // Q0, Q1, Q2, Q3, Q4, Q5, Q6, Q7  em LOW
    }
    // Enviar o valor para o registrador
    digitalWrite(LATCH_PIN[a], LOW);
    shiftOut(DATA_PIN_1[a], CLOCK_PIN[a], MSBFIRST, valor[a]);
    digitalWrite(LATCH_PIN[a], HIGH);

} 

void ponteh(){
  if (pos == 0){
      if (re == 1){
        //Serial.println("ENTROU POS 0 RE 0");
        analogWrite(RPWM, AceleradorState);
        analogWrite(LPWM, 0);
        bitClear(estadoRegistrador, 2); // coloca bit 3 em LOW MR1
        bitSet(estadoRegistrador, 3); // coloca bit 4 em HIGH MR2;
        digitalWrite(LATCH_PIN[2], LOW);
        shiftOut(DATA_PIN_1[2], CLOCK_PIN[2], MSBFIRST, estadoRegistrador);
        digitalWrite(LATCH_PIN[2], HIGH);
      }
      else if (re == -1){
        //Serial.println("ENTROU POS 0 RE 1");
        analogWrite(RPWM, 0);
        analogWrite(LPWM, abs(AceleradorState));
        bitSet(estadoRegistrador, 2); // coloca bit 3 em HIGH MR1
        bitClear(estadoRegistrador, 3); // coloca bit 4 em LOW MR2;
        digitalWrite(LATCH_PIN[2], LOW);
        shiftOut(DATA_PIN_1[2], CLOCK_PIN[2], MSBFIRST, estadoRegistrador);
        digitalWrite(LATCH_PIN[2], HIGH);
        
      }    
    }
     else if (pos == 1){
      if (abs(AceleradorState) <= 20){
        
        Serial.println("ENTROU NO 0 ");
        analogWrite(LPWM, 0);
        analogWrite(RPWM, 0);
        bitSet(estadoRegistrador, 2); // coloca bit 3 em HIGH MR1
        bitSet(estadoRegistrador, 3); // coloca bit 4 em HIGH MR2;
        digitalWrite(LATCH_PIN[2], LOW);
        shiftOut(DATA_PIN_1[2], CLOCK_PIN[2], MSBFIRST, estadoRegistrador);
        digitalWrite(LATCH_PIN[2], HIGH);
      }
      else if (AceleradorState < -20){
        Serial.println("ENTROU POS 1 E DA RE"); 
        analogWrite(LPWM, abs(AceleradorState));
        analogWrite(RPWM, 0);
        bitSet(estadoRegistrador, 2); // coloca bit 3 em HIGH MR1
        bitClear(estadoRegistrador, 3); // coloca bit 4 em LOW MR2;
        digitalWrite(LATCH_PIN[2], LOW);
        shiftOut(DATA_PIN_1[2], CLOCK_PIN[2], MSBFIRST, estadoRegistrador);
        digitalWrite(LATCH_PIN[2], HIGH);
      }
      else if (AceleradorState > 20){
      Serial.println("ENTROU POS 1 E VAI AVANTE 0");
        analogWrite(RPWM, AceleradorState);
        analogWrite(LPWM, 0);
        bitClear(estadoRegistrador, 2); // coloca bit 3 em LOW MR1
        bitSet(estadoRegistrador, 3); // coloca bit 4 em HIGH MR2;
        digitalWrite(LATCH_PIN[2], LOW);
        shiftOut(DATA_PIN_1[2], CLOCK_PIN[2], MSBFIRST, estadoRegistrador);
        digitalWrite(LATCH_PIN[2], HIGH);
      }     
  }
 }
