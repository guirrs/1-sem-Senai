#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <LiquidCrystal_I2C.h>

#include "internet.h"

WiFiClient espClient;
PubSubClient client(espClient);
LiquidCrystal_I2C lcd(0x27, 20, 4);

const char *mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char *mqtt_id = "esp_32-senai134-GuinasComunicas";
const char *mqtt_topic_sub = "senai134/mesa04/esp_inscrito";
const char *mqtt_topic_pub = "senai134/mesa04/esp_publicando1";

unsigned long timestamp;

float temp;
float umid;

void mqqtconect();
void callback(char *, byte *, unsigned int);
void mostraDisplay(float temp, float umid);
void painel(void);

void setup()
{
  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
  conectaWiFi();
}
void loop()
{
  String mensagem = "";
  JsonDocument doc;
  serializeJson(doc, mensagem);

  checkWiFi();

  if (!client.connected())
    mqqtconect();

  client.loop();
  unsigned int tempoAtual = millis();
  static unsigned int tempoInicial;
  if (tempoAtual - tempoInicial > 1000)
  {
    //client.publish(mqtt_topic_pub, mensagem.c_str());
    tempoInicial = tempoAtual;
  }
  //Serial.println(mensagem);
  mostraDisplay(temp, umid);
  painel();
}

void mqqtconect()
{
  while (!client.connected())
  {
    if (client.connect(mqtt_id))
    {
      Serial.println("MQTT conectado com sucesso");
      client.subscribe(mqtt_topic_pub);
    }
    else
    {
      Serial.print("Falha na conexão. Código: ");
      Serial.println(client.state());
      delay(5000);
    }
  }
}
void callback(char *topic, byte *payload, unsigned int lenght)
{
  Serial.printf("Mendagem recebida %s: ", topic);
  String mensagem = "";
  for (unsigned int i = 0; i < lenght; i++)
  {
    mensagem += (char)payload[i];
  }
  Serial.println(mensagem);

  JsonDocument doc;
  //DeserailizationError eh um funcao especifica dessa biblioteca, caso nao leia o doc, vai mandar o erro
  DeserializationError erro = deserializeJson(doc, mensagem);
  if (erro)
  {
    Serial.println("Erro ao desserializar JSON");
    return;
  }

  if (!doc["temperatura"].isNull())
  {
    temp = doc["temperatura"];
  }
  if(!doc["umidade"].isNull())
  {
    umid = doc["umidade"];
  }
  if (!doc["timestamp"].isNull())
  {
    timestamp = doc["timestamp"];
  }

}
  void mostraDisplay(float temp, float umid)
  {
    float temperatura = temp;
    float umidade = umid;

    lcd.setCursor(0,1);
    //constrain eh uma biblioteca do arduino
    temperatura = constrain(temp, 0, 90);
    lcd.print(temperatura, 1);

    umidade = constrain(umidade, 0, 100);
    lcd.setCursor(0,2);
    lcd.print(umidade, 1);
  }

void painel()
{
  lcd.home();
  lcd.print("Temperatura:     C");
  lcd.setCursor(0,1);
  lcd.print("Tempo: ");
  lcd.println(timestamp);
  lcd.setCursor(0,2);
  lcd.print("umidade:     %");
}