#include<WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32_AP";
const char* password = "1234567789";

WebServer server(80);

struct Leitura{
  String clientID = "";
  String temperatura = "";
  String umidade = "";
  String sensacaoTermica = "";
};

Leitura ultimasLeituras[15];
int contLeituras = 0;

void handleRoot(){
  String html = "<html><head> <meta http-equiv='refresh' content='2'/></head><body>";
  html += "<h1>Dados Recebidos</h1>";
  html += "<table border='1'>";
  html += "<tr><th>ID</th><th>Umidade</th><th>Temperatura</th><th>Sensacao Termica</th></tr>";
  for(int i = 0; i < contLeituras; i++){
    html += "<tr><td>" + ultimasLeituras[i].clientID + "</td><td>" + ultimasLeituras[i].umidade + "</td><td>" + ultimasLeituras[i].temperatura + "</td><td>" + ultimasLeituras[i].sensacaoTermica + "</td><td></tr>";
  }
  html += "</table>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleData(){
  if(server.hasArg("client_id") && server.hasArg("temp") && server.hasArg("hum") && server.hasArg("sensacaoTermica")){
    if(contLeituras < 15){
      ultimasLeituras[contLeituras].clientID = server.arg("client_id");
      ultimasLeituras[contLeituras].temperatura = server.arg("temp");
      ultimasLeituras[contLeituras].umidade = server.arg("hum");
      ultimasLeituras[contLeituras].sensacaoTermica = server.arg("sensacaoTermica");
      contLeituras++;
    }else{
      for(int i = 0; i < 14; i++){
        ultimasLeituras[i] = ultimasLeituras[i+1];
      }
      ultimasLeituras[14].clientID = server.arg("client_id");
      ultimasLeituras[14].temperatura = server.arg("temp");
      ultimasLeituras[14].umidade = server.arg("hum");
      ultimasLeituras[14].sensacaoTermica = server.arg("sensacaoTermica");

    }
    server.send(200, "text/plain", "Dados recebidos com sucesso");
  }else{
    server.send(400, "text/plain", "Parâmetros ausentes");
  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("Endereço IP do AP: ");
  Serial.println(IP);
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
  Serial.println("Servidor iniciado!");
}

void loop() {
  // put your main code here, to run repeatedly:
  server.handleClient();
}
