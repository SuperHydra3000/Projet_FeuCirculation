#include <Arduino.h>
#include <esp_task_wdt.h>
#include "Variable/lumiere.h"
#include "Variable/detection_rue.h"
#include "Tache/evenement.h"
#include "Tache/reset/reset.h"

void vTaskSudVoiture(void *ptr)
{
  esp_task_wdt_add(NULL);
  bool etatPrecedent = false;

  while (1)
  {
    bool etat = ST.isPressed();
    esp_task_wdt_reset();

    if (etat && !etatPrecedent)
    {
      EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);

      // Évite doublons
      if ((bitsActuels & SudVoiture_ON) == 0)
      {
        Serial.println("ST LOW");
        xEventGroupSetBits(groupeEvenements, SudVoiture_ON);

        Direction demande = DIR_SUD;
        xQueueSend(fileAttenteVoitures, &demande, 0);
      }

      // Reset bascule 74LS279
      digitalWrite(Reset, LOW);
      vTaskDelay(pdMS_TO_TICKS(10));
      digitalWrite(Reset, HIGH);
    }
    
    else if(!etat && etatPrecedent){
      Serial.println("ST HIGH (relache)");
    }

    etatPrecedent = etat;
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

void vTaskLumiereSudVoiture(void *pvParameters)
{
  esp_task_wdt_add(NULL);
  while (1)
  {
    esp_task_wdt_reset();

    // Attendre jusqu'à il n'y a plus de piéton dans la file d'attente
    if (uxQueueMessagesWaiting(fileAttentePietons) > 0)
    {
      vTaskDelay(pdMS_TO_TICKS(100));
      continue;
    }

    // 2. FILE PIÉTONS VIDE : Vérifie si la voiture Sud est la première dans la file des voitures
    if (xQueuePeek(fileAttenteVoitures, &dirEnTete, 0) == pdTRUE && dirEnTete == DIR_SUD)
    {
      // Retirer la demande de la file
      xQueueReceive(fileAttenteVoitures, &dirEnTete, 0);

      ledSR.off();
      ledSV.on();
      Serial.println("Lumiere sud voiture VERTE allumee");
      vTaskDelay(pdMS_TO_TICKS(2000));
      esp_task_wdt_reset();

      ledSV.off();
      ledSJ.on();
      Serial.println("Lumiere sud voiture JAUNE allumee");
      vTaskDelay(pdMS_TO_TICKS(2000));
      esp_task_wdt_reset();

      ledSJ.off();
      ledSR.on();
      Serial.println("Lumiere sud voiture ROUGE allumee");

      // Supprimer le bit d'état de la voiture Sud
      xEventGroupClearBits(groupeEvenements, SudVoiture_ON);
    }   
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}