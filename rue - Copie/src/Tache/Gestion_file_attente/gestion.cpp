// Auteur : 
// Charle-Antoine Leblanc

#include <Arduino.h>
#include <esp_task_wdt.h>
#include "Tache/evenement.h"

static void servirDemandesPieton(EventBits_t demandes) {
  const EventBits_t presentes = xEventGroupGetBits(groupeEvenements) & demandes;
  if (presentes == 0) return;

  // Laisse les tâches des feux voiture appliquer le rouge avant le passage piéton.
  vTaskDelay(pdMS_TO_TICKS(100));
  esp_task_wdt_reset();
  xEventGroupSetBits(groupeEvenements, CYCLE_PIETON_ON);
  vTaskDelay(pdMS_TO_TICKS(4000));
  esp_task_wdt_reset();
  xEventGroupClearBits(groupeEvenements, CYCLE_PIETON_ON | demandes);
}

void vTaskGestion(void *ptr) {
  (void)ptr;
  esp_task_wdt_add(NULL);
  Direction direction;

  while (true) {
    esp_task_wdt_reset();
    if (xQueueReceive(fileAttente, &direction, pdMS_TO_TICKS(500)) != pdTRUE) continue;

    if (direction == DIR_NS) {
      xEventGroupSetBits(groupeEvenements, CYCLE_NS_ON);
      vTaskDelay(pdMS_TO_TICKS(4100));
      esp_task_wdt_reset();
      xEventGroupClearBits(groupeEvenements, CYCLE_NS_ON);
      servirDemandesPieton(NordPieton_ON | SudPieton_ON);
      xEventGroupClearBits(groupeEvenements, groupe_Nord_Sud);
    } else if (direction == DIR_OE) {
      xEventGroupSetBits(groupeEvenements, CYCLE_OE_ON | VIRAGE_ON);
      vTaskDelay(pdMS_TO_TICKS(2000)); // phase des flèches
      xEventGroupClearBits(groupeEvenements, VIRAGE_ON);
      vTaskDelay(pdMS_TO_TICKS(4100)); // vert puis jaune
      esp_task_wdt_reset();
      xEventGroupClearBits(groupeEvenements, CYCLE_OE_ON);
      servirDemandesPieton(OuestPieton_ON | EstPieton_ON);
      xEventGroupClearBits(groupeEvenements, groupe_Ouest_Est);
    }
  }
}