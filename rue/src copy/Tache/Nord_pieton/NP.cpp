#include "Variable/detection_pieton.h"
#include "Variable/lumiere.h"
#include "Tache/PietonCommun.h"

void vTaskNordPieton(void *ptr) { (void)ptr; tacheBoutonPieton(TN, NordPieton_ON, groupe_Nord_Sud, DIR_NS); }
void vTaskLumiereNordPieton(void *ptr) { (void)ptr; tacheLumierePieton(NordPieton_ON, ledTNF); }
