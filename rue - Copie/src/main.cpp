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

EventGroupHandle_t groupeEvenements = nullptr;
QueueHandle_t fileAttente = nullptr;

void setup() {
  Serial.begin(115200);
  Serial.println("Diagnostic des boutons demarre");
  esp_task_wdt_init(5, true);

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

  groupeEvenements = xEventGroupCreate();
  
  fileAttente = xQueueCreate(10, sizeof(Direction));
  
  xTaskCreate(vTaskGestion, "Gestion_file_attente", 4096, NULL, 3, NULL);
  xTaskCreate(vTaskOuestPieton, "BT_pieton_Ouest", 4096, NULL, 3, NULL);
  xTaskCreate(vTaskLumiereOuestPieton, "LED_pieton_Ouest", 4096, NULL, 1, NULL);
  xTaskCreate(vTaskEstPieton, "BT_pieton_Est", 4096, NULL, 3, NULL);
  xTaskCreate(vTaskLumiereEstPieton, "LED_pieton_Est", 4096, NULL, 1, NULL);
  xTaskCreate(vTaskNordPieton, "BT_pieton_Nord", 4096, NULL, 3, NULL);
  xTaskCreate(vTaskLumiereNordPieton, "LED_pieton_Nord", 4096, NULL, 1, NULL);
  xTaskCreate(vTaskSudPieton, "BT_pieton_Sud", 4096, NULL, 3, NULL);
  xTaskCreate(vTaskLumiereSudPieton, "LED_pieton_Sud", 4096, NULL, 1, NULL);

  xTaskCreate(vTaskOuestVoiture, "BP_voiture_Ouest", 4096, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereOuestVoiture, "LED_voiture_Ouest", 4096, NULL, 1, NULL);
  xTaskCreate(vTaskEstVoiture, "BP_voiture_Est", 4096, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereEstVoiture, "LED_voiture_Est", 4096, NULL, 1, NULL);
  xTaskCreate(vTaskNordVoiture, "BP_voiture_Nord", 4096, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereNordVoiture, "LED_voiture_Nord", 4096, NULL, 1, NULL);
  xTaskCreate(vTaskSudVoiture, "BP_voiture_Sud", 4096, NULL, 2, NULL);
  
}

void loop() {
  Serial.printf("Boutons appuyes (1=oui): Ouest=%u Nord=%u Est=%u Sud=%u\n",
                TO.isPressed(), TN.isPressed(), TE.isPressed(), TS.isPressed());
  delay(1000);
}