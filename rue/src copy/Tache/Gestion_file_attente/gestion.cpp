// Auteur : 
// Charle-Antoine Leblanc

#include <Arduino.h>
#include <esp_task_wdt.h>
#include "evenement.h"

// Active un cycle selon un bouton qui est appuyer dans un ensemble qui en séparer en Nord-Sud et Ouest-Est
void vTaskGestion(void *ptr){
    esp_task_wdt_add(NULL);
    Direction dirEnCours;
    
    while (1)
    {
      esp_task_wdt_reset();
      // Attend la prochaine direction dans la file
      if(xQueueReceive(fileAttente, &dirEnCours, pdMS_TO_TICKS(500)) == pdTRUE){
        // Si la direction choisie est le Nord ou le Sud (ou les 2)
        if(dirEnCours == DIR_NS){
          // Démarrer le cycle
          xEventGroupSetBits(groupeEvenements, CYCLE_NS_ON);

          // Attendre la fin du cycle (2s vert + 2s jaune + 100ms pour une marge d'erreur)
          vTaskDelay(pdMS_TO_TICKS(4100));
          esp_task_wdt_reset();

          // Supprimer les demandes Nord-Sud
          xEventGroupClearBits(groupeEvenements, CYCLE_NS_ON | groupe_Nord_Sud);
        }
        // Sinon la direction choisie est le Ouest ou le Est (ou les 2)
        else if (dirEnCours == DIR_OE) {
          // Empêcher les LED des piétons Ouest et Est de passez au vers pendant que les flèches Ouest-Est sont actifs
          if (bits & (OuestPieton_ON | EstPieton_ON | OuestVoiture_ON | EstVoiture_ON)){
            xEventGroupSetBits(groupeEvenements, VIRAGE_ON | CYCLE_OE_ON);
            vTaskDelay(pdMS_TO_TICKS(2000));
            esp_task_wdt_reset();
            xEventGroupClearBits(groupeEvenements, VIRAGE_ON);
          }
          // Le cycle continue sans les virages et les lumières de piétons s'allume
          else{
            // Attendre la fin du cycle (2s vert + 2s jaune + 100ms pour une marge d'erreur)
            vTaskDelay(pdMS_TO_TICKS(4100));
            esp_task_wdt_reset();
        
            // Supprimer les demandes Ouest-Est
            xEventGroupClearBits(groupeEvenements, CYCLE_OE_ON | groupe_Ouest_Est);
          }
      }
    }
}