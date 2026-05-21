#include <WiFi.h>
#include <WebServer.h>

#include "GererConsommation.h"
#include "CapteurEau.h"
#include "CapteurElectricite.h"

const char* ssid = "Galaxy";
const char* password = "nacir2003";

WebServer server(80);

// global pointer (we swap implementations dynamically)
ICapteur* capteur = nullptr;
GererConsommation* service = nullptr;

void setup()
{
    Serial.begin(115200);

    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nConnected");
    Serial.println(WiFi.localIP());

    server.on("/consommation", HTTP_GET, []()
    {
        if (!server.hasArg("type"))
        {
            server.send(400, "text/plain", "missing type");
            return;
        }

        String type = server.arg("type");

        // 🔥 DEPENDENCY INJECTION DECISION HERE
        delete capteur;

        if (type == "eau")
            capteur = new CapteurEau();
        else
            capteur = new CapteurElectricite();

        delete service;
        service = new GererConsommation(capteur);

        int result = service->calculerConsommation();

        server.send(200, "text/plain", String(result));
    });

    server.begin();
}

void loop()
{
    server.handleClient();
}