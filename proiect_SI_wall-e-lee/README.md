# Robot autonom evita-obstacolul cu Arduino Nano / ATmega328P

Acest proiect implementează un robot autonom de tip **evita-obstacolul**, construit pe baza unui microcontroller **Arduino Nano / ATmega328P**. Robotul se deplasează înainte, măsoară constant distanța față de obstacole cu un senzor ultrasonic **HC-SR04**, iar atunci când detectează un obstacol în față, se oprește și analizează direcțiile disponibile.

Pentru alegerea direcției, senzorul ultrasonic este montat pe un **servomotor SG90**. Robotul rotește senzorul spre stânga, citește distanța, apoi rotește senzorul spre dreapta și citește din nou distanța. După comparație, robotul alege direcția cu spațiul mai liber și continuă deplasarea.

## Componente folosite

* Arduino Nano
* Shield expansiune Arduino Nano
* Driver motoare L298N cu punte H
* Senzor ultrasonic HC-SR04
* Servomotor SG90
* 2 × Motor DC 3V cu reductor
* Display OLED 0.96", I2C, cu 4 butoane
* 2 × Acumulatori 18650
* Suport acumulatori 18650
* Fire de conexiune
* Șasiu robot / suport mecanic

## Funcționare generală

Robotul are următorul comportament:

1. La pornire:

   * inițializează driverele;
   * centrează servomotorul la 90°;
   * inițializează display-ul OLED;
   * afișează starea `PORNIRE`.

2. În mers normal:

   * robotul citește distanța din față cu senzorul HC-SR04;
   * dacă distanța este mai mare sau egală cu 50 cm, robotul merge înainte;
   * pe OLED apare starea `INAINTE`.

3. La detectarea unui obstacol:

   * dacă distanța este sub 50 cm, robotul consideră că există un obstacol;
   * oprește motoarele;
   * crește contorul de obstacole;
   * afișează starea `ANALIZA`;
   * rotește senzorul spre stânga;
   * citește distanța din stânga;
   * rotește senzorul spre dreapta;
   * citește distanța din dreapta;
   * revine cu senzorul în poziția centrală.

4. Alegerea direcției:

   * dacă partea stângă este mai liberă și distanța este peste 30 cm, robotul virează la stânga;
   * dacă partea dreaptă este mai liberă și distanța este peste 30 cm, robotul virează la dreapta;
   * dacă ambele direcții sunt blocate, robotul dă înapoi și pivotează spre stânga.

5. După evitare:

   * robotul se oprește scurt;
   * revine la bucla principală;
   * continuă să meargă înainte dacă drumul este liber.

## Praguri folosite în algoritm

| Parametru                |   Valoare | Descriere                                                         |
| ------------------------ | --------: | ----------------------------------------------------------------- |
| Distanță maximă senzor   |    400 cm | Valoare folosită pentru drum liber sau citire invalidă            |
| Prag obstacol față       |     50 cm | Sub această distanță robotul intră în modul de evitare            |
| Distanță minimă laterală |     30 cm | Direcția laterală este acceptată doar dacă are peste 30 cm liberi |
| Poziție servo centru     |       90° | Poziția normală de mers înainte                                   |
| Poziție scanare stânga   |      170° | Senzor orientat spre stânga                                       |
| Poziție scanare dreapta  |       10° | Senzor orientat spre dreapta                                      |
| Viteză motoare           | 200 / 255 | Valoare PWM pentru deplasare                                      |

## Pin-out

### Driver motoare L298N

| Funcție L298N | Pin Arduino Nano | Pin ATmega328P | Descriere              |
| ------------- | ---------------: | -------------- | ---------------------- |
| ENA           |              D11 | PB3 / OC2A     | PWM motor stânga       |
| IN1           |              D10 | PB2            | Direcție motor stânga  |
| IN2           |               D9 | PB1            | Direcție motor stânga  |
| IN3           |               D8 | PB0            | Direcție motor dreapta |
| IN4           |               D7 | PD7            | Direcție motor dreapta |
| ENB           |               D6 | PD6 / OC0A     | PWM motor dreapta      |

### Senzor ultrasonic HC-SR04

| Funcție HC-SR04 | Pin Arduino Nano | Pin ATmega328P | Descriere                                    |
| --------------- | ---------------: | -------------- | -------------------------------------------- |
| TRIG            |               D3 | PD3            | Semnal de declanșare măsurare                |
| ECHO            |               D2 | PD2            | Semnal de răspuns pentru măsurarea distanței |
| VCC             |               5V | -              | Alimentare senzor                            |
| GND             |              GND | -              | Masă comună                                  |

