#include "bsp/bsp.h"
#include "drivers/timer/timer0.h"
#include "drivers/oled/display.h"
#include "drivers/motor/motor.h"
#include "drivers/servo/servo.h"
#include "drivers/ultrasonic/ultrasonic.h"
#include <stdint.h>
#include <util/delay.h>

#define SENSOR_MAX_CM          400U
#define OBSTACLE_THRESHOLD_CM   50U
#define SIDE_CLEAR_MIN_CM       30U

static uint16_t distanta = 0;
static uint16_t contorObstacole = 0;
static const char *stareMotorStang = "STOP";
static const char *stareMotorDrept = "STOP";

static uint16_t normalize_distance(uint16_t distance_cm) {
    if (distance_cm == 0 || distance_cm > SENSOR_MAX_CM) {
        return SENSOR_MAX_CM;
    }
    return distance_cm;
}

static uint16_t citeste_distanta_cm(void) {
    return normalize_distance(Ultrasonic_GetDistanceCM());
}

static void print_distanta(uint16_t distance_cm) {
    if (distance_cm >= SENSOR_MAX_CM) {
        Display_PrintString("LIBER");
    } else {
        Display_PrintInt((int)distance_cm);
        Display_PrintString(" cm");
    }
}

static void schimbaStare(const char *nouaStare, uint16_t dist) {
    uint32_t timpCurent = Millis() / 1000UL;

    Display_Clear();

    Display_SetCursor(0, 0);
    Display_PrintString("T:");
    Display_PrintUInt32(timpCurent);
    Display_SetCursor(72, 0);
    Display_PrintString("Obst:");
    Display_PrintInt((int)contorObstacole);

    Display_SetCursor(0, 1);
    Display_PrintString("---------------------");

    Display_SetCursor(0, 2);
    Display_PrintString("Dist: ");
    print_distanta(dist);

    Display_SetCursor(0, 3);
    Display_PrintString("Prag:50cm Min:30cm");

    Display_SetCursor(0, 4);
    Display_PrintString("M.Stg:");
    Display_PrintString(stareMotorStang);
    Display_SetCursor(68, 4);
    Display_PrintString("M.Dr:");
    Display_PrintString(stareMotorDrept);

    Display_SetCursor(0, 5);
    Display_PrintString("---------------------");

    Display_SetCursor(0, 6);
    Display_PrintString(nouaStare);
}

static void opreste(void) {
    stareMotorStang = "STOP";
    stareMotorDrept = "STOP";
    Motor_Stop();
}

static void inainte(void) {
    stareMotorStang = "FATA";
    stareMotorDrept = "FATA";
    Motor_Forward();
}

static void inapoi(void) {
    stareMotorStang = "SPATE";
    stareMotorDrept = "SPATE";
    Motor_Backward();
}

static void dreapta(void) {
    stareMotorStang = "FATA";
    stareMotorDrept = "SPATE";
    Motor_Right();
}

static void stanga(void) {
    stareMotorStang = "SPATE";
    stareMotorDrept = "FATA";
    Motor_Left();
}

int main(void) {
    Timer0_Init();
    Motor_Init();
    Ultrasonic_Init();
    Servo_Init();
    Display_Init();

    Servo_Write(90, 500);
    schimbaStare("PORNIRE", 0);
    _delay_ms(2000);

    while (1) {
        distanta = citeste_distanta_cm();

        if (distanta < OBSTACLE_THRESHOLD_CM) {
            uint16_t distStanga;
            uint16_t distDreapta;

            contorObstacole++;
            opreste();
            schimbaStare("ANALIZA", distanta);

            Servo_Write(170, 600);
            distStanga = citeste_distanta_cm();

            Servo_Write(10, 600);
            distDreapta = citeste_distanta_cm();

            Servo_Write(90, 500);

            if ((distStanga > distDreapta) && (distStanga > SIDE_CLEAR_MIN_CM)) {
                stanga();
                schimbaStare("ALEG: STG", distStanga);
                _delay_ms(800);
            } else if ((distDreapta > distStanga) && (distDreapta > SIDE_CLEAR_MIN_CM)) {
                dreapta();
                schimbaStare("ALEG: DR", distDreapta);
                _delay_ms(800);
            } else {
                inapoi();
                schimbaStare("FUNDATURA", distanta);
                _delay_ms(800);
                stanga();
                _delay_ms(800);
            }

            opreste();
        } else {
            inainte();
            schimbaStare("INAINTE", distanta);
        }
    }
}
