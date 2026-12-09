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
  ledTOF.init();
  ledTEF.init();
  ledTSF.init();
  ledTNF.init();

  // L'entree /RESET du 74LS279 est active a LOW : garder HIGH au repos.
  pinMode(Reset, OUTPUT);
  digitalWrite(Reset, HIGH);

  // Créer le groupe d'événements et la file d'attente
  groupeEvenements = xEventGroupCreate();
  fileAttente = xQueueCreate(10, sizeof(Direction));
  
  // Créer les tâches pour gérer les boutons et les lumières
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