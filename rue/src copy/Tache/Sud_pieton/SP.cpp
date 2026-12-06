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


void vTaskSudPieton(void *ptr)
{
  esp_task_wdt_add(NULL);
  bool etatPrecedent = false;
  while (1)
  {
    bool etat = TS.isPressed();
    esp_task_wdt_reset();
    if (etat && !etatPrecedent)
    {
      EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);

      // Éviter les doublons dans la file d'attente
      if ((bitsActuels & SudPieton_ON) == 0)
      {
        Serial.println("TS LOW");
        xEventGroupSetBits(groupeEvenements, SudPieton_ON);

        Direction demande = DIR_NS;
        xQueueSend(fileAttente, &demande, 0);
      }

      // Reset bascule 74LS279
      digitalWrite(Reset, LOW);
      vTaskDelay(pdMS_TO_TICKS(10));
      digitalWrite(Reset, HIGH);
    }
    
    else if(!etat && etatPrecedent){
      Serial.println("TS HIGH (relache)");
    }

    etatPrecedent = etat;
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

void vTaskLumiereSudPieton(void *pvParameters)
{
  esp_task_wdt_add(NULL);
  Direction dirEnTete;
  while (1)
  {
    esp_task_wdt_reset();

    
    // Vérifier si la voiture Sud est la première dans la file
    if (xQueuePeek(fileAttente, &dirEnTete, 0) == pdTRUE && dirEnTete == DIR_NS)
    {
      // Retirer la demande de la file
      xQueueReceive(fileAttente, &dirEnTete, 0);
      ledSR.off();
      ledSV.on();
      vTaskDelay(pdMS_TO_TICKS(2000));

      ledSJ.off();
      ledSR.on();

      // Supprimer le bit d'état de la voiture Sud
      xEventGroupClearBits(groupeEvenements, SudVoiture_ON);
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}
    esp_task_wdt_reset();
    EventBits_t etat = xEventGroupGetBits(groupeEvenements);
    if (etat & SudPieton_ON)
    {
      ledTSF.on();
      //Serial.println("Lumiere HIGH");
    }
    else
    {
      ledTSF.off();
      //Serial.println("Lumiere LOW");
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

// Tâche pour détecter si le bouton est appuyé
void vTaskSudPieton(void *ptr)
{
  esp_task_wdt_add(NULL); 
  bool etatPrecedent = false;
  while(1)
  {
    bool etat = TS.isPressed();
    esp_task_wdt_reset();

    if (etat && !etatPrecedent) {
      EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);

      // Envoyer DIR_NS dans la file d'attente si elle n'est pas déjà présent
      if ((bitsActuels & groupe_Nord_Sud) == 0){
        Direction demande = obtenirDirection(SudPieton_ON);
        xQueueSend(fileAttente, &demande, 0);
      }

      // Lever le bit individuel du passage
      xEventGroupSetBits(groupeEvenements, SudPieton_ON);

      // RESET du 74LS279
      digitalWrite(Reset, LOW);
      vTaskDelay(pdMS_TO_TICKS(10));
      digitalWrite(Reset, HIGH);
    }

    etatPrecedent = etat;
    vTaskDelay(pdMS_TO_TICKS(20));
}

// Tâche pour contrôler l'état des lumières selon les conditions
void vTaskLumiereSudPieton( void * pvParameters )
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