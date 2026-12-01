#include <Wire.h> // libreria para activar la comunicacion con la pantalla LCD (l12C)
#include <LiquidCrystal_I2C.h> // Libreria pantalla LCD
#include <WiFi.h> // libreria wifi
#include <HTTPClient.h> // libreria ESP32
#include <DHT.h> // libreria sensor de temperatura 
#include <WiFiClientSecure.h> // libreria para que el ESP32 haga peticiones a la web y mandar datos a google sheets y alertas a ntfy

const char* ssid = "Alumnos Cutlajo";  // wifi con el que funcionara el proyecto      
const char* password = "Alumnos26*";   // contraseña
const String ntfy_url = "http://ntfy.sh/mini_cactus_MAGNUM"; // enlace de la suscripcion de la aplicacion para recibir alertas 
const String script_url = "https://script.google.com/macros/s/AKfycbyOJBGiAcYC6jDxt9Uev23V6fAc231h5NqMmbI-8bmLiu3hwoLrATM_WE-jP2NnJuGJnA/exec"; // script de hoja de excel 

#define uS_TO_S_FACTOR 1000000ULL // factor para convertir de segundos a microsegundos
#define TIME_TO_SLEEP  10 // tiempo que tarda en dormir cuando no hay tierra seca 

#define DHTPIN 5 // pin en el que esta conectado el sensor de temperatura 
#define DHTTYPE DHT11 // tipo de sensor de temperatura en este caso es un DHT11 

const int pinLED = 13; // pin en el que esta conectado el LED 
const int pinSensorSuelo = 35; // Pin en el que esta conectado el sensor de suelo 
const int pinReleBomba = 16; // pin en el que esta conectado el N2 del Relee
const float UMBRAL_TEMP = 28.0; // limite de temperatura que dispara la alerta de calor 

LiquidCrystal_I2C lcd(0x27, 16, 2); // direccion de la pantalla LCD en l12c (ox27) y el 16. 2) refiriendose a las filas y columnas 
DHT dht(DHTPIN, DHTTYPE);  // tipo de DHT = DHT11

