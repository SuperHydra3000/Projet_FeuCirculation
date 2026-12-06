// Auteur : 
// Charledmon Tremblay

#include "lumiere.h"
#include "detection_pieton.h"
#include "detection_rue.h"

uint8_t PIN_OF = 0;  Led ledOF(PIN_OF, "OF");
uint8_t PIN_OV = 1;  Led ledOV(PIN_OV, "OV");
uint8_t PIN_OJ = 2;  Led ledOJ(PIN_OJ, "OJ");
uint8_t PIN_OR = 3;  Led ledOR(PIN_OR, "OR");
uint8_t PIN_EF = 4;  Led ledEF(PIN_EF, "EF");
uint8_t PIN_EV = 5;  Led ledEV(PIN_EV, "EV");
uint8_t PIN_EJ = 6;  Led ledEJ(PIN_EJ, "EJ");
uint8_t PIN_ER = 7;  Led ledER(PIN_ER, "ER");
uint8_t PIN_NR = 8;  Led ledNR(PIN_NR, "NR");
uint8_t PIN_NV = 9;  Led ledNV(PIN_NV, "NV");
uint8_t PIN_NJ = 10; Led ledNJ(PIN_NJ, "NJ");
uint8_t PIN_SR = 11; Led ledSR(PIN_SR, "SR");
uint8_t PIN_SV = 12; Led ledSV(PIN_SV, "SV");
uint8_t PIN_SJ = 13; Led ledSJ(PIN_SJ, "SJ");
uint8_t PIN_TOF = 14; Led ledTOF(PIN_TOF, "TOF");
uint8_t PIN_TEF = 15; Led ledTEF(PIN_TEF, "TEF");
uint8_t PIN_TSF = 16; Led ledTSF(PIN_TSF, "TSF");
uint8_t PIN_TNF = 17; Led ledTNF(PIN_TNF, "TNF");

uint8_t PIN_TO = 37; /* PB-4 */ Button TO(PIN_TO);
uint8_t PIN_TN = 38; /* PB-5 */ Button TN(PIN_TN);
uint8_t PIN_TE = 39; /* PB-6 */ Button TE(PIN_TE);
uint8_t PIN_TS = 40; /* PB-7 */ Button TS(PIN_TS);

uint8_t PIN_NT = 20; /* PB-1 */ Button NT(PIN_NT);
uint8_t PIN_ET = 21; /* PB-2 */ Button ET(PIN_ET);
uint8_t PIN_ST = 35; /* PB-3 */ Button ST(PIN_ST);
uint8_t PIN_OT = 36; /* PB-0 */ Button OT(PIN_OT);