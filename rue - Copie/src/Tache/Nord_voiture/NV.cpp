// Auteur : 
// Charle-Antoine Leblanc

#include <Arduino.h>
#include <esp_task_wdt.h>
#include "Variable/lumiere.h"
#include "Variable/detection_rue.h"
#include "evenement.h"

// Tâche pour détecter si le bouton est appuyé
void vTaskNordVoiture(void *ptr) {
  esp_task_wdt_add(NULL);
  while(1){ 
    esp_task_wdt_reset();
    // Vérifier de l'état du bouton
    if (NT.isPressed()) {
      EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);
      // Éviter les doublons
      if ((bitsActuels & NordVoiture_ON) == 0) {
        // Changer l'état du bit pour indiquer que le bouton a été appuyé
        xEventGroupSetBits(groupeEvenements, NordVoiture_ON);

        // Envoyer la demande de direction à la file d'attente
        Direction demande = DIR_NS;
        xQueueSend(fileAttente, &demande, 0);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

// Tâche pour contrôler l'état des lumières selon les conditions
void vTaskLumiereNordVoiture(void *pvParameters) {
  esp_task_wdt_add(NULL);
  while (1)
  { 
    esp_task_wdt_reset();
    
    // Attendre le démarrage du cycle Nord-Sud
    EventBits_t bits = xEventGroupWaitBits(groupeEvenements, CYCLE_NS_ON, pdFALSE, pdFALSE, pdMS_TO_TICKS(500));

    // Si le cycle est actuellement actif
    if (bits & CYCLE_NS_ON) {

      // Éteindre la led rouge et allumer la led verte
      ledNR.off();
      ledNV.on();
      vTaskDelay(pdMS_TO_TICKS(2000));
      esp_task_wdt_reset();

      // Éteindre la led de l'étape précèdente et allumer la led jaune
      ledNV.off();
      ledNJ.on();
      vTaskDelay(pdMS_TO_TICKS(2000));
      esp_task_wdt_reset();

      // Éteindre la led de l'étape précèdente et allumer la led rouge
      ledNJ.off();
      ledNR.on();
    }

    // Allumer seulement la lumière rouge dans les autres situations 
    else {
      ledNV.off();
      ledNJ.off();
      ledNR.on();
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}
