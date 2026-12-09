// Auteurs : 
// Charledmon Tremblay
// Charle-Antoine Leblanc

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "led/Led.h"
#include <math.h>
#include <esp_task_wdt.h>
#include "bouton/Button.h"
#include "Variable/lumiere.h"
#include "Variable/detection_pieton.h"
#include "Variable/detection_rue.h"
#include "Tache/evenement.h"
#include "Tache/Ouest_pieton/OP.h"
#include "Tache/Est_pieton/EP.h"
#include "Tache/Nord_pieton/NP.h"
#include "Tache/Sud_pieton/SP.h"
#include "Tache/Ouest_voiture/OV.h"
#include "Tache/Est_voiture/EV.h"
#include "Tache/Nord_voiture/NV.h"
#include "Tache/Sud_voiture/SV.h"
#include "Tache/Gestion_file_attente/gestion.h"

// bascule 74LS279
uint8_t Reset = 47; // PC-7
Adafruit_NeoPixel ledRgbIntegree(1, 48, NEO_GRB + NEO_KHZ800);

EventGroupHandle_t groupeEvenements = nullptr;
QueueHandle_t fileAttente = nullptr;

void setup() {
  Serial.begin(115200);
  // Éteindre le NeoPixel intégré à l'ESP32-S3-DevKitM-1.
  ledRgbIntegree.begin();
  ledRgbIntegree.clear();
  ledRgbIntegree.show();
  esp_task_wdt_init(5, true);

  ST.init();
  NT.init();
  ET.init();
  OT.init();
  TO.init();
  TN.init();
  TE.init();
  TS.init();
  ledOV.init();
  ledOJ.init();
  ledOR.init();
  ledOF.init();
  ledEV.init();
  ledEJ.init();
  ledER.init();
  ledEF.init();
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

  // L'entree /RESET du 74LS279 est active a LOW : garder HIGH au repos.
  pinMode(Reset, OUTPUT);
  digitalWrite(Reset, HIGH);

  groupeEvenements = xEventGroupCreate();
  
  fileAttente = xQueueCreate(10, sizeof(Direction));
  xTaskCreate(vTaskGestion, "Gestion_cycles", 3072, NULL, 2, NULL);
  
  xTaskCreate(vTaskOuestPieton, "BT_pieton_Ouest", 2048, NULL, 3, NULL);
  xTaskCreate(vTaskLumiereOuestPieton, "LED_pieton_Ouest", 2048, NULL, 1, NULL);
  xTaskCreate(vTaskEstPieton, "BT_pieton_Est", 2048, NULL, 3, NULL);
  xTaskCreate(vTaskLumiereEstPieton, "LED_pieton_Est", 2048, NULL, 1, NULL);
  xTaskCreate(vTaskNordPieton, "BT_pieton_Nord", 2048, NULL, 3, NULL);
  xTaskCreate(vTaskLumiereNordPieton, "LED_pieton_Nord", 2048, NULL, 1, NULL);
  xTaskCreate(vTaskSudPieton, "BT_pieton_Sud", 2048, NULL, 3, NULL);
  xTaskCreate(vTaskLumiereSudPieton, "LED_pieton_Sud", 2048, NULL, 1, NULL);
  xTaskCreate(vTaskOuestVoiture, "BP_voiture_Ouest", 2048, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereOuestVoiture, "LED_voiture_Ouest", 2048, NULL, 1, NULL);
  xTaskCreate(vTaskEstVoiture, "BP_voiture_Est", 2048, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereEstVoiture, "LED_voiture_Est", 2048, NULL, 1, NULL);
  xTaskCreate(vTaskNordVoiture, "BP_voiture_Nord", 2048, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereNordVoiture, "LED_voiture_Nord", 2048, NULL, 1, NULL);
  xTaskCreate(vTaskSudVoiture, "BP_voiture_Sud", 2048, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereSudVoiture, "LED_voiture_Sud", 2048, NULL, 1, NULL);
}

void loop() {
  // put your main code here, to run repeatedly:

}
