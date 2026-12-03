#ifndef DETECTION_RUE_H
#define DETECTION_RUE_H
#include "bouton/Button.h"

//--Detection rue--//
uint8_t PIN_NT = 20; /* PB-1 */ Button NT(PIN_NT);
uint8_t PIN_ET = 21; /* PB-2 */ Button ET(PIN_ET);
uint8_t PIN_ST = 35; /* PB-3 */ Button ST(PIN_ST);
uint8_t PIN_OT = 36; /* PB-0 */ Button OT(PIN_OT);

#endif