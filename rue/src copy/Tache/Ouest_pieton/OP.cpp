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
#include "reset/reset.h"
#include "Gestion_file_attente/gestion.h"


// Tâche pour détecter si le bouton est appuyé
void vTaskOuestPieton(void *ptr)
{
  esp_task_wdt_add(NULL); 
  bool etatPrecedent = false;
  while(1)
  {
    bool etat = TO.isPressed();
    esp_task_wdt_reset();

    if (etat && !etatPrecedent) {
      EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);

      // Envoyer DIR_OE dans la file d'attente si elle n'est pas déjà présent
      if ((bitsActuels & groupe_Ouest_Est) == 0){
        Direction demande = obtenirDirection(OuestPieton_ON);
        xQueueSend(fileAttente, &demande, 0);
      }

      // Lever le bit individuel du passage
      xEventGroupSetBits(groupeEvenements, OuestPieton_ON);

      // RESET du 74LS279
      digitalWrite(Reset, LOW);
      vTaskDelay(pdMS_TO_TICKS(10));
      digitalWrite(Reset, HIGH);
    }

    etatPrecedent = etat;
    vTaskDelay(pdMS_TO_TICKS(20));
}

// Tâche pour contrôler l'état des lumières selon les conditions 
void vTaskLumiereOuestPieton( void * pvParameters )
{
    esp_task_wdt_add(NULL); 
    while(1)
    {
      esp_task_wdt_reset();
      EventBits_t bits = xEventGroupGetBits(groupeEvenements);

      // Attendre le démarrage du cycle Ouest-Est
      EventBits_t bits = xEventGroupWaitBits(groupeEvenements, CYCLE_OE_ON, pdFALSE, pdFALSE, pdMS_TO_TICKS(500));

      // Si le cycle est actuellement actif
      if (bits & CYCLE_OE_ON) {
        // Empêcher la lumière verte d'ouvrir lorsque les véhicules tourne sur le point de passage du pieton
        while (xEventGroupGetBits(groupeEvenements) & VIRAGE_ON) {
          ledTOF.off();
          vTaskDelay(pdMS_TO_TICKS(20));
          esp_task_wdt_reset();
        }

        // Allumer la lumière verte après la dernière étape 
        while (xEventGroupGetBits(groupEvenements) & CYCLE_OE_ON) {
          ledTOF.on();
          vTaskDelay(pdMS_TO_TICKS(20));
          esp_task_wdt_reset();
        }

        // Éteindre la lumière verte , puisque c'est la fin du cycle
        ledTOF.off();
      }
      
      // Fermer la lumière verte dans les autres situations 
      else {
        ledTOF.off();
      }
      vTaskDelay(pdMS_TO_TICKS(20));
    }
}