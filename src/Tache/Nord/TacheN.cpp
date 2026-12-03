#include <Arduino.h>
#include <esp_task_wdt.h>
#include "Variable/lumiere.h"
#include "Variable/detection_pieton.h"
#include "Tache/evenement.h"
#include "Tache/reset/reset.h"

void vTaskNordPieton(void *ptr)
{
  esp_task_wdt_add(NULL);
  bool etatPrecedent = false;
  while (1)
  {
    bool etat = TN.isPressed();
    esp_task_wdt_reset();
    if (etat)
    {
      xEventGroupSetBits(groupeEvenements, NordPieton_ON);
      if (!etatPrecedent)
      {
        Serial.println("TN LOW");
        digitalWrite(Reset, LOW);
        vTaskDelay(pdMS_TO_TICKS(10));
        digitalWrite(Reset, HIGH);
      }
    }
    else
    {
      xEventGroupClearBits(groupeEvenements, NordPieton_ON);
      if (etatPrecedent) Serial.println("TN HIGH (relache)");
      digitalWrite(Reset, LOW);
      vTaskDelay(pdMS_TO_TICKS(10));
      digitalWrite(Reset, HIGH);
    }
    etatPrecedent = etat;
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

void vTaskLumiereNordPieton(void *pvParameters)
{
  esp_task_wdt_add(NULL);
  while (1)
  {
    esp_task_wdt_reset();
    EventBits_t etat = xEventGroupGetBits(groupeEvenements);
    if (etat & NordPieton_ON)
    {
      ledTNF.on();
      //Serial.println("Lumiere HIGH");
    }
    else
    {
      ledTNF.off();
      //Serial.println("Lumiere LOW");
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}
