#include <Arduino.h>
#include "led/Led.h"
#include <math.h>
#include <esp_task_wdt.h>
#include "bouton/Button.h"

/* ##Bouton##  
  //Sur la rue\\
-- Ouest tourné gauche OT PB-0
-- Nord NT PB-1
-- Est ET PB-2
-- Sud ST PB-3
  //Piéton\\
-- Ouest TO PB-4
-- Nord TN PB-5
-- Est TE PB-6
-- Sud TS PB-7

  ##Feu Voiture##
-- Ouest Fleche  OF PA-0 - Ouest Vert OV PA-1- Ouest Jaune OJ PA-2 - Ouest Rouge OR PA-3
-- Est Fleche  EF PC-3 - Est Vert EV PC-2 - Est Jaune EJ PC-1 - Est Rouge ER PC-0
-- Nord Rouge NR PC-4 - Nord Vert NV PC-6 - Nord Jaune NJ PC-5 
-- Sud Rouge SR PC-4- Sud Vert SV PC-6 - Sud Jaune EJ PC-5

  ##Feu Piéton##
-- Ouest Traverse TOF PA-4
-- Est Traverse TEF PA-6
-- Sud Traverse TSF PA-7
-- Nord Traverse TNF PA-5

// ##TN|  |  |TN##
// TO##|NT|  |##TE
// ----       ----
//         EF ET  
// ----       ----
//   OT OF      
// ----       ----
// TO##|  |ST|##TE
// ##TS|  |  |TS##
*/

// Définition des Broche Bouton
//--Detection rue--//
uint8_t PIN_NT = 20; // PB-1
Button NT(PIN_NT);
uint8_t PIN_ET = 21; // PB-2
Button ET(PIN_ET);
uint8_t PIN_ST = 35; // PB-3
Button ST(PIN_ST);
uint8_t PIN_OT = 36; // PB-0
Button OT(PIN_OT);
//--Bouton piéton--//
uint8_t PIN_TO = 37; // PB-4
Button TO(PIN_TO);
uint8_t PIN_TN = 38; // PB-5
Button TN(PIN_TN);
uint8_t PIN_TE = 39; // PB-6
Button TE(PIN_TE);
uint8_t PIN_TS = 40; // PB-7
Button TS(PIN_TS);

// bascule 74LS279
uint8_t Reset = 47; // PC-7

const char* const nomsLed[] = {
  "OF", "OV", "OJ", "OR", "EF", "EV", "EJ", "ER",
  "NR", "NV", "NJ", "SR", "SV", "SJ", "TOF", "TEF",
  "TSF", "TNF"
};

Led leds[18] = {
  {0, nomsLed[0]}, {1, nomsLed[1]}, {2, nomsLed[2]}, {3, nomsLed[3]},
  {4, nomsLed[4]}, {5, nomsLed[5]}, {6, nomsLed[6]}, {7, nomsLed[7]},
  {8, nomsLed[8]}, {9, nomsLed[9]}, {10, nomsLed[10]}, {11, nomsLed[11]},
  {12, nomsLed[12]}, {13, nomsLed[13]}, {14, nomsLed[14]}, {15, nomsLed[15]},
  {16, nomsLed[16]}, {17, nomsLed[17]}
};

enum IndiceLed {
  OF, OV, OJ, OR, EF, EV, EJ, ER,
  NR, NV, NJ, SR, SV, SJ, TOF, TEF, TSF, TNF
};

// Bit Evenement
#define OuestPieton_ON (1 << 0)
#define EstPieton_ON (1 << 1)
#define NordPieton_ON (1 << 2)
#define SudPieton_ON (1 << 3)


TaskHandle_t capteurHandle = nullptr;
TaskHandle_t ledVerteHandle = nullptr;
TaskHandle_t ledHandle = nullptr;


TimerHandle_t timerHandle = nullptr;

SemaphoreHandle_t capteurSemaphore = nullptr;
SemaphoreHandle_t distanceMutex = nullptr;
SemaphoreHandle_t serialMutex = nullptr;

EventGroupHandle_t groupeEvenements;




void vTaskInitialisation(void*pvParameters)
{
  for(int i = 0; i < 18; i++){
    leds[i].init();
    //Serial.println(leds[i].getName());
  }
}

void vTaskOuestPieton(void *ptr)
{
  esp_task_wdt_add(NULL); 
  bool etatPrecedent = false;
  while(1)
  {
    bool etat = TO.isPressed();
    esp_task_wdt_reset();
    if (etat)
    {
      xEventGroupSetBits(groupeEvenements, OuestPieton_ON);
      if (!etatPrecedent)
      {
        Serial.println("TO LOW");
        digitalWrite(Reset, LOW);
        vTaskDelay(pdMS_TO_TICKS(10));
        digitalWrite(Reset, HIGH);
      }
    }
    else
    {
      xEventGroupClearBits(groupeEvenements, OuestPieton_ON);
      if (etatPrecedent) Serial.println("TO HIGH (relache)");
      digitalWrite(Reset, LOW);
      vTaskDelay(pdMS_TO_TICKS(10));
      digitalWrite(Reset, HIGH);
    }
    etatPrecedent = etat;
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}


void vTaskLumiereOuestPieton( void * pvParameters )
{
    esp_task_wdt_add(NULL); 
    while(1)
    {
      esp_task_wdt_reset();
      EventBits_t etat = xEventGroupGetBits(groupeEvenements);

      if (etat & OuestPieton_ON)
      {
         leds[TOF].on();
        Serial.println("Lumiere HIGH");

      }
      else
      {
        leds[TOF].off();
        Serial.println("Lumiere LOW");
      }

      vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void vTaskEstPieton(void *ptr)
{
  esp_task_wdt_add(NULL); 
  bool etatPrecedent = false;
  while(1)
  {
    bool etat = TE.isPressed();
    esp_task_wdt_reset();
    if (etat == true)
    {
      xEventGroupSetBits(groupeEvenements, EstPieton_ON);
      if (!etatPrecedent) Serial.println("TE LOW (appuye)");
    }
    else
    {
      xEventGroupClearBits(groupeEvenements, EstPieton_ON);
      if (etatPrecedent) Serial.println("TE HIGH (relache)");
    }
    etatPrecedent = etat;
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}


void vTaskLumiereEstPieton( void * pvParameters )
{
    esp_task_wdt_add(NULL); 
    while(1)
    {
      esp_task_wdt_reset();
      EventBits_t etat = xEventGroupGetBits(groupeEvenements);

      if (etat & EstPieton_ON)
      {
        digitalWrite(TEF, HIGH);
        //Serial.println("TEF HIGH");
      }
      else
      {
        digitalWrite(TEF, LOW);
        //Serial.println("TEF LOW");
      }
      
      vTaskDelay(pdMS_TO_TICKS(20));
    }
}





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

