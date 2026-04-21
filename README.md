# 🌱 FarmTech Solutions  
## Sistema de Irrigação Inteligente (Fase 2)

---

## 📌 Descrição do Projeto

Este projeto simula um sistema de irrigação inteligente utilizando o microcontrolador ESP32 na plataforma Wokwi, aplicando conceitos de IoT na agricultura digital.

O sistema coleta dados simulados do ambiente e toma decisões automatizadas para irrigação, com o objetivo de **otimizar o uso de água e melhorar a produtividade agrícola**.

---

## 🎯 Objetivo

Desenvolver um sistema capaz de:

- Monitorar a umidade do solo (via DHT22 – simulação)
- Simular níveis de nutrientes (N, P, K) com botões
- Simular o pH do solo utilizando sensor LDR
- Acionar automaticamente a irrigação através de um relé

---

## 🌱 Cultura Agrícola Base

A lógica do sistema foi baseada na cultura da **soja (Glycine max)**, amplamente cultivada no Brasil.

### 📊 Parâmetros utilizados:

- **Umidade ideal:** 50% – 70%  
- **pH ideal:** 5,5 – 6,8  
- **Nutrientes essenciais:** Nitrogênio (N), Fósforo (P) e Potássio (K)

---

## 🧠 Lógica de Irrigação

A irrigação é ativada apenas quando todas as condições abaixo são atendidas:

- 💧 Umidade do solo < 50%  
- ⚗️ pH entre 5 e 7  
- 🌿 Presença de N, P e K (botões pressionados)  
- 🌧️ Ausência de previsão de chuva

A faixa de umidade foi definida considerando que valores abaixo de 50% indicam início de estresse hídrico na cultura da soja. Dessa forma, a irrigação ocorre apenas quando necessário, evitando desperdício de água.

A faixa de pH entre 5 e 7 foi adotada por representar condições ideais para absorção de nutrientes pela planta, garantindo maior eficiência no cultivo.

A previsão de chuva foi adotada para otimizar o uso de recursos hídricos, evitando irrigação desnecessária.

Caso qualquer condição não seja satisfeita, a irrigação permanece desligada.

---

## 🔄 Funcionamento do Sistema

### 1. Leitura dos Sensores

O ESP32 coleta:

- Umidade → DHT22  
- pH (simulado) → LDR  
- Nutrientes → Botões (NPK)

---

### 2. Consulta na api em Python

Verifica se a previsão de chuva, para simular digita 1 no terminal se tem e digita 0 se não tem, por padrão vem como sem chuva.

---

### 3. Ajuste do pH (Simulação)

Os nutrientes influenciam o pH de forma simplificada:

- N → +0.5  
- P → +0.3  
- K → +0.2  

> ⚠️ Esses valores representam uma **modelagem didática**, não científica exata.

---

### 4. Tomada de Decisão

O sistema avalia as condições e:

- ✅ Liga o relé (irrigação)  
- ❌ Desliga o relé  

---

### 5. Análise em R

Os dados coletados pelo ESP32 são exibidos no terminal em formato JSON, permitindo sua exportação manual para análise em R.

Essa estratégia foi adotada devido à ausência de integração direta entre o ambiente de simulação e ferramentas externas.

---

## ⚙️ Componentes Utilizados

| Componente   | Função                    |
|--------------|---------------------------|
| ESP32        | Controle principal        |
| DHT22        | Umidade do solo (simulada)|
| LDR          | pH do solo (simulado)     |
| 3 Botões     | N, P, K                   |
| Relé         | Controle da bomba         |
| Resistor 10kΩ| Estabilização             |

---

## 🔌 Mapeamento de Pinos

| Componente     | GPIO |
|----------------|------|
| DHT22          | 23   |
| LDR (analógico)| 34   |
| Botão N        | 25   |
| Botão P        | 26   |
| Botão K        | 27   |
| Relé           | 21   |

---

## 🌡️ Simulações Aplicadas

### 🧪 Nutrientes (NPK)

- Botões simulam presença dos nutrientes  
- Pressionado = TRUE  
- Solto = FALSE  

---

### 🌞 pH do Solo

- Simulado via LDR  
- Convertido de 0–4095 para escala 0–14  

---

### 💧 Umidade do Solo

- Simulada com DHT22 (umidade do ar)  

---

### 🌧️ Previsão de precipitação

Devido às limitações do ambiente de simulação (Wokwi), não há integração direta com APIs externas. 

Por isso, a variável de previsão de precipitação é simulada via entrada manual no terminal:
- 1 → Há previsão de chuva
- 0 → Não há previsão de chuva

Essa abordagem permite representar a lógica do sistema mesmo sem conexão externa.

---

### 📊 Análise em R

Os dados são exibidos no terminal em formato JSON e podem ser copiados para um ambiente externo de análise em R.

Essa abordagem foi adotada devido à ausência de integração direta entre o Wokwi e ferramentas de análise de dados.

---

## 🧠 Modelagem do Sistema

Como o ambiente é simulado, foram feitas adaptações:

- Sensores reais substituídos por equivalentes didáticos  
- Relações químicas simplificadas  
- Decisão baseada em regras lógicas  

Essa abordagem permite representar um sistema real de forma acessível em ambiente virtual.

---

## 📷 Imagem do Circuito

![Circuito Wokwi](./Image/circuito.png)

---

## 🗂️ Organização do Repositório

A estrutura do projeto no GitHub está organizada da seguinte forma:

```text
FarmTechSegundaFaseFIAP/
├── src/
│   ├── Analise.R          # Código para analisar os dados
│   ├── main.cpp           # Código principal do ESP32
│   └── previsao.py        # Código para api metereológica
├── Image/
│   └── circuito.png       # Imagem do circuito no Wokwi
├── diagram.json           # Script do circuito (Wokwi)
├── linkVideo.txt          # Link do vídeo
├── plataformio.ini        # Arquivo de configurações
└── README.md              # Documentação do projeto
```


---

## 💻 Código-Fonte

O código principal está localizado em:

src/main.cpp


Este arquivo contém toda a lógica de leitura dos sensores, processamento dos dados e controle da irrigação.

---

## 🎬 Vídeo

[▶️ Assista ao vídeo do projeto](https://youtu.be/7VU9ixC-Fq0)

---

## 📌 Considerações Finais

Este projeto demonstra, de forma prática, como conceitos de Internet das Coisas (IoT) podem ser aplicados na agricultura para otimizar recursos e automatizar processos.

Mesmo sendo um ambiente simulado, foi possível representar:

- Monitoramento de variáveis ambientais  
- Tomada de decisão automatizada  
- Integração entre sensores e atuadores  

A solução proposta contribui para o desenvolvimento de sistemas inteligentes voltados à agricultura de precisão.

---