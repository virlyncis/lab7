#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// Данные Wi-Fi
const char* ssid = "Your_SSID";
const char* password = "Your_PASSWORD";

// Создание веб-сервера
ESP8266WebServer server(80);

// Пины
const int LDR_PIN = A0;

const int LED1_PIN = 11;
const int LED2_PIN = 12;
const int LED3_PIN = 13;

// Состояния светодиодов
bool ledStates[3] = {LOW, LOW, LOW};

// Чтение датчика
int readLuxValue() {
  return analogRead(LDR_PIN);
}

// Создание HTML-страницы
String createHtmlPage() {

  int lux = readLuxValue();

  String html = "<!DOCTYPE html><html><head>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>ESP8266 Web Control</title>";

  html += "<style>";
  html += "body { font-family: Arial; text-align: center; }";
  html += ".led-status { margin: 10px; padding: 10px; border: 1px solid #ccc; display: inline-block; }";
  html += "button { padding: 10px 20px; font-size: 16px; margin: 5px; }";
  html += "</style>";

  html += "</head><body>";

  html += "<h1>Сбор данных с LDR</h1>";
  html += "<p>Текущее значение АЦП (0-1023): <b>";
  html += String(lux);
  html += "</b></p>";

  html += "<h1>Управление светодиодами</h1>";

  for (int i = 0; i < 3; i++) {

    String status = (ledStates[i] == HIGH) ? "ВКЛ" : "ВЫКЛ";
    String color = (ledStates[i] == HIGH) ? "green" : "red";

    html += "<div class='led-status' style='border-color:";
    html += color;
    html += ";'>";

    html += "<h3>LED ";
    html += String(i + 1);
    html += "</h3>";

    html += "<p>Статус: <span style='color:";
    html += color;
    html += ";'><b>";
    html += status;
    html += "</b></span></p>";

    html += "<a href='/L";
    html += String(i + 1);
    html += "_ON'><button>ВКЛ</button></a>";

    html += "<a href='/L";
    html += String(i + 1);
    html += "_OFF'><button>ВЫКЛ</button></a>";

    html += "</div>";
  }

  html += "</body></html>";

  return html;
}

// Главная страница
void handleRoot() {
  server.send(200, "text/html", createHtmlPage());
}

// LED 1
void handleLed1On() {
  ledStates[0] = HIGH;
  digitalWrite(LED1_PIN, HIGH);
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleLed1Off() {
  ledStates[0] = LOW;
  digitalWrite(LED1_PIN, LOW);
  server.sendHeader("Location", "/");
  server.send(303);
}

// LED 2
void handleLed2On() {
  ledStates[1] = HIGH;
  digitalWrite(LED2_PIN, HIGH);
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleLed2Off() {
  ledStates[1] = LOW;
  digitalWrite(LED2_PIN, LOW);
  server.sendHeader("Location", "/");
  server.send(303);
}

// LED 3
void handleLed3On() {
  ledStates[2] = HIGH;
  digitalWrite(LED3_PIN, HIGH);
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleLed3Off() {
  ledStates[2] = LOW;
  digitalWrite(LED3_PIN, LOW);
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {

  Serial.begin(115200);

  // Настройка светодиодов
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  pinMode(LED3_PIN, OUTPUT);

  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
  digitalWrite(LED3_PIN, LOW);

  // Подключение к Wi-Fi
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected");

  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // Настройка маршрутов
  server.on("/", handleRoot);

  server.on("/L1_ON", handleLed1On);
  server.on("/L1_OFF", handleLed1Off);

  server.on("/L2_ON", handleLed2On);
  server.on("/L2_OFF", handleLed2Off);

  server.on("/L3_ON", handleLed3On);
  server.on("/L3_OFF", handleLed3Off);

  server.begin();

  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}