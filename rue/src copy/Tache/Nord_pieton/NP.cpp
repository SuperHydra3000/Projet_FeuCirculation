// Auteurs : 
// Charledmon Tremblay
// Charle-Antoine Leblanc

#include <Arduino.h>
#include <esp_task_wdt.h>
#include "Variable/lumiere.h"
#include "Variable/detection_pieton.h"
#include "evenement.h"
#include "reset/reset.h"
#include "Gestion_file_attente/gestion.h"

// Tâche pour détecter si le bouton est appuyé
void vTaskNordPieton(void *ptr)
{
  esp_task_wdt_add(NULL); 
  bool etatPrecedent = false;
  while(1)
  {
    bool etat = TN.isPressed();
    esp_task_wdt_reset();

    if (etat && !etatPrecedent) {
      EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);

      // Envoyer DIR_NS dans la file d'attente si elle n'est pas déjà présent
      if ((bitsActuels & groupe_Nord_Sud) == 0){
        Direction demande = obtenirDirection(NordPieton_ON);
        xQueueSend(fileAttente, &demande, 0);
      }

      // Lever le bit individuel du passage
      xEventGroupSetBits(groupeEvenements, NordPieton_ON);

      // RESET du 74LS279
      digitalWrite(Reset, LOW);
      vTaskDelay(pdMS_TO_TICKS(10));
      digitalWrite(Reset, HIGH);
    }

    etatPrecedent = etat;
    vTaskDelay(pdMS_TO_TICKS(20));
}

// Tâche pour contrôler l'état des lumières selon les conditions
void vTaskLumiereNordPieton( void * pvParameters )
{
    esp_task_wdt_add(NULL); 
    while(1)
    {
      esp_task_wdt_reset();
      EventBits_t bits = xEventGroupGetBits(groupeEvenements);

      // Attendre le démarrage du cycle Nord-Sud
      EventBits_t bits = xEventGroupWaitBits(groupeEvenements, CYCLE_NS_ON, pdFALSE, pdFALSE, pdMS_TO_TICKS(500));

      // Si le cycle est actuellement actif
      if (bits & CYCLE_NS_ON) {
        // Allumer la lumière verte
        while (xEventGroupGetBits(groupEvenements) & CYCLE_NS_ON) {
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