#include <Arduino.h>
#include <WiFi.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <time.h> // Biblioteca necessária para formatação de data

// --- Configurações de Rede ---
const char* ssid = "NOME_DA_SUA_REDE_WIFI";
const char* password = "SENHA_DA_SUA_REDE_WIFI";

// --- Configurações do NTP ---
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = -10800; // Brasil (GMT-3)
const int   updateInterval_ms = 600000;

// --- Inicialização dos Clientes ---
WiFiUDP ntpUDP;
// Usando a biblioteca padrão de Fabrice Weinberg
NTPClient timeClient(ntpUDP, ntpServer, gmtOffset_sec, updateInterval_ms);

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("Iniciando a conexão Wi-Fi...");

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("Wi-Fi conectado com sucesso!");
  Serial.print("Endereço IP: ");
  Serial.println(WiFi.localIP());

  timeClient.begin();
}

void loop() {
  timeClient.update();

  // Obtém o Epoch Time (segundos desde 1970)
  unsigned long epochTime = timeClient.getEpochTime();
  
  // Obtém a hora já formatada (HH:MM:SS) da biblioteca
  String formattedTime = timeClient.getFormattedTime();

  // --- Formatação da Data (YYYY-MM-DD) ---
  // Converte o Epoch Time para uma estrutura de tempo
  struct tm *ptm = gmtime ((time_t *)&epochTime); 
  
  int monthDay = ptm->tm_mday;
  int currentMonth = ptm->tm_mon + 1; // Mês é de 0 a 11, então somamos 1
  int currentYear = ptm->tm_year + 1900; // Ano é o número de anos desde 1900
  
  String formattedDate = String(currentYear) + "-" + String(currentMonth) + "-" + String(monthDay);

  // Exibe as informações no monitor serial
  Serial.println("--- Sincronização de Tempo ---");
  Serial.print("Data: ");
  Serial.println(formattedDate);
  Serial.print("Hora: ");
  Serial.println(formattedTime);
  Serial.print("Epoch Time: ");
  Serial.println(epochTime);
  Serial.println("------------------------------");

  // Aguarda 10 segundos antes da próxima exibição
  delay(10000);
}