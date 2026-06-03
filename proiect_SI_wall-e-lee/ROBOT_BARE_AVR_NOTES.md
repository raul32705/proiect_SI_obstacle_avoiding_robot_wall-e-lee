# Robot evita-obstacolul — portare bare AVR

Acest proiect a fost portat din sketch-ul Arduino original la C bare-metal pentru ATmega328P / Arduino Nano, fara bibliotecile `Servo`, `NewPing`, `Wire`, `Adafruit_GFX` sau `Adafruit_SSD1306`.

## Comportament implementat

Logica din `src/main.c` pastreaza acelasi flux functional:

1. Robotul merge inainte cat timp distanta masurata este peste 50 cm.
2. Daca detecteaza un obstacol sub 50 cm:
   - opreste motoarele;
   - incrementeaza contorul de obstacole;
   - roteste servo-ul la stanga si citeste distanta;
   - roteste servo-ul la dreapta si citeste distanta;
   - centreaza servo-ul;
   - alege stanga daca stanga este mai libera si peste 30 cm;
   - alege dreapta daca dreapta este mai libera si peste 30 cm;
   - daca ambele directii sunt blocate, da inapoi si pivoteaza la stanga.
3. OLED-ul afiseaza timpul, numarul de obstacole, distanta, starea motoarelor si starea robotului.

## Pin mapping pastrat din codul Arduino

| Functie | Arduino pin | ATmega328P |
|---|---:|---|
| L298N ENA | D11 | PB3 / OC2A |
| L298N IN1 | D10 | PB2 |
| L298N IN2 | D9 | PB1 |
| L298N IN3 | D8 | PB0 |
| L298N IN4 | D7 | PD7 |
| L298N ENB | D6 | PD6 / OC0A |
| Ultrasonic TRIG | D3 | PD3 |
| Ultrasonic ECHO | D2 | PD2 |
| Servo signal | D5 | PD5 |
| OLED SDA | A4 | PC4 / SDA |
| OLED SCL | A5 | PC5 / SCL |

## Drivere atinse / corectate

- `drivers/motor/`: L298N pe aceiasi pini ca sketch-ul Arduino, cu viteza implicita 200/255.
- `drivers/pwm/`: suport pentru PWM pe D11/OC2A si D6/OC0A.
- `drivers/timer/timer0.*`: Timer0 ruleaza in Fast PWM, pastreaza `Millis()` si permite PWM pe D6.
- `drivers/timer/timer2.c`: Timer2 nu mai forteaza D3/OC2B ca iesire cand este folosit doar D11/OC2A, ca sa nu intre in conflict cu TRIG ultrasonic.
- `drivers/servo/`: semnal servo software pe D5.
- `drivers/ultrasonic/`: trigger D3, echo D2, distanta maxima 400 cm.
- `drivers/oled/`: afisare text SSD1306 prin TWI/I2C.

## Build

```bash
make clean
make BOARD=nano
```

Pentru incarcare, ajusteaza `PORT` si `BAUD` din `Makefile`, apoi:

```bash
make BOARD=nano flash
```

Daca OLED-ul tau este pe adresa `0x3D` in loc de `0x3C`, modifica `DISPLAY_I2C_ADDR` din `drivers/oled/display.h`.
