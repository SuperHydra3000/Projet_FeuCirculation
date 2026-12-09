// Auteurs : 
// Charledmon Tremblay
// Charle-Antoine Leblanc

#include <Arduino.h>
#include "led/Led.h"
#include <math.h>
#include <esp_task_wdt.h>
#include "bouton/Button.h"
#include "Variable/lumiere.h"
#include "Variable/detection_pieton.h"
#include "Variable/detection_rue.h"
#include "evenement.h"

// Tâche pour détecter si le bouton est appuyé
void vTaskEstPieton(void *ptr) {
  esp_task_wdt_add(NULL); 
  while(1){ 
    esp_task_wdt_reset();
    // Vérifier de l'état du bouton
    if (TE.isPressed()) {
      EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);
      // Éviter les doublons
      if ((bitsActuels & EstPieton_ON) == 0) {
        // Changer l'état du bit pour indiquer que le bouton a été appuyé
        xEventGroupSetBits(groupeEvenements, EstPieton_ON);

        // Envoyer la demande de direction à la file d'attente
        Direction demande = DIR_NS;
        xQueueSend(fileAttente, &demande, 0);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}


// Tâche pour contrôler l'état des lumières selon les conditions
void vTaskLumiereEstPieton( void * pvParameters )
{
    esp_task_wdt_add(NULL); 
    while(1)
    {
      esp_task_wdt_reset();
      // Attendre le démarrage du cycle Ouest-Est
      EventBits_t bits = xEventGroupWaitBits(groupeEvenements, CYCLE_NS_ON, pdFALSE, pdFALSE, pdMS_TO_TICKS(500));

      // Si le cycle est actuellement actif
      if (bits & CYCLE_NS_ON) {
        // Allumer la lumière verte
        while (xEventGroupGetBits(groupeEvenements) & CYCLE_NS_ON) {
          ledTEF.on();
          vTaskDelay(pdMS_TO_TICKS(20));
          esp_task_wdt_reset();
        }

        // Éteindre la lumière verte , puisque c'est la fin du cycle
        ledTEF.off();
      }
      
      // Fermer la lumière verte dans les autres situations 
      else {
        ledTEF.off();
      }
      vTaskDelay(pdMS_TO_TICKS(20));
    }
}