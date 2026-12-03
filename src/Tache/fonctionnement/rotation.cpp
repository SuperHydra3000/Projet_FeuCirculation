#include <Arduino.h>
#include "led/Led.h"
#include "Variable/lumiere.h"
#include "Variable/detection_pieton.h"
#include "Variable/detection_rue.h"
#include <esp_task_wdt.h>
/*
-- Ouest Fleche  OF PA-0 - Ouest Vert OV PA-1- Ouest Jaune OJ PA-2 - Ouest Rouge OR PA-3
-- Est Fleche  EF PC-3 - Est Vert EV PC-2 - Est Jaune EJ PC-1 - Est Rouge ER PC-0
-- Nord Rouge NR PC-4 - Nord Vert NV PC-6 - Nord Jaune NJ PC-5 
-- Sud Rouge SR PC-4- Sud Vert SV PC-6 - Sud Jaune EJ PC-5
*/
void vTaskRotation(void *ptr)
{
    esp_task_wdt_add(NULL);
    ledOV.on(); ledOJ.off(); ledOR.off(); ledOF.off();
    ledEV.on(); ledEJ.off(); ledER.off(); ledEF.off();
    ledNV.off(); ledOJ.off(); ledOR.on();
    ledSV.off(); ledEJ.off(); ledER.on();
    
    while(1)
    {
    esp_task_wdt_reset();
    }
}