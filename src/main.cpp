#include <Arduino.h>
#include "led/Led.h"
#include <math.h>
#include <esp_task_wdt.h>
#include "bouton/Button.h"
#include "Variable/lumiere.h"
#include "Variable/detection_pieton.h"
#include "Variable/detection_rue.h"
#include "Tache/evenement.h"
#include "Tache/Nord/TacheN.h"
#include "Tache/Sud/TacheS.h"
#include "Tache/Est/TacheE.h"
#include "Tache/Ouest/TacheO.h"
#include "Tache/reset/reset.h"

uint8_t Reset = 47; // PC-7
EventGroupHandle_t groupeEvenements = nullptr;



// bascule 74LS279



TaskHandle_t capteurHandle = nullptr;
TaskHandle_t ledVerteHandle = nullptr;
TaskHandle_t ledHandle = nullptr;


TimerHandle_t timerHandle = nullptr;

SemaphoreHandle_t capteurSemaphore = nullptr;
SemaphoreHandle_t distanceMutex = nullptr;
SemaphoreHandle_t serialMutex = nullptr;



void setup() {
  Serial.begin(115200);
  esp_task_wdt_init(5, true);

  ST.init();
  NT.init();
  ET.init();
  OT.init();
  TO.init();
  TN.init();
  TE.init();
  TS.init();

  // L'entree /RESET du 74LS279 est active a LOW : garder HIGH au repos.
  pinMode(Reset, OUTPUT);
  digitalWrite(Reset, HIGH);

  groupeEvenements = xEventGroupCreate();

  xTaskCreate(vTaskOuestPieton, "BT_Ouest", 2048, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereOuestPieton, "LED_Ouest", 2048, NULL, 1, NULL);
  xTaskCreate(vTaskEstPieton, "BT_Est", 2048, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereEstPieton, "LED_Est", 2048, NULL, 1, NULL);
 

}

void loop() {
  // put your main code here, to run repeatedly:

}

