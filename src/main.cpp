#include <DHT.h>
#include <ArduinoJson.h>

#define DHTPIN 23
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// Botões
#define BTN_N 25
#define BTN_P 26
#define BTN_K 27

// Sensor LDR
#define LDR_AO 34

// Relé
#define RELE 21

bool vaiChover = false;

// 🧠 HISTÓRICO (máx 10)
#define MAX_LEITURAS 10

struct Leitura {
  float umidade;
  float ph;
  bool N;
  bool P;
  bool K;
};

Leitura historico[MAX_LEITURAS];
int totalLeituras = 0;

void adicionarLeitura(float umidade, float ph, bool N, bool P, bool K) {

  // Se já tiver 20 → desloca tudo (remove o mais antigo)
  if (totalLeituras >= MAX_LEITURAS) {
    for (int i = 1; i < MAX_LEITURAS; i++) {
      historico[i - 1] = historico[i];
    }
    totalLeituras = MAX_LEITURAS - 1;
  }

  // Adiciona nova leitura no final
  historico[totalLeituras] = {umidade, ph, N, P, K};
  totalLeituras++;
}

void enviarJSON() {
  JsonDocument doc;
  JsonArray arr = doc.to<JsonArray>();

  for (int i = 0; i < totalLeituras; i++) {
    JsonObject obj = arr.createNestedObject();
    obj["umidade"] = historico[i].umidade;
    obj["ph"] = historico[i].ph;
    obj["N"] = historico[i].N;
    obj["P"] = historico[i].P;
    obj["K"] = historico[i].K;
  }

  Serial.print("JSON:");
  serializeJson(doc, Serial);
  Serial.println();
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

  // 📡 RECEBE DADO DO PYTHON
  if (Serial.available()) {
    String msg = Serial.readStringUntil('\n');
    msg.trim();

    if (msg == "1") vaiChover = true;
    if (msg == "0") vaiChover = false;
  }

  // 🌡️ sensores
  float umidade = dht.readHumidity();
  int valorLDR = analogRead(LDR_AO);

  float ph = map(valorLDR, 0, 4095, 0, 14);

  bool N = digitalRead(BTN_N) == LOW;
  bool P = digitalRead(BTN_P) == LOW;
  bool K = digitalRead(BTN_K) == LOW;

  if (N) ph += 0.5;
  if (P) ph += 0.3;
  if (K) ph += 0.2;

  // 🧠 salva leitura
  adicionarLeitura(umidade, ph, N, P, K);

  // 📊 debug
  Serial.println("-----");
  Serial.print("Umidade: "); Serial.println(umidade);
  Serial.print("pH: "); Serial.println(ph);
  Serial.print("N: "); Serial.println(N);
  Serial.print("P: "); Serial.println(P);
  Serial.print("K: "); Serial.println(K);
  Serial.print("Vai chover: "); Serial.println(vaiChover ? "SIM" : "NAO");

  // 🚿 lógica
  if (umidade < 50 && ph > 5 && ph < 7 && N && P && K && !vaiChover) {
    digitalWrite(RELE, HIGH);
    Serial.println("IRRIGANDO 💧");
  } else {
    digitalWrite(RELE, LOW);
    Serial.println("PARADO ❌");
  }

  // 🧾 imprime JSON
  Serial.println("\n📦 HISTÓRICO JSON:");
  enviarJSON();

  delay(3000);
}