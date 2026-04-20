#include <DHT.h>

//teste
#define DHTPIN 23
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// Botões (NPK)
#define BTN_N 25
#define BTN_P 26
#define BTN_K 27

// Sensor LDR
#define LDR_AO 34

// Relé
#define RELE 21

//  Controle de previsão de chuva (via Serial)
bool vaiChover = false;
String inputString = "";

// ler dados do Serial 
void lerSerial() {
  while (Serial.available()) {
    char c = Serial.read();

    if (c == '\n') {
      inputString.trim();

      if (inputString == "RAIN=1") {
        vaiChover = true;
        Serial.println("Previsão: CHUVA 🌧️");
      } 
      else if (inputString == "RAIN=0") {
        vaiChover = false;
        Serial.println("Previsão: SEM CHUVA ☀️");
      }

      inputString = "";
    } else {
      inputString += c;
    }
  }
}

void setup() {
  Serial.begin(115200);

  dht.begin();

  pinMode(BTN_N, INPUT_PULLUP);
  pinMode(BTN_P, INPUT_PULLUP);
  pinMode(BTN_K, INPUT_PULLUP);

  pinMode(RELE, OUTPUT);
  digitalWrite(RELE, LOW);
}

void loop() {
  // (simulando previsão do tempo)
  lerSerial();

  // 🌡️ Umidade (DHT22)
  float umidade = dht.readHumidity();

  // 🌞 "pH" (LDR)
  int valorLDR = analogRead(LDR_AO);

  // Converter para escala tipo pH (0–14)
  float ph = map(valorLDR, 0, 4095, 0, 14);

  // 🔘 Botões (invertido por causa do pull-up)
  bool N = digitalRead(BTN_N) == LOW;
  bool P = digitalRead(BTN_P) == LOW;
  bool K = digitalRead(BTN_K) == LOW;

  // Influência dos nutrientes no pH
  if (N) ph += 0.5;
  if (P) ph += 0.3;
  if (K) ph += 0.2;

  // 📊 Debug
  Serial.println("-----");
  Serial.print("Umidade: "); Serial.println(umidade);
  Serial.print("pH: "); Serial.println(ph);
  Serial.print("N: "); Serial.println(N);
  Serial.print("P: "); Serial.println(P);
  Serial.print("K: "); Serial.println(K);
  Serial.print("Vai chover: "); Serial.println(vaiChover);

  // 🧠 Sistema de decisão por score
  int score = 0;

  // Umidade baixa → precisa irrigar
  if (umidade < 50) score += 2;
  if (umidade < 40) score += 2;

  // pH ideal
  if (ph > 5 && ph < 7) score += 2;

  // Nutrientes
  if (N) score += 1;
  if (P) score += 1;
  if (K) score += 1;

  // Penalização se vai chover
  if (vaiChover) score -= 5;

  Serial.print("Score: ");
  Serial.println(score);

  // 🚿 Decisão final
  if (score >= 4) {
    digitalWrite(RELE, HIGH);
    Serial.println("IRRIGANDO 💧");
  } else {
    digitalWrite(RELE, LOW);
    Serial.println("PARADO ❌");
  }

  delay(2000);
}