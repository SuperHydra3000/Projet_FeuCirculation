// Auteur :
// Charledmon Tremblay

#ifndef PIETON_COMMUN_H
#define PIETON_COMMUN_H

#include <Arduino.h>
#include <esp_task_wdt.h>
#include "bouton/Button.h"
#include "led/Led.h"
#include "Tache/evenement.h"
#include "Tache/reset/reset.h"

inline void tacheBoutonPieton(Button &bouton, EventBits_t demande, EventBits_t axe, Direction direction) {
  esp_task_wdt_add(NULL);
  bool precedent = false;

  while (true) {
    const bool appuye = bouton.isPressed();
    esp_task_wdt_reset();

    // 1. Détection d'un nouvel appui (front montant)
    if (appuye && !precedent) {
      const EventBits_t etat = xEventGroupGetBits(groupeEvenements);

      // Ne traiter que si cette demande précise n'est pas déjà enregistrée
      if ((etat & demande) == 0) {
        xEventGroupSetBits(groupeEvenements, demande);

        // Ajouter l'axe dans la file uniquement s'il n'y est pas déjà
        if ((etat & axe) == 0) {
          xQueueSend(fileAttente, &direction, 0);
        }
      }

      // Délai anti-rebond pour ignorer les micro-coupures du bouton
      vTaskDelay(pdMS_TO_TICKS(150));
    }
    // 2. Réinitialiser la bascule 74LS279 UNE SEULE FOIS au relâchement du bouton
    else if (!appuye && precedent) {
      digitalWrite(Reset, LOW);
      vTaskDelay(pdMS_TO_TICKS(10));
      digitalWrite(Reset, HIGH);
    }

    precedent = appuye;
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

inline void tacheLumierePieton(EventBits_t demande, Led &lumiere) {
  esp_task_wdt_add(NULL);
  while (true) {
    esp_task_wdt_reset();
    const EventBits_t etat = xEventGroupGetBits(groupeEvenements);
    if ((etat & demande) && (etat & CYCLE_PIETON_ON)) lumiere.on();
    else lumiere.off();
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

#endif
