
#include <WiFi.h>
#include <WebServer.h>

// WiFi details
const char* ssid = "Academic_wifi";
const char* password = "ssipmt@1234";

// Pin connections
#define PIR_PIN 27
#define LED_PIN 2

WebServer server(80);

int motionStatus = 0;

// Webpage
void handleRoot()
{
  String page = "<html><head>";
  page += "<meta http-equiv='refresh' content='2'>";
  page += "<title>Smart Monitoring System</title>";
  page += "</head><body>";

  page += "<h1>IoT Smart Monitoring System</h1>";

  if (motionStatus == HIGH)
  {
    page += "<h2>Motion Detected!</h2>";
  }
  else
  {
    page += "<h2>No Motion Detected</h2>";
  }

  page += "</body></html>";

  server.send(200, "text/html", page);
}

void setup()
{
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  // Connect WiFi
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Start web server
  server.on("/", handleRoot);
  server.begin();

  Serial.println("Server Started!");
}

void loop()
{
  motionStatus = digitalRead(PIR_PIN);

  if (motionStatus == HIGH)
  {
    Serial.println("Motion Detected!");
    digitalWrite(LED_PIN, HIGH);
  }
  else
  {
    Serial.println("No Motion Detected");
    digitalWrite(LED_PIN, LOW);
  }

  server.handleClient();

  delay(500);
}
