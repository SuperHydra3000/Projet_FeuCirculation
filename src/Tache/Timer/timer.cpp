#include <Arduino.h>
#include <esp_task_wdt.h>
#include "Variable/lumiere.h"
#include "Variable/detection_pieton.h"
#include "Tache/evenement.h"
#include "Tache/reset/reset.h"


void callbackTimer(TimerHandle_t xTimer)
{
    Serial.println("Timer callback executed");
}

