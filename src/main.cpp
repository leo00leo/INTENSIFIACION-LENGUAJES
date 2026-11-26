#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

#define ROJO 0
#define AMARILLO 1
#define VERDE 2

const char* ssid = "CESJT";
const char* password = "itisjtsmg";

const int leds[3] = {1,2,3}; 
String fondo_s="lighgrey", txt_acc_s="XXXX", tiempo_s="XXs", refresh="";
AsyncWebServer server(80);
int t_act, t_prev=0; t_delay=500;
bool alarma = false, led_encendido=false;

const char pagina_template[] PROGMEM= R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset= 'utf-8'>
<title> Controlador de Acceso </title>
<style>
    .body{
    background-color: grey;
    }
    .titulo{
    font-size: "IMPACT"
    text-align: center;
    padding-top: 36px;
    }       
    .boton1{
    width: 110px;
    height: 40px;
    font-weight:bold;
    border-radius: 2px solid black;
    baclground-color:red;
    }
    .boton2{
    width: 110px;
    height: 40px;
    font-wight:bold;
    border-radius:2px solid black;
    background-color: green;
    }
    .boton3{
    width: 110px;
    height: 40px;
    font-weight: bold;
    border-radius: 2px solid black;
    background-color: orange;
    }
    </style>
    </head>
    <body>
    <h1 class= "titulo"> CONTROL DE ACCESO </h1>

    <p>
        <a href= "/cerrar">
        <button class="boton1>CERRAR</button>
        </a>

        <a href= "/habilitar">
        <button class= "boton2">HABILITAR</button>
        </a>

        <a href= "/alarma">
        <button class= "boton2>ALARMA</button>
        </a>

        <div class="estado">
        <
    </p>
    </body<
    <html>
)rawliteral";

void setup (){
    Serial.begin(115200);
    for(int i=0;i<3;i++) pinMode(leds[i],OUTPUT);
    Serial.print("Conectando a ");
    Serial.println(ssid);
    WiFi.begin(ssid, password);
    // Conexion wifi como antes
    int timeout = 20; 
    while (WiFi.status() != WL_CONNECTED && timeout > 0) {
        delay(500);
        Serial.print(".");
        timeout--;
    }

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("\nFallo la conexion. Reiniciando...");
        delay(1000);
        ESP.restart();
    }
    Serial.println("\nWiFi conectado!");
    Serial.print("Dirección IP: http://");
    Serial.println(WiFi.localIP());

    server.on("/", HTTP_GET, [](AsyncWebServerRequest* request){
      String pagina = pagina_template;
      if(txt_acc_s=="HABILITAR"){
        t--;
        tiempo_s=t
        if(t==0){
            txt_acc_s= "CIERRE";
            tiempo_s= "XXs";
            refresh= "";
        }

      }
      pagina.replace("__FONDO_DIV__", fondo_s);  
      pagina.replace("__TXT_ACCESO__", txt_acc_s);  
      pagina.replace("__TIEMPO__", tiempo_s);  
      pagina.replace("__REFRESH__", refresh_s);  
            
        request->send(200, "text/html", pagina);

    });
    
    
    server.on("/habilitar", HTTP_GET, [](AsyncWebServerRequest* request){
        digitalWrite(leds[VERDE],HIGH);
        digitalWrite(leds[ROJO],LOW);
        digitalWrite(leds[AMARILLO],LOW);
        alarma=false;
        fondo_s="green";
        txt_acc_s="HABILITAR";
        refresh="1"; //lo dice la consigna, lo del meta http equiv
        request -> redirect ("/");
    });
    server.on("/cerrar", HTTP_GET, [](AsyncWebServerRequest* request){
        digitalWrite(leds[ROJO],HIGH);
        digitalWrite(leds[VERDE],LOW);
        digitalWrite(leds[AMARILLO],LOW);
        alarma=false;
        fondo_s= "red";
        txt_acc_s="CERRADO"
        request -> redirect ("/");
    });
    server.on("/alarma", HTTP_GET, [](AsyncWebServerRequest* request){
        alarma=true;
        t_previo=t_act;
        request -> redirect ("/");
    });
}
void loop(){
    t_act=millis();
    if (alarma){
        if(t_act-t_prev>=t_delay){
            t_prev=t_act;
            if(led_encendido){
                digitalWrite(leds[AMARILLO],LOW);
                led_encendido=false;
            } else{
                digitalWrite(leds[AMARILLO],HIGH);
                led_encendido=true;
            }
        }
    }
}
// COSAS QUE CAMBIAN:

// __FONDO_DIV__ --> Fondo_S
//__TXT_ACCESI__ --> txt_acc_s
//__tiempo__     --> tiempo_s
// __refresh__   --> refresh_s