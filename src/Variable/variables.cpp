// Auteur : 
// Charledmon Tremblay
// Charle-Antoine Leblanc

#include "lumiere.h"
#include "detection_pieton.h"
#include "detection_rue.h"

uint8_t PIN_OF = 1;  Led ledOF(PIN_OF, "OF");
uint8_t PIN_OV = 2;  Led ledOV(PIN_OV, "OV");
uint8_t PIN_OJ = 42;  Led ledOJ(PIN_OJ, "OJ");
uint8_t PIN_OR = 41;  Led ledOR(PIN_OR, "OR");
uint8_t PIN_ER = 48;  Led ledER(PIN_ER, "ER");
uint8_t PIN_EJ = 45;  Led ledEJ(PIN_EJ, "EJ");
uint8_t PIN_EV = 35;  Led ledEV(PIN_EV, "EV");
uint8_t PIN_EF = 14;  Led ledEF(PIN_EF, "EF");
uint8_t PIN_NR = 13;  Led ledNR(PIN_NR, "NR");
uint8_t PIN_NV = 11;  Led ledNV(PIN_NV, "NV");
uint8_t PIN_NJ = 12; Led ledNJ(PIN_NJ, "NJ");
// Le plan de câblage existant indique que les feux Nord et Sud partagent
// les sorties PC-4/PC-6/PC-5 : les deux directions changent ensemble.
uint8_t PIN_SR = PIN_NR; Led ledSR(PIN_SR, "SR");
uint8_t PIN_SV = PIN_NV; Led ledSV(PIN_SV, "SV");
uint8_t PIN_SJ = PIN_NJ; Led ledSJ(PIN_SJ, "SJ");
uint8_t PIN_TOF = 4; Led ledTOF(PIN_TOF, "TOF");
uint8_t PIN_TEF = 6; Led ledTEF(PIN_TEF, "TEF");
uint8_t PIN_TSF = 7; Led ledTSF(PIN_TSF, "TSF");
uint8_t PIN_TNF = 5; Led ledTNF(PIN_TNF, "TNF");

uint8_t PIN_TO = 40; /* PB-4 */ Button TO(PIN_TO);
uint8_t PIN_TN = 3; /* PB-5 */ Button TN(PIN_TN);
uint8_t PIN_TE = 9; /* PB-6 */ Button TE(PIN_TE);
uint8_t PIN_TS = 10; /* PB-7 */ Button TS(PIN_TS);

uint8_t PIN_NT = 16; /* PB-1 */ Button NT(PIN_NT);
uint8_t PIN_ET = 17; /* PB-2 */ Button ET(PIN_ET);
uint8_t PIN_ST = 18; /* PB-3 */ Button ST(PIN_ST);
uint8_t PIN_OT = 15; /* PB-0 */ Button OT(PIN_OT);
