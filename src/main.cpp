#include <Arduino.h>
#include "led/Led.h"
#include <math.h>
#include <esp_task_wdt.h>
#include "bouton/Button.h"
#include "Variable/lumiere.h"
#include "Variable/detection_pieton.h"
#include "Variable/detection_rue.h"
#include "Tache/evenement.h"
#include "Tache/Pieton/Pieton.h"
//#include "Tache/Ouest_voiture/TOV.h"
//#include "Tache/Est_voiture/TEV.h"
//#include "Tache/Nord_voiture/TNV.h"
#include "Tache/Sud_voiture/TSV.h"

// bascule 74LS279
uint8_t Reset = 47; // PC-7

EventGroupHandle_t groupeEvenements = nullptr;
QueueHandle_t fileAttentePietons = nullptr;
QueueHandle_t fileAttenteVoitures = nullptr;

// Tableau liant chaque bouton piéton à sa broche, sa direction et son bit
ConfigPieton configsPietons[4] = {
  { "Ouest", 12, DIR_OUEST, OuestPieton_ON },
  { "Est",   13, DIR_EST,   EstPieton_ON   },
  { "Nord",  14, DIR_NORD,  NordPieton_ON  },
  { "Sud",   15, DIR_SUD,   SudPieton_ON   }
};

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
  
  // Créer les files d'attentes
  fileAttentePietons = xQueueCreate(10, sizeof(Direction));
  fileAttentePietons = xQueueCreate(10, sizeof(Direction));

  // Attacher l'interruption aux 4 boutons piétons
  for (int i = 0; i < 4; i++) {
    pinMode(configsPietons[i].pinBouton, INPUT_PULLUP);
    attachInterruptArg(
      digitalPinToInterrupt(configsPietons[i].pinBouton), // Numéro de broche
      isrPieton,                                          // Fonction ISR appelée
      &configsPietons[i],                                 // Paramètre transmis à l'ISR
      FALLING                                             // Déclenchement à l'appui
    );
  }
  
  xTaskCreate(vTaskLumierePieton, "LED_pieton", 2048, NULL, 2, NULL);

  //xTaskCreate(vTaskOuestVoiture, "BP_voiture_Ouest", 2048, NULL, 2, NULL);
  //xTaskCreate(vTaskLumiereOuestVoiture, "LED_voiture_Ouest", 2048, NULL, 1, NULL);
  //xTaskCreate(vTaskEstVoiture, "BP_voiture_Est", 2048, NULL, 2, NULL);
  //xTaskCreate(vTaskLumiereEstVoiture, "LED_voiture_Est", 2048, NULL, 1, NULL);
  //xTaskCreate(vTaskNordVoiture, "BP_voiture_Nord", 2048, NULL, 2, NULL);
  //xTaskCreate(vTaskLumiereNordVoiture, "LED_voiture_Nord", 2048, NULL, 1, NULL);
  xTaskCreate(vTaskSudVoiture, "BP_voiture_Sud", 2048, NULL, 2, NULL);
  xTaskCreate(vTaskLumiereSudVoiture, "LED_voiture_Sud", 2048, NULL, 1, NULL);
}

void loop() {
  // put your main code here, to run repeatedly:

}

// Il faut mettre des interruptions et état led des rues
// Changer 
// Dans les prochains code prévoir de mettre une file d'attente pour que lorsque plusieurs personnes appuie sur un BP pour les piétons : il marche un après l'autre