void setup() {
  Serial.begin(115200);// Inicia la comunicación serie con la PC para ver mensajes de prueba en pantalla.
  pinMode(pinLED, OUTPUT); // Enciende el LED indicador (señal de que despertó) y deja el relé
  digitalWrite(pinLED, HIGH); //Mantener la bomba apagada al arrancar (lógica inversa).
  pinMode(pinReleBomba, OUTPUT);
  digitalWrite(pinReleBomba, HIGH);  //Mantener la bomba apagada al arrancar (lógica inversa).

  lcd.init();// Prende la pantalla LCD,
  lcd.backlight(); // enciende su luz de fondo
  dht.begin(); // inicializa el sensor DHT11.
  
  delay(4000); // pausa en segundos 
  
  int HSuelo = analogRead(pinSensorSuelo); // Convierte la lectura analógica del sensor de suelo a un valor digital entre 0 y 4095 (ADC).
  bool alertaTierra = (HSuelo > 3000);// indica que el umbral la tierra que esta seca debe ser mayor a 3000 para activar el riego 

  bool riego = false; // booleano para activar riego = false no activara el sistema de riego  

if (alertaTierra){ // si el umbral de la tierra es <3000 se activa automaticamente la bomba 
 riego = true;
  Serial.print("Lectura suelo ADC: "); // indica la lectura del suelo para dictaminarlo 
  Serial.println(HSuelo); // lectura que aparece en pantalla 
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Suelo ADC: "); // palabras en pantalla 
  lcd.print(HSuelo); // palabras en pantalla 
  
 
  if (alertaTierra) // uso de la condicional if para ver varios escenarios posibles (si fuera cierto)
    Serial.println("Estado: TIERRA SECA"); // palabras en pantalla 
    lcd.setCursor(0, 1); // filas y columnas para mostrar mensaje en celular 
    lcd.print("Tierra seca"); // palabras en pantalla 
    delay(500); // pausa 
    lcd.setCursor(0, 1);// filas y columnas para mostrar mensaje en celular 
    lcd.print("Regando..."); // palabras en pantalla 
    Serial.println("Estado: REGANDO"); // palabras en pantalla  
    digitalWrite(pinReleBomba, LOW);
    delay(4000); // pausa
    digitalWrite(pinReleBomba, HIGH);
    Serial.println("Estado: RIEGO COMPLETADO");
    lcd.setCursor(0, 1);//filas y columnas para mostrar mensaje en celular 
    lcd.print("ya no tengo sed");  // palabras en pantalla 
  } else { // si la humedad fuera correcta 
    Serial.println("Estado: HUMEDAD nice");  // palabras en pantalla 
    lcd.setCursor(0, 1); //filas y columnas para mostrar mensaje en celular 
    lcd.print("Humedad nice");// palabras para decir humedad correcta 
  }
  
  float temperatura = dht.readTemperature();  // lectura de temperatura 
  float humedadAmbiente = dht.readHumidity(); // lectura de temperatura 
  
  lcd.setCursor(0, 0); // uso de condiciones para dos escenarios posibles 
  if (isnan(temperatura)) {
    lcd.print("acomoda tu DHT11  "); // lectura si el ESP32 no lee el DHT11 , o no esta correctamente puesto
    temperatura = 0.0; // si el sensor de temperatura no lee ningun dato 
  } else {
    lcd.print("T:");// palabras para que aparezcan en pantalla 
    lcd.print(temperatura, 1);// palabras para que aparezcan en pantalla, redondeo para decimales  
    lcd.print("C H:");// palabras para que aparezcan en pantalla 
    lcd.print((int)humedadAmbiente);// palabras para que aparezcan en pantalla 
    lcd.print("% ");// palabras para que aparezcan en pantalla 
  }
  // si lee el sensor con su funcionamiento correcto 
  lcd.setCursor(0, 1);
  if (alertaTierra) {
    lcd.print("Seca / regado   "); // palabras que apareceran en pantalla si la condicion se cumple 
  } else {
    lcd.print(" Humedad "); // leera humedad 
  } // si la tierra estuviera seca y tuvieramos que alimentar la planta 
  
  delay(3500); // pausa 
  
  bool alertaCalor = (temperatura >= UMBRAL_TEMP); // (boleano para la alerta de calor que llega al celular) 
  
// ntenta conectarse al Wi-Fi máximo 20 veces (10 segundos en total) para no quedarse trabado gastando energía si falla la red.
  WiFi.disconnect(true);
  WiFi.begin(ssid, password); 
  int intentos = 0;
  while (WiFi.status() != WL_CONNECTED && intentos < 40) {
    delay(500);   // pausa 
    intentos++;
   
  }
  
  // si el wifi se conecto correctamente 
  if(WiFi.status() == WL_CONNECTED) {
    lcd.setCursor(0, 1); // filas y columnas para mostrar mensaje en celular 
    lcd.print("datos Guardados.");// datos guardados correctamente 
    
  
    WiFiClientSecure clientSeguro; 
    clientSeguro.setInsecure(); // Le indica al ESP32 que confíe en el servidor HTTPS de Google sin necesidad de cargar certificados pesados en memoria.
    

    // google sheets, Empaqueta las variables
    HTTPClient httpSheets; 
    httpSheets.begin(clientSeguro, script_url);
    httpSheets.addHeader("Content-Type", "application/x-www-form-urlencoded");
    httpSheets.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    String datos = "adc=" + String(HSuelo) + "&clima=" + String(temperatura) + "&riego=" + String(riego? "si" : "no");
    httpSheets.POST(datos);//en formato de formulario web
    httpSheets.end();
    

    // condicional para la alerta de calor y si el booleano se cumple en ambos casos 
    if (alertaTierra || alertaCalor) {
      HTTPClient httpNtfy; // aplicacion conectada con el ESP32 mediante wifi 
      httpNtfy.begin(ntfy_url);//(ubicacion de la suscripcion donde se registran todas las alertas)
      httpNtfy.addHeader("mini_cactus_MAGNUM", "ALERTA, me muerooo");
      httpNtfy.addHeader("Tags", "cactus,warning"); // emojis para la alerta 
      String mensaje = "Lectura del suelo: " + String( HSuelo) + "\n"; // lo que aparece en el mensaje 
      if (alertaTierra) mensaje += "Dame agua Humana"; // datos que aparecen en el mensaje 
      if (alertaCalor) mensaje += " Me asoleo no ves? " + String(temperatura, 1) + " C ";
      httpNtfy.POST(mensaje);// datos que aparecen en el mensaje 
      httpNtfy.end();// fin del mensaje 
      
      lcd.setCursor(0, 1); //  filas y columnas para mostrar el mensaje 
      lcd.print("Abre la aplicacion"); // leera en la pantalla 
    } else {
      lcd.setCursor(0, 1); //  filas y columnas para mostrar el mensaje 
      lcd.print("registro guardado en la bitacora "); // guardara los datos y mostrara este mensaje en pantalla 
    }
  } else {
    lcd.setCursor(0, 1); //  filas y columnas para mostrar el mensaje 
    lcd.print("revisa Wi-Fi     "); // si el wifi fallara 
  } // si la conexion wifi fallara para la aplicacion pareceria estos mensajes 
  
  delay(3000); // pausa de 3 segundos 
  
  lcd.clear(); // Borra todo el texto que haya quedado escrito en la pantalla LCD para dejarla en blanco antes de mostrar datos nuevos.
  lcd.print("Deep Sleep...");
  delay(1000); // pausa de 1 segundo 
  lcd.noBacklight(); 
  
// 
  digitalWrite(pinLED, LOW);// paga el LED y pone el pin en alta impedancia
  pinMode(pinLED, INPUT); // para evitar fugas de corriente mientras duerme.
  

  esp_sleep_enable_timer_wakeup((alertaTierra ? 1800ULL : TIME_TO_SLEEP) * uS_TO_S_FACTOR); // tiempo establecido para cada turo de despertar 
  esp_deep_sleep_start(); // inicio de su despertar 
}

void loop(){ 
 // muestra una vez todo y vuelve a dormirse reiniciando cada vez el ciclo muestra datos los guarda y registra y vuelve a dormir donde se reiniciara otra vez
}