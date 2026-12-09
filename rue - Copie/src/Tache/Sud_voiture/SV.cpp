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
  // Vérifier de l'état du bouton
  if (ST.isPressed()) {
    EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);
    // Éviter les doublons
    if ((bitsActuels & SudVoiture_ON) == 0) {
        xEventGroupSetBits(groupeEvenements, SudVoiture_ON);
        Direction demande = DIR_NS;
        BaseType_t resultat = xQueueSend(fileAttente, &demande, 0);
    }
  }
  vTaskDelay(pdMS_TO_TICKS(20));
}