### Servomotor SG90

| Funcție Servo |     Pin Arduino Nano | Pin ATmega328P | Descriere             |
| ------------- | -------------------: | -------------- | --------------------- |
| Semnal        |                   D5 | PD5            | Control poziție servo |
| VCC           | 5V extern recomandat | -              | Alimentare servo      |
| GND           |            GND comun | -              | Masă comună           |

### Display OLED 0.96" I2C

| Funcție OLED |                 Pin Arduino Nano | Pin ATmega328P | Descriere          |
| ------------ | -------------------------------: | -------------- | ------------------ |
| SDA          |                               A4 | PC4 / SDA      | Linie date I2C     |
| SCL          |                               A5 | PC5 / SCL      | Linie ceas I2C     |
| VCC          | 5V sau 3.3V, în funcție de modul | -              | Alimentare display |
| GND          |                              GND | -              | Masă comună        |

Display-ul OLED folosește comunicare I2C. Adresa implicită folosită în proiect este `0x3C`. Dacă modulul OLED folosește adresa `0x3D`, aceasta trebuie modificată în driverul display-ului.

Cele 4 butoane de pe modulul OLED/shield există fizic, dar în versiunea actuală a proiectului nu sunt folosite în cod.

## Alimentare

Robotul este alimentat cu 2 acumulatori 18650 montați într-un suport dedicat. Aceștia oferă aproximativ:

* 7.4V nominal, dacă sunt legați în serie;
* 8.4V maxim, atunci când sunt complet încărcați.

Motoarele DC sunt alimentate prin driverul L298N. Arduino Nano, senzorul ultrasonic, servomotorul și OLED-ul trebuie să aibă masă comună cu driverul L298N.

Este recomandat ca servomotorul SG90 să fie alimentat dintr-o sursă de 5V stabilă, nu direct din pinul de 5V al Arduino Nano, deoarece servo-ul poate consuma curent mai mare în timpul mișcării.

## Informații afișate pe OLED

Display-ul OLED afișează date de telemetrie despre starea robotului:

* timpul de funcționare;
* numărul de obstacole detectate;
* distanța măsurată;
* starea motorului stâng;
* starea motorului drept;
* starea generală a robotului.

Stările principale afișate sunt:

| Stare       | Semnificație                                       |
| ----------- | -------------------------------------------------- |
| `PORNIRE`   | Robotul a pornit și se inițializează               |
| `INAINTE`   | Robotul merge înainte                              |
| `ANALIZA`   | Robotul a detectat obstacol și scanează direcțiile |
| `ALEG: STG` | Robotul a ales viraj la stânga                     |
| `ALEG: DR`  | Robotul a ales viraj la dreapta                    |
| `FUNDATURA` | Ambele direcții sunt blocate, robotul dă înapoi    |

---

# Mișcarea robotului

Robotul folosește două motoare DC controlate prin driverul L298N.

# Mers înainte

Ambele motoare se rotesc înainte.

# Mers înapoi

Ambele motoare se rotesc înapoi.

# Viraj stânga

Motorul stâng merge înapoi, iar motorul drept merge înainte. Astfel robotul pivotează spre stânga.

# Viraj dreapta

Motorul stâng merge înainte, iar motorul drept merge înapoi. Astfel robotul pivotează spre dreapta.

# Oprire

Ambele motoare sunt oprite, iar semnalele PWM sunt setate la 0.

# Structura software

Proiectul este organizat pe drivere, fiecare periferic având o responsabilitate separată.

| Folder / fișier       | Rol                                                |
| --------------------- | -------------------------------------------------- |
| `src/main.c`          | Logica principală a robotului                      |
| `drivers/motor/`      | Controlul driverului L298N și al motoarelor        |
| `drivers/pwm/`        | Generarea semnalelor PWM pentru viteza motoarelor  |
| `drivers/servo/`      | Controlul servomotorului SG90                      |
| `drivers/ultrasonic/` | Citirea distanței cu HC-SR04                       |
| `drivers/oled/`       | Afișarea informațiilor pe OLED SSD1306             |
| `drivers/twi/`        | Comunicație I2C/TWI                                |
| `drivers/timer/`      | Temporizări, PWM și funcție de tip millis          |
| `bsp/`                | Configurări pentru placa Arduino Nano / ATmega328P |