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
#include "Tache/Timer/timer.h"
#include "Tache/fonctionnement/rotation.h"
uint8_t Reset = 47; // PC-7


EventGroupHandle_t groupeEvenements = nullptr;


TimerHandle_t monTimer;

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

  xTaskCreate(vTaskOuestPieton, "BT_Ouest", 2048, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereOuestPieton, "LED_Ouest", 2048, NULL, 1, NULL);
  xTaskCreate(vTaskEstPieton, "BT_Est", 2048, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereEstPieton, "LED_Est", 2048, NULL, 1, NULL);
  //xTaskCreate(vTaskRotation, "Signalisation", 2048, NULL, 3, NULL);
  //monTimer = xTimerCreate("Timer1", pdMS_TO_TICKS(500), pdTRUE, NULL, callbackTimer);
  //xTimerStart(monTimer, 0);

}

void loop() {
  // put your main code here, to run repeatedly:

}

