#include "Variable/detection_pieton.h"
#include "Variable/lumiere.h"
#include "Tache/PietonCommun.h"

void vTaskSudPieton(void *ptr) { (void)ptr; tacheBoutonPieton(TS, SudPieton_ON, groupe_Nord_Sud, DIR_NS); }
void vTaskLumiereSudPieton(void *ptr) { (void)ptr; tacheLumierePieton(SudPieton_ON, ledTSF); }
