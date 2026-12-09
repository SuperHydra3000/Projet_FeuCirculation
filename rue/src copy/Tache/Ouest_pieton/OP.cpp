#include "Variable/detection_pieton.h"
#include "Variable/lumiere.h"
#include "Tache/PietonCommun.h"

void vTaskOuestPieton(void *ptr) { (void)ptr; tacheBoutonPieton(TO, OuestPieton_ON, groupe_Ouest_Est, DIR_OE); }
void vTaskLumiereOuestPieton(void *ptr) { (void)ptr; tacheLumierePieton(OuestPieton_ON, ledTOF); }
