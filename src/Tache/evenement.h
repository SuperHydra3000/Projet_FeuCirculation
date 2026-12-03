#ifndef EVENEMENT_H
#define EVENEMENT_H

// Bit Evenement
#define OuestPieton_ON (1 << 0)
#define EstPieton_ON (1 << 1)
#define NordPieton_ON (1 << 2)
#define SudPieton_ON (1 << 3)
#define OuestVoiture_ON (1 << 4)
#define EstVoiture_ON (1 << 5)
#define NordVoiture_ON (1 << 6)
#define SudVoiture_ON (1 << 7)

// Vérifier si l'un bouton pour pieton est appuyer
#define TOUS_PIETONS_ON  (OuestPieton_ON | EstPieton_ON | NordPieton_ON | SudPieton_ON)

// Identifiants des directions pour les files d'attente
enum Direction {
  DIR_OUEST = 1,
  DIR_EST,
  DIR_NORD,
  DIR_SUD
};

extern EventGroupHandle_t groupeEvenements;
extern QueueHandle_t fileAttentePietons;   // File d'attente pour les piétons
extern QueueHandle_t fileAttenteVoitures;  // File d'attente pour les voitures

#endif