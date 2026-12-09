#include "Variable/detection_pieton.h"
#include "Variable/lumiere.h"
#include "Tache/PietonCommun.h"

void vTaskEstPieton(void *ptr) { (void)ptr; tacheBoutonPieton(TE, EstPieton_ON, groupe_Ouest_Est, DIR_OE); }
void vTaskLumiereEstPieton(void *ptr) { (void)ptr; tacheLumierePieton(EstPieton_ON, ledTEF); }
