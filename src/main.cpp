// Auteurs : 
// Charledmon Tremblay
// Charle-Antoine Leblanc

#include <Arduino.h>
#include <esp_task_wdt.h>
#include "bouton/Button.h"
#include "led/Led.h"
#include "Variable/lumiere.h"
#include "Variable/detection_pieton.h"
#include "Variable/detection_rue.h"
#include "Tache/evenement.h"
#include "Tache/Gestion_file_attente/gestion.h"
#include "Tache/Ouest_pieton/OP.h"
#include "Tache/Est_pieton/EP.h"
#include "Tache/Nord_pieton/NP.h"
#include "Tache/Sud_pieton/SP.h"
#include "Tache/Ouest_voiture/OV.h"
#include "Tache/Est_voiture/EV.h"
#include "Tache/Nord_voiture/NV.h"
#include "Tache/Sud_voiture/SV.h"

// bascule 74LS279
uint8_t Reset = 47; // PC-7

// Handle du groupe d'événements et de la file d'attente
EventGroupHandle_t groupeEvenements = nullptr;
QueueHandle_t fileAttente = nullptr;

// Fonction utilitaire pour piloter une LED et mettre à jour la page web en même temps
void setLampe(Led &lampe, const char* nomWeb, bool etat) {
  (void)nomWeb; // Le nom à l'écran est celui de la LED (ex. "NR"), pas "ledNR".
  if (etat) lampe.on();
  else lampe.off();
  Serial.printf("LIGHT,%s,%d\n", lampe.getName(), etat ? 1 : 0);
}

// Sécurité absolue : force TOUS les feux au rouge avant tout changement d'axe
void toutAuRouge() {
  setLampe(ledNV, "ledNV", false); setLampe(ledNJ, "ledNJ", false); setLampe(ledNR, "ledNR", true);
  setLampe(ledSV, "ledSV", false); setLampe(ledSJ, "ledSJ", false); setLampe(ledSR, "ledSR", true);
  setLampe(ledEV, "ledEV", false); setLampe(ledEJ, "ledEJ", false); setLampe(ledER, "ledER", true);
  setLampe(ledOV, "ledOV", false); setLampe(ledOJ, "ledOJ", false); setLampe(ledOR, "ledOR", true);
  
  setLampe(ledTNF, "ledTNF", false); setLampe(ledTSF, "ledTSF", false);
  setLampe(ledTEF, "ledTEF", false); setLampe(ledTOF, "ledTOF", false);
}

void vTaskMaitreIntersection(void *pvParameters) {
  esp_task_wdt_add(NULL);
  Direction dirEnCours;

  // État initial sécurisé
  toutAuRouge();

  while (true) {
    esp_task_wdt_reset();

    // Attendre une demande dans la file d'attente (Nord-Sud ou Ouest-Est)
    if (xQueueReceive(fileAttente, &dirEnCours, pdMS_TO_TICKS(500)) == pdTRUE) {
      
      // 1. SÉCURITÉ : Toujours s'assurer que tout est rouge avant de démarrer un axe
      toutAuRouge();

      if (dirEnCours == DIR_NS) {
        EventBits_t bits = xEventGroupGetBits(groupeEvenements);

        // Activer les piétons NS si demandés
        if (bits & NordPieton_ON) setLampe(ledTNF, "ledTNF", true);
        if (bits & SudPieton_ON)  setLampe(ledTSF, "ledTSF", true);

        // Phase VERTE Nord-Sud (2 secondes)
        setLampe(ledNR, "ledNR", false); setLampe(ledSR, "ledSR", false);
        setLampe(ledNV, "ledNV", true);  setLampe(ledSV, "ledSV", true);
        vTaskDelay(pdMS_TO_TICKS(2000));
        esp_task_wdt_reset();

        // Phase JAUNE Nord-Sud (2 secondes) + extinction piétons par sécurité
        setLampe(ledTNF, "ledTNF", false); setLampe(ledTSF, "ledTSF", false);
        setLampe(ledNV, "ledNV", false);   setLampe(ledSV, "ledSV", false);
        setLampe(ledNJ, "ledNJ", true);    setLampe(ledSJ, "ledSJ", true);
        vTaskDelay(pdMS_TO_TICKS(2000));
        esp_task_wdt_reset();

        // Retour au ROUGE + nettoyage des bits NS
        toutAuRouge();
        xEventGroupClearBits(groupeEvenements, groupe_Nord_Sud);
      } 
      else if (dirEnCours == DIR_OE) {
        EventBits_t bits = xEventGroupGetBits(groupeEvenements);

        // Phase VIRAGE protégé (2s) si une voiture OE est là (piétons OE restent bloqués)
        if (bits & (OuestVoiture_ON | EstVoiture_ON)) {
          setLampe(ledER, "ledER", false); setLampe(ledOR, "ledOR", false);
          // Allumez ici vos flèches de virage Ouest/Est
          vTaskDelay(pdMS_TO_TICKS(2000));
          esp_task_wdt_reset();
          // Éteignez ici vos flèches de virage
        }

        // Activer les piétons OE une fois le virage terminé
        if (bits & OuestPieton_ON) setLampe(ledTOF, "ledTOF", true);
        if (bits & EstPieton_ON)   setLampe(ledTEF, "ledTEF", true);

        // Phase VERTE Ouest-Est (2 secondes)
        setLampe(ledER, "ledER", false); setLampe(ledOR, "ledOR", false);
        setLampe(ledEV, "ledEV", true);  setLampe(ledOV, "ledOV", true);
        vTaskDelay(pdMS_TO_TICKS(2000));
        esp_task_wdt_reset();

        // Phase JAUNE Ouest-Est (2 secondes)
        setLampe(ledTOF, "ledTOF", false); setLampe(ledTEF, "ledTEF", false);
        setLampe(ledEV, "ledEV", false);   setLampe(ledOV, "ledOV", false);
        setLampe(ledEJ, "ledEJ", true);    setLampe(ledOJ, "ledOJ", true);
        vTaskDelay(pdMS_TO_TICKS(2000));
        esp_task_wdt_reset();

        // Retour au ROUGE + nettoyage des bits OE
        toutAuRouge();
        xEventGroupClearBits(groupeEvenements, groupe_Ouest_Est);
      }

      // 2. TEMPS DE DÉGAGEMENT (All-Red de 500 ms) avant de laisser l'axe opposé passer au vert
      vTaskDelay(pdMS_TO_TICKS(500));
      esp_task_wdt_reset();
    }
  }
}

