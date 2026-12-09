// Auteur : 
// Charle-Antoine Leblanc

#include <Arduino.h>
#include <esp_task_wdt.h>
#include "Variable/lumiere.h"
#include "Variable/detection_rue.h"
#include "evenement.h"


// Tâche pour détecter si le bouton est appuyé
void vTaskOuestVoiture(void *ptr)
{
  esp_task_wdt_add(NULL);
  while(1){ 
    esp_task_wdt_reset();
    // Vérifier de l'état du bouton
    if (OT.isPressed()) {
      EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);
      // Éviter les doublons
      if ((bitsActuels & OuestVoiture_ON) == 0) {
        // Changer l'état du bit pour indiquer que le bouton a été appuyé
        xEventGroupSetBits(groupeEvenements, OuestVoiture_ON);

        // Envoyer la demande de direction à la file d'attente
        Direction demande = DIR_OE;
        xQueueSend(fileAttente, &demande, 0);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

// Tâche pour contrôler l'état des lumières selon les conditions
void vTaskLumiereOuestVoiture(void *pvParameters) {
  esp_task_wdt_add(NULL);
  while(1){ 
    esp_task_wdt_reset();
    
    // Attendre le démarrage du cycle Ouest-Est
    EventBits_t bits = xEventGroupWaitBits(groupeEvenements, CYCLE_OE_ON, pdFALSE, pdFALSE, pdMS_TO_TICKS(500));

    // Si le cycle est actuellement actif
    if (bits & CYCLE_OE_ON) {
      // Allumer la lumière de la flèche pour tourner par la gauche
      ledOR.off();
      ledOF.on();
      vTaskDelay(pdMS_TO_TICKS(2000));
      esp_task_wdt_reset();

      // Éteindre la led de l'étape précèdente et allumer la led verte
      ledOF.off();
      ledOV.on();
      vTaskDelay(pdMS_TO_TICKS(2000));
      esp_task_wdt_reset();

      // Éteindre la led de l'étape précèdente et allumer la led jaune
      ledOV.off();
      ledOJ.on();
      vTaskDelay(pdMS_TO_TICKS(2000));
      esp_task_wdt_reset();

      // Éteindre la led de l'étape précèdente et allumer la led rouge
      ledOJ.off();
      ledOR.on();
    }

    // Allumer seulement la lumière rouge dans les autres situations 
    else {
      ledOF.off();
      ledOV.off();
      ledOJ.off();
      ledOR.on();
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}
