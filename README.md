<img width="1200" height="1600" alt="image" src="https://github.com/user-attachments/assets/3aa6383d-e5ad-414c-9e77-afb229cc8591" /># green_House-autopilot

integrantes: 
Fatima Sarahi Sanchez Nuñez


*Monitoreo Ambiental y de Suelo:* Lectura periódica de temperatura, humedad relativa (DHT11) y humedad del sustrato mediante conversor analógico-digital con visualización local en pantalla LCD I2C.

*Riego Automático por Umbral:* Activación  de una bomba de agua de 5 V a través de un módulo relevador  únicamente cuando el nivel de sequedad supera el umbral configurado (`> 3000` / ~2.42 V).

* **Bitácora en la Nube:** Envío automático de las mediciones de cada ciclo hacia una hoja de cálculo en la nube  para el seguimiento  del comportamiento del cultivo.

  *Sistema de Alertas en ntfy:*  Notificaciones inmediatas al dispositivo móvil cuando se detecta falta de agua o condiciones críticas de temperatura.
  
* **Ahorro de Energía (Deep Sleep):** El ESP32 entra en modo de suspensión profunda durante 30 minutos entre cada ciclo de medición, despertando periódicamente para tomar datos, ejecutar el riego si es necesario y volver a reposo.

como armarlo 

Para proteger el microcontrolador contra caídas de voltaje y picos de corriente inductiva generados por la bomba de agua, el sistema utiliza **doble alimentación pero aislada cada uno teniendo su propia fuente de poder la bomba un cargador de 5V y la protoboard la fuente de poder.


la fuente de poder en el canal de 3.3V alimentamos al Alimenta al ESP32, sensor DHT11, sensor de humedad de suelo y pantalla LCD

5 V externos):** Fuente independiente dedicada exclusivamente al módulo relevador y a la bomba sumergible.



conectamos el sensor de humedad de suelo en el  `GPIO 35` y conectamos voltaje y tierra en sus canales respectivos alimentados por3.3V

*Sensor DHT11* | `GPIO 5` y conectamos voltaje y tierra en sus canales respectivos alimentados por3.3V
Módulo Relevador (Canal IN2)* | `GPIO 16` y conectamos VCC y GND al canal de 5V 
*Pantalla LCD 16x2 (I2C)* | `GPIO 21` (SDA) / `GPIO 22` (SCL)  |
*LED Indicador de Ciclo* | `GPIO 13` (Resistencia 330 OHMS

se programa el eps 32 con el codigo que se encuentra aquí mismo en los archivos. se programa el Arduino y despíerta del modo deep spleep para volver a repetir el ciclo del deep sleep 

2. Toma las lecturas de temperatura, humedad ambiental y humedad del suelo.

3. Muestra los valores en la pantalla **LCD**.

4. Evalúa el umbral de humedad: si la tierra está seca, activa el *riego* durante el tiempo configurado.
   
5. Se conecta vía **Wi-Fi** y envía los datos a la **bitácora en la nube**.

6. Apaga periféricos de control y vuelve a entrar en *Deep Sleep por 30 minutos*.


![Diagrama del Circuito](green-house-autopilot.png)
<img width="1600" height="1200" alt="image" src="https://github.com/user-attachments/assets/d58d204f-83f4-4f82-a33b-a9a69f9c2f66" />

<img width="1600" height="1200" alt="image" src="https://github.com/user-attachments/assets/eb40c331-d2be-47ee-add2-e7bf927eb313" />

https://docs.google.com/spreadsheets/d/1CdBYV8lDUHNW7MqELdtnotDMu8n3hsPO1YeOI1YMnqg/edit?usp=sharing
