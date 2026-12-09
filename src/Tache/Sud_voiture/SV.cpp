// Auteur : 
// Charle-Antoine Leblanc

#include <Arduino.h>
#include <esp_task_wdt.h>
#include "Variable/lumiere.h"
#include "Variable/detection_rue.h"
#include "evenement.h"

// Tâche pour détecter si le bouton est appuyé
void vTaskSudVoiture(void *ptr) {
  esp_task_wdt_add(NULL);
  while(1){ 
    esp_task_wdt_reset();
    // Vérifier de l'état du bouton
    if (ST.isPressed()) {
      EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);
      // Éviter les doublons
      if ((bitsActuels & SudVoiture_ON) == 0) {
        // Changer l'état du bit pour indiquer que le bouton a été appuyé
        xEventGroupSetBits(groupeEvenements, SudVoiture_ON);

        // Envoyer la demande de direction à la file d'attente
        Direction demande = DIR_NS;
        xQueueSend(fileAttente, &demande, 0);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}