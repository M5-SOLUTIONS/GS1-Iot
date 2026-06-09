#include <WiFi.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include <PubSubClient.h>


const char* ssid = "Wokwi-GUEST";
const char* password = "";


const char* mqtt_server = "broker.hivemq.com";
const char* TOPICO_PUBLISH = "fiap/m5storage/telemetria";
const char* TOPICO_SUBSCRIBE = "fiap/m5storage/comando";


LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo valvalaReabastecimento;
WiFiClient espClient;
PubSubClient client(espClient);


const int PINO_RECURSO = 34;  
const int PINO_ENERGIA = 35;  
const int PINO_LED_ALERTA = 4; 
const int PINO_SERVO = 18;


const int PINO_LED_VERDE = 0;   
const int PINO_LED_AMARELO = 19;


int percentagemRecurso = 0;
int consumoEnergia = 0;
bool alertaAtivo = false;
int statusValvula = 0;
unsigned long ultimoEnvio = 0;


void callback(char* topic, byte* payload, unsigned int length) {
  String mensagem = "";
  for (int i = 0; i < length; i++) {
    mensagem += (char)payload[i];
  }
 
 
  if (mensagem == "abrir") {
    valvalaReabastecimento.write(90);
    statusValvula = 1;
  } else if (mensagem == "fechar") {
    valvalaReabastecimento.write(0);
    statusValvula = 0;
  }
}


void reconectarMQTT() {
  while (!client.connected()) {
   
    String clientId = "ESP32Client-" + String(random(0, 1000));
    if (client.connect(clientId.c_str())) {
   
      client.subscribe(TOPICO_SUBSCRIBE);
    } else {
      delay(1000);
    }
  }
}

void setup() {
  Serial.begin(9600);
  delay(500);
 
  pinMode(PINO_LED_ALERTA, OUTPUT);
  
  pinMode(PINO_LED_VERDE, OUTPUT);
  pinMode(PINO_LED_AMARELO, OUTPUT);

  valvalaReabastecimento.attach(PINO_SERVO);
  valvalaReabastecimento.write(0);
 
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("M5-Storage v1.0");
  lcd.setCursor(0, 1);
  lcd.print("Conectando WiFi ");

  WiFi.begin(ssid, password);
 
  int tentatives = 0;
  while (WiFi.status() != WL_CONNECTED && tentatives < 8) {
    delay(500);
    tentatives++;
  }
 
  if (WiFi.status() == WL_CONNECTED) {
    lcd.clear();
    lcd.print("WiFi Conectado!");
   
    client.setServer(mqtt_server, 1883);
    client.setCallback(callback);
  } else {
    lcd.clear();
    lcd.print("Modo Local Ativo");
  }
  delay(1000);
}

void loop() {
 
  if (WiFi.status() == WL_CONNECTED) {
    if (!client.connected()) {
      reconectarMQTT();
    }
    client.loop();
  }

  percentagemRecurso = map(analogRead(PINO_RECURSO), 0, 4095, 0, 100);
  consumoEnergia = map(analogRead(PINO_ENERGIA), 0, 4095, 0, 100);

  
  if (percentagemRecurso < 20) {
    alertaAtivo = true;
    digitalWrite(PINO_LED_ALERTA, HIGH);   
    digitalWrite(PINO_LED_AMARELO, LOW);   
    digitalWrite(PINO_LED_VERDE, LOW);     
  } 
  else if (percentagemRecurso >= 20 && percentagemRecurso < 60) {
    alertaAtivo = false;
    digitalWrite(PINO_LED_ALERTA, LOW);    
    digitalWrite(PINO_LED_AMARELO, HIGH);  
    digitalWrite(PINO_LED_VERDE, LOW);     
  } 
  else {
    alertaAtivo = false;
    digitalWrite(PINO_LED_ALERTA, LOW);    
    digitalWrite(PINO_LED_AMARELO, LOW);   
    digitalWrite(PINO_LED_VERDE, HIGH);    
  }


  lcd.setCursor(0, 0);
  lcd.print("Recurso O2: " + String(percentagemRecurso) + "%  ");
 
  lcd.setCursor(0, 1);
  if (alertaAtivo) {
    lcd.print("CRITICO! ALERTA ");
  } else {
    lcd.print("Energia: " + String(consumoEnergia) + "kW    ");
  }

 
  if (millis() - ultimoEnvio > 2000 && client.connected()) {
    ultimoEnvio = millis();
   
    String jsonPayload = "{\"status_base\":\"OPERACIONAL\",\"nivel_recurso\":" + String(percentagemRecurso) + ",\"consumo_energia\":" + String(consumoEnergia) + ",\"valvula_aberta\":" + String(statusValvula) + ",\"alerta_critico\":" + String(alertaAtivo ? "true" : "false") + "}";
   
    client.publish(TOPICO_PUBLISH, jsonPayload.c_str());
  }

  delay(100);
}