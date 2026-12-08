// Auteur : 
// Charle-Antoine Leblanc

#include <Arduino.h>
#include <esp_task_wdt.h>
#include "Variable/lumiere.h"
#include "Variable/detection_rue.h"
#include "evenement.h"
#include "reset/reset.h"
#include "Gestion_file_attente/gestion.h"

// Tâche pour détecter si le bouton est appuyé
void vTaskSudVoiture(void *ptr) {
  esp_task_wdt_add(NULL);
  bool etatPrecedent = false;

  while (1)
  {
    bool etat = ST.isPressed();
    esp_task_wdt_reset();

    if (etat && !etatPrecedent)
    {
      EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);

      // Envoyer DIR_NS dans la file d'attente si elle n'est pas déjà présente
      if ((bitsActuels & groupe_Nord_Sud) == 0)
      {
        Direction demande = obtenirDirection(SudVoiture_ON);
        xQueueSend(fileAttente, &demande, 0);
      }

      // Lever le bit individuel du passage
      xEventGroupSetBits(groupeEvenements, SudVoiture_ON);

      // Reset bascule 74LS279
      digitalWrite(Reset, LOW);
      vTaskDelay(pdMS_TO_TICKS(10));
      digitalWrite(Reset, HIGH);
    }

    etatPrecedent = etat;
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

// Tâche pour contrôler l'état des lumières selon les conditions
// Cette tâche est inutils mais, je le laisse pour le moment au cas ou on voudrait l'utiliser pour le wifi
void vTaskLumiereSudVoiture(void *pvParameters) {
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