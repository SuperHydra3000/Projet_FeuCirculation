// Auteurs : 
// Charledmon Tremblay
// Charle-Antoine Leblanc

#include <Arduino.h>
#include <esp_task_wdt.h>
#include "Variable/lumiere.h"
#include "Variable/detection_pieton.h"
#include "evenement.h"


void vTaskSudPieton(void *ptr)
{
  esp_task_wdt_add(NULL);
  bool etatPrecedent = TS.isPressed();
  while(1){
    // Vérifier de l'état du bouton
    if (TS.isPressed()) {
      EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);
      // Éviter les doublons
      if ((bitsActuels & SudPieton_ON) == 0) {
        xEventGroupSetBits(groupeEvenements, SudPieton_ON);
        Direction demande = DIR_OE;
        BaseType_t resultat = xQueueSend(fileAttente, &demande, 0);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

void vTaskLumiereSudPieton(void *pvParameters)
{
  esp_task_wdt_add(NULL);
  while(1){
    esp_task_wdt_reset();

    EventBits_t bits = xEventGroupWaitBits(
        groupeEvenements, CYCLE_OE_ON, pdFALSE, pdFALSE, pdMS_TO_TICKS(500));

    // Si le cycle est actuellement actif
    if (bits & CYCLE_OE_ON) {
      // Empêcher la lumière verte d'ouvrir lorsque les véhicules tourne sur le point de passage du pieton
      while (xEventGroupGetBits(groupeEvenements) & VIRAGE_ON) {
        ledTNF.off();
        vTaskDelay(pdMS_TO_TICKS(20));
        esp_task_wdt_reset();
      }

      // Allumer la lumière verte après la dernière étape 
      while (xEventGroupGetBits(groupeEvenements) & CYCLE_OE_ON) {
        ledTNF.on();
        vTaskDelay(pdMS_TO_TICKS(20));
        esp_task_wdt_reset();
      }
      // Éteindre la lumière verte, puisque c'est la fin du cycle
      ledTNF.off();
    }
    // Fermer la lumière verte dans les autres situations 
    else {
      ledTNF.off();
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}