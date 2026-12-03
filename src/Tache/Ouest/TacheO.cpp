#include <Arduino.h>
#include "led/Led.h"
#include <math.h>
#include <esp_task_wdt.h>
#include "bouton/Button.h"
#include "Variable/lumiere.h"
#include "Variable/detection_pieton.h"
#include "Variable/detection_rue.h"
#include "Tache/evenement.h"
#include "Tache/reset/reset.h"


void vTaskOuestPieton(void *ptr)
{
  esp_task_wdt_add(NULL); 
  bool etatPrecedent = false;
  while(1)
  {
    bool etat = TO.isPressed();
    esp_task_wdt_reset();
    if (etat)
    {
      xEventGroupSetBits(groupeEvenements, OuestPieton_ON);
      if (!etatPrecedent)
      {
        Serial.println("TO LOW");
        digitalWrite(Reset, LOW);
        vTaskDelay(pdMS_TO_TICKS(10));
        digitalWrite(Reset, HIGH);
      }
    }
    else
    {
      xEventGroupClearBits(groupeEvenements, +OuestPieton_ON);
      if (etatPrecedent) Serial.println("TO HIGH (relache)");
      digitalWrite(Reset, LOW);
      vTaskDelay(pdMS_TO_TICKS(10));
      digitalWrite(Reset, HIGH);
    }
    etatPrecedent = etat;
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

void vTaskLumiereOuestPieton( void * pvParameters )
{
    esp_task_wdt_add(NULL); 
    while(1)
    {
      esp_task_wdt_reset();
      EventBits_t etat = xEventGroupGetBits(groupeEvenements);

      if (etat & OuestPieton_ON)
      {
         ledTOF.on();
        //Serial.println("Lumiere HIGH");
      }
      else
      {
        ledTOF.off();
        //Serial.println("Lumiere LOW");
      }
      vTaskDelay(pdMS_TO_TICKS(20));
    }
}