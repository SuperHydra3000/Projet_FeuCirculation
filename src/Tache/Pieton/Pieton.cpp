#include <Arduino.h>
#include "Pieton.h"
#include <esp_task_wdt.h>
#include "Variable/lumiere.h"
#include "Tache/reset/reset.h"
#include "Tache/evenement.h"

// Structure pour l'interruption
struct ConfigPieton {
  const char* nom;
  uint8_t pinBP;
  Direction dir;
  EventBits_t bitPieton;
};

// Boucle d'interruption ISR des 8 boutons pour les piétons
void isrPieton(void* arg){
  // Récupérer la configuration du bouton qui a déclenché l'interruption
  ConfigPieton* config = (ConfigPieton*)arg;
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;

  EventBits_t bitsActuels = xEventGroupGetBitsFromISR(groupeEvenements);

  // Éviter que la direction de passage piétonnier soit répéter 
  // plusieurs fois dans la file d'attente
  if((bitsActuels & config->bitPieton)==0){
    // Arrêter les feux des voitures
     xEventGroupSetBitsFromISR(groupeEvenements, config->bitPieton, &xHigherPriorityTaskWoken);

    // Ajouter la direction du piéton dans la file prioritaire
    xQueueSendFromISR(fileAttentePietons, &config->dir, &xHigherPriorityTaskWoken);

    if (xHigherPriorityTaskWoken == pdTRUE) {
      portYIELD_FROM_ISR();
  }
}

void vTaskLumierePieton(void *ptr){
  esp_task_wdt_add(NULL);
  Direction dirEnCours;

  while (1) {
    esp_task_wdt_reset();

    // Attendre qu'un piéton appui sur le bouton et le place dans une file
    if(xQueueReceive(fileAttentePietons, &dirEnCours, pdMS_TO_TICKS(500)) == pdTRUE){
      // Sélectionner le bon passage piétionner selon le bouton appuyer
      Led* ledActive = nullptr;
      EventBits_t bitActif = 0;
      const char* nomDirection = "";

      switch (dirEnCours) {
        case DIR_OUEST: ledActive = &ledTOF; bitActif = OuestPieton_ON; break;
        case DIR_EST:   ledActive = &ledTEF; bitActif = EstPieton_ON;   break;
        case DIR_NORD:  ledActive = &ledTNF; bitActif = NordPieton_ON;  break;
        case DIR_SUD:   ledActive = &ledTSF; bitActif = SudPieton_ON;   break;
      }

      // Allumer la LED piéton pendant 2 secondes
      if (ledActive != nullptr) {
        ledActive->on();
        vTaskDelay(pdMS_TO_TICKS(2000));
        ledActive->off();
      }

      // Effacer le bit qui à été précèdamment utiliser 
      // (ceux qui sont dans la file d'attente ne sont pas affecter)
      xEventGroupClearBits(groupeEvenements, bitActif);

      // Réinitialiser la bascule 74LS279
      digitalWrite(Reset, LOW);
      vTaskDelay(pdMS_TO_TICKS(10));
      digitalWrite(Reset, HIGH);
    }
  }
}


// corriger sud_voiture et autre et ça dois être bon!