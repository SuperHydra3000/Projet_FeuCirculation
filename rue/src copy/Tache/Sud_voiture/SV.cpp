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