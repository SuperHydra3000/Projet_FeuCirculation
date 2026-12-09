// Auteurs : 
// Charledmon Tremblay
// Charle-Antoine Leblanc

#include <Arduino.h>
#include <esp_task_wdt.h>
#include "Variable/lumiere.h"
#include "Variable/detection_pieton.h"
#include "evenement.h"

// Tâche pour détecter si le bouton est appuyé
void vTaskSudPieton(void *ptr){
  esp_task_wdt_add(NULL);
  while(1){
    esp_task_wdt_reset();
    // Vérifier de l'état du bouton
    if (TS.isPressed()) {
      EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);
      // Éviter les doublons
      if ((bitsActuels & SudPieton_ON) == 0) {
        // Changer l'état du bit pour indiquer que le bouton a été appuyé
        xEventGroupSetBits(groupeEvenements, SudPieton_ON);

        // Envoyer la demande de direction à la file d'attente
        Direction demande = DIR_OE;
        xQueueSend(fileAttente, &demande, 0);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

// Tâche pour contrôler l'état des lumières selon les conditions
void vTaskLumiereSudPieton(void *pvParameters){
  esp_task_wdt_add(NULL);
  while (1)
  {
    esp_task_wdt_reset();
    // Attendre le démarrage du cycle Nord-Sud
    EventBits_t bits = xEventGroupWaitBits(groupeEvenements, CYCLE_OE_ON, pdFALSE, pdFALSE, pdMS_TO_TICKS(500));

    // Si le cycle est actuellement actif
    if (bits & CYCLE_OE_ON) {
      // Empêcher la lumière verte d'ouvrir lorsque les véhicules tourne sur le point de passage du pieton
      while (xEventGroupGetBits(groupeEvenements) & VIRAGE_ON) {
        ledTSF.off();
        vTaskDelay(pdMS_TO_TICKS(20));
        esp_task_wdt_reset();
      }

      // Allumer la lumière verte après la dernière étape 
      while (xEventGroupGetBits(groupeEvenements) & CYCLE_OE_ON) {
        ledTSF.on();
        vTaskDelay(pdMS_TO_TICKS(20));
        esp_task_wdt_reset();
      }
      // Éteindre la lumière verte, puisque c'est la fin du cycle
      ledTSF.off();
    }
      
    // Fermer la lumière verte dans les autres situations 
    else {
      ledTSF.off();
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}
