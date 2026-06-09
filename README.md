# GS1-IoT - M5-Storage

**Monitoramento Inteligente de Recursos via IoT com ESP32 + Node-RED + MQTT**

Projeto desenvolvido para demonstrar uma solução completa de Internet das Coisas (IoT) focada em monitoramento em tempo real de níveis de recursos (ex: Oxigênio) e consumo de energia, com controle remoto de válvula e alertas visuais/sonoros.

---

## 🎯 Sobre o Projeto

O **M5-Storage** é um protótipo IoT que simula o monitoramento de um sistema de armazenamento (tanque, reservatório ou máquina industrial). Ele coleta dados de sensores, envia telemetria via MQTT para a nuvem e permite o controle remoto de uma válvula de reabastecimento.

O projeto integra:
- **Hardware**: ESP32 (simulado no Wokwi)
- **Comunicação**: MQTT (HiveMQ)
- **Interface**: Dashboard web com Node-RED
- **Visualização local**: Display LCD + LEDs de status

---

## Funcionalidades

- **Monitoramento em tempo real**:
  - Nível de recurso (Oxigênio/O2) – simulado por potenciômetro
  - Consumo de energia – simulado por potenciômetro
- **Alertas automáticos**:
  - LED vermelho + mensagem no LCD quando nível < 20%
  - LED amarelo em faixa intermediária
  - LED verde quando normal
- **Controle remoto**:
  - Válvula servo-motor controlada via dashboard (abrir/fechar)
- **Publicação de telemetria**:
  - JSON enviado a cada 2 segundos para o tópico `fiap/m5storage/telemetria`
- **Dashboard Web** via Node-RED com gauges e botões de comando

---

## Tecnologias Utilizadas

| Componente          | Tecnologia                     |
|---------------------|--------------------------------|
| Microcontrolador    | ESP32                          |
| Simulação           | Wokwi                          |
| Comunicação         | MQTT (HiveMQ public broker)    |
| Dashboard           | Node-RED + Dashboard UI        |
| Display             | LCD 16x2 I2C                   |
| Atuador             | Servo Motor                    |
| Sensores            | Potenciômetros (simulados)     |
| Linguagem           | C++ / Arduino                  |

---

## Estrutura do Repositório

 ```
 
GS1-IoT/
├── Wokwi/                  
│   ├── sketch.ino          
│   ├── diagram.json       
│   └── ...
├── Node-Red/
│   └── flows.json         
├── Documentacao/
│   ├── Relatorio_Tecnico_GS_M5Storage_Final.pdf
│   └── Arquitetura_do_Progeto_M5Storage.jpg.pdf
└── Link_do_Vídeo.txt       

```


---

## Como Executar

### 1. Simulação no Wokwi (Recomendado)
1. Acesse [Wokwi](https://wokwi.com)
2. Importe o projeto usando o arquivo `diagram.json` ou abra o projeto utilizando o link `https://wokwi.com/projects/465932724086403073` 
3. Execute a simulação

### 2. Node-RED (Dashboard)
1. Instale o Node-RED
2. Importe o arquivo `Node-Red/flows.json`
3. Configure o broker MQTT (padrão: `broker.hivemq.com:1883`)
4. Acesse o dashboard (geralmente em `http://localhost:1880/ui`)

### 3. Vídeo Demonstrativo
[**Ver Vídeo no YouTube**](https://youtu.be/O-EgCccgXDg)

---

# Desenvolvido por

- Guilherme Cintra RM562850
- Erick de Faria Gama RM561951
- Matheus Nascimento Corregio RM563765
- Pedro Fonseca de Almeida RM563466
- Daniel Fonseca de Almeida RM563045
