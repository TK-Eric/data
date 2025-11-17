#include <Arduino.h>
#include <WIFI.h>
#include <ezTime.h>

void conexaoWiFi();

void reconexaoWiFi();

const char *SSID = "SALA 25";
const char *SENHA = "info@134";

const unsigned long tempoEsperaConexao = 5000;
const unsigned long tempoEsperaReconexao = 5000;

Timezone sp;

void setup() {
  
  Serial.begin(115200);

  conexaoWiFi();

  waitForSync();

  sp.setLocation("America/Sao_Paulo");
  //sp.setPosix("UTC-3");

 //mudar o formato de data e hora
// Serial.println(sp.minute());
// Serial.println(sp.second());
// Serial.println(sp.hour());
// Serial.println(sp.day());
// Serial.println(sp.month());
// Serial.println(sp.year());
// Serial.println(sp.dayOfYear());
// Serial.println(sp.isDST());
// Serial.println(sp.isAM());
// Serial.println(sp.isPM());

// --- Outros códigos úteis ---
  // Y -> Ano completo (2025)
  // y -> Ano com 2 dígitos (25)
  // m -> Mês (01-12)
  // d -> Dia (01-31)
  // H -> Hora (00-23)
  // i -> Minuto (00-59)
  // s -> Segundo (00-59)
  // l -> Dia da semana por extenso (Thursday)
  // D -> Dia da semana abreviado (Thu)
  // F -> Nome completo do mês (November)
  // M -> Nome abreviado do mês (Nov)
  // a/A -> am/pm
  // O/P -> Diferença UTC (-0300 / -03:00)
  // T -> Sigla do fuso (BRT)
  // Z -> Offset em segundos (-10800)
  // z -> Dia do ano (0–365)


Serial.println (sp.dateTime("\\Ho\\j\\e é l, d \\d\\e F \\d\\e Y, \\a\\g\\o\\r\\a \\s\\ã\\o H:i:s - (A) (\\B\\R\\T) "));



}

void loop() {
  reconexaoWiFi();

  if(minuteChanged())
  {
    Serial.println("o minuto mudou");
  }
}

void conexaoWiFi (){
Serial.printf("Conetando ao WIFI : %s", SSID);

  WiFi.begin(SSID, SENHA);

  unsigned long tempoinicialWiFi = millis();

  while (WiFi.status() != WL_CONNECTED)
  {
Serial.print(".");
delay(500 );
  }

if (WiFi.status() == WL_CONNECTED)
{
Serial.println("Conectado!");
Serial.print("Endereco de IP:  ");
Serial.println(WiFi.localIP()); 

}else{
  Serial.print("falha ao conectar");
}
}

void reconexaoWiFi(){
  
unsigned long tempoAtual = millis();
unsigned long tempoUltimaConexao= 0;

if (tempoAtual - tempoUltimaConexao > tempoEsperaConexao)

{
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println ("conexao wifi perdida");
    conexaoWiFi();
  }
tempoUltimaConexao = tempoAtual;
}


}