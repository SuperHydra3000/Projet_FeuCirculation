// Auteur : 
// Charle-Antoine Leblanc

#include <Arduino.h>
#include <esp_task_wdt.h>
#include "Variable/lumiere.h"
#include "Variable/detection_rue.h"
#include "Tache/evenement.h"
#include "Tache/reset/reset.h"
#include "Tache/Gestion_file_attente/gestion.h"

// Tâche pour détecter si le bouton est appuyé
void vTaskEstVoiture(void *ptr)
{
  esp_task_wdt_add(NULL);
  bool etatPrecedent = false;

  while (1)
  {
    bool etat = ET.isPressed();
    esp_task_wdt_reset();

    if (etat && !etatPrecedent)
    {
      EventBits_t bitsActuels = xEventGroupGetBits(groupeEvenements);

      // Envoyer DIR_OE dans la file d'attente si elle n'est pas déjà présente
      if ((bitsActuels & groupe_Ouest_Est) == 0)
      {
        Direction demande = obtenirDirection(EstVoiture_ON);
        xQueueSend(fileAttente, &demande, 0);
      }

      // Lever le bit individuel du passage
      xEventGroupSetBits(groupeEvenements, EstVoiture_ON);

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
