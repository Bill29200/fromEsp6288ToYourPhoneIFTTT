#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

// ==== Informations Wi-Fi ====
const char* ssid = "miro";          // Nom du réseau Wi-Fi
const char* password = "wifi1234";  // Mot de passe Wi-Fi

// ==== Configuration IFTTT ====
// ⚠️ Remplace "my_notification" par le nom EXACT de ton événement IFTTT
// (sans espaces ni majuscules)
const char* serverName = "https://maker.ifttt.com/trigger/my_notification/with/key/jkyrJpr8TTHyDbdCTuIQrMd4xqYLKB1yer2UEDQ8nSm";

// ==== Broche du bouton tactile ====
const int buttonPin = D5;  

// Variable pour suivre l'état du bouton
int lastButtonState = HIGH;

void setup() {
  Serial.begin(115200);

  pinMode(buttonPin, INPUT_PULLUP); // Bouton connecté entre D5 et GND

  // ---- Connexion Wi-Fi ----
  Serial.print("Connexion au Wi-Fi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ Connecté au Wi-Fi !");
}

void loop() {
  int buttonState = digitalRead(buttonPin);

  // Détection d’un appui (transition de HIGH → LOW)
  if (buttonState == LOW && lastButtonState == HIGH) {
    Serial.println("🔘 Bouton tactile appuyé !");
    
    if (WiFi.status() == WL_CONNECTED) {
      WiFiClient client;
      HTTPClient http;

      // Envoi d'une requête GET vers IFTTT
      http.begin(client, serverName);
      int httpResponseCode = http.GET();

      if (httpResponseCode > 0) {
        Serial.print("📩 Notification envoyée ! Code: ");
        Serial.println(httpResponseCode);
      } else {
        Serial.print("⚠️ Erreur d'envoi : ");
        Serial.println(httpResponseCode);
      }

      http.end();
    } else {
      Serial.println("❌ Wi-Fi déconnecté !");
    }

    delay(500); // Anti-rebond (évite envoi multiple)
  }

  lastButtonState = buttonState;
}