void setup() {
  Serial.begin(115200); // Initialiser la communication sérielle

  // Initialiser le temps d'attente du watchdog
  esp_task_wdt_init(10, true);

  // Initialiser les boutons et les lumières
  ST.init();
  NT.init();
  ET.init();
  OT.init();
  TO.init();
  TN.init();
  TE.init();
  TS.init();
  ledOF.init();
  ledOV.init();
  ledOJ.init();
  ledOR.init();
  ledEF.init();
  ledEV.init();
  ledEJ.init();
  ledER.init();  
  ledNV.init();
  ledNJ.init();
  ledNR.init();
  ledSV.init();
  ledSJ.init();
  ledSR.init();
  ledTOF.init();
  ledTEF.init();
  ledTSF.init();
  ledTNF.init();
  toutAuRouge();
  // L'entree /RESET du 74LS279 est active a LOW : garder HIGH au repos.
  pinMode(Reset, OUTPUT);
  digitalWrite(Reset, HIGH);

  // Créer le groupe d'événements et la file d'attente
  groupeEvenements = xEventGroupCreate();
  fileAttente = xQueueCreate(10, sizeof(Direction));
  
  // Créer les tâches pour gérer les boutons et les lumières.
  xTaskCreate(vTaskGestion, "Gestion_file_attente", 4098, NULL, 2, NULL);
  xTaskCreate(vTaskOuestPieton, "BT_pieton_Ouest", 4098, NULL, 1, NULL);
  xTaskCreate(vTaskLumiereOuestPieton, "LED_pieton_Ouest", 4098, NULL, 1, NULL);
  xTaskCreate(vTaskEstPieton, "BT_pieton_Est", 4098, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereEstPieton, "LED_pieton_Est", 4098, NULL, 1, NULL);
  xTaskCreate(vTaskNordPieton, "BT_pieton_Nord", 4098, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereNordPieton, "LED_pieton_Nord", 4098, NULL, 1, NULL);
  xTaskCreate(vTaskSudPieton, "BT_pieton_Sud", 4098, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereSudPieton, "LED_pieton_Sud", 4098, NULL, 1, NULL);
  xTaskCreate(vTaskOuestVoiture, "BP_voiture_Ouest", 4098, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereOuestVoiture, "LED_voiture_Ouest", 4098, NULL, 1, NULL);
  xTaskCreate(vTaskEstVoiture, "BP_voiture_Est", 4098, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereEstVoiture, "LED_voiture_Est", 4098, NULL, 1, NULL);
  xTaskCreate(vTaskNordVoiture, "BP_voiture_Nord", 4098, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereNordVoiture, "LED_voiture_Nord", 4098, NULL, 1, NULL);
  xTaskCreate(vTaskSudVoiture, "BP_voiture_Sud", 4098, NULL, 2, NULL);
}

void loop() {
}
