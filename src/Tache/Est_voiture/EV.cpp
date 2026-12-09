// Auteur : 
// Charle-Antoine Leblanc

#include <Arduino.h>
#include <esp_task_wdt.h>
#include "Variable/lumiere.h"
#include "Variable/detection_rue.h"
#include "evenement.h"

// Tâche pour détecter si le bouton est appuyé
void vTaskEstVoiture(void *ptr)
{
  esp_task_wdt_add(NULL);
  while(1){ 
    esp_task_wdt_reset();
    // Vérifier de l'état du bouton
    if (ET.isPressed()) {
      EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);
      // Éviter les doublons
      if ((bitsActuels & EstVoiture_ON) == 0) {
        // Changer l'état du bit pour indiquer que le bouton a été appuyé
        xEventGroupSetBits(groupeEvenements, EstVoiture_ON);

        // Envoyer la demande de direction à la file d'attente
        Direction demande = DIR_OE;
        xQueueSend(fileAttente, &demande, 0);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

// Tâche pour contrôler l'état des lumières selon les conditions
void vTaskLumiereEstVoiture(void *pvParameters) {
  esp_task_wdt_add(NULL);
  while (1)
  { 
    esp_task_wdt_reset();
    
    // Attendre le démarrage du cycle Ouest-Est
    EventBits_t bits = xEventGroupWaitBits(groupeEvenements, CYCLE_OE_ON, pdFALSE, pdFALSE, pdMS_TO_TICKS(500));

    // Si le cycle est actuellement actif
    if (bits & CYCLE_OE_ON) {
      // Allumer la lumière de la flèche
      ledER.off();
      ledEF.on();
      vTaskDelay(pdMS_TO_TICKS(2000));
      esp_task_wdt_reset();

      // Éteindre la led de l'étape précèdente et allumer la led verte
      ledEF.off();
      ledEV.on();
      vTaskDelay(pdMS_TO_TICKS(2000));
      esp_task_wdt_reset();

      // Éteindre la led de l'étape précèdente et allumer la led jaune
      ledEV.off();
      ledEJ.on();
      vTaskDelay(pdMS_TO_TICKS(2000));
      esp_task_wdt_reset();

      // Éteindre la led de l'étape précèdente et allumer la led rouge
      ledEJ.off();
      ledER.on();
    }

    // Allumer seulement la lumière rouge dans les autres situations 
    else {
      ledEF.off();
      ledEV.off();
      ledEJ.off();
      ledER.on();
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}
