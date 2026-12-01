
#ifndef DETECTION_PIETON_H
#define DETECTION_PIETON_H
#include "bouton/Button.h"

//--Bouton piéton--//
uint8_t PIN_TO = 37; /* PB-4 */ Button TO(PIN_TO);
uint8_t PIN_TN = 38; /* PB-5 */ Button TN(PIN_TN);
uint8_t PIN_TE = 39; /* PB-6 */ Button TE(PIN_TE);
uint8_t PIN_TS = 40; /* PB-7 */ Button TS(PIN_TS);

#endif