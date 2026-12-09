// Auteurs : 
// Charledmon Tremblay
// Charle-Antoine Leblanc

#ifndef EVENEMENT_H
#define EVENEMENT_H

// Bit d'évènement
#define OuestPieton_ON  (1 << 0)
#define EstPieton_ON    (1 << 1)
#define NordPieton_ON   (1 << 2)
#define SudPieton_ON    (1 << 3)
#define OuestVoiture_ON (1 << 4)
#define EstVoiture_ON   (1 << 5)
#define NordVoiture_ON  (1 << 6)
#define SudVoiture_ON   (1 << 7)
#define CYCLE_NS_ON     (1 << 8)
#define CYCLE_OE_ON     (1 << 9)
#define VIRAGE_ON       (1 << 10)
#define CYCLE_PIETON_ON (1 << 11)

// Vérifier si l'un des boutons du groupe Ouest-Est est appuyé
#define groupe_Ouest_Est (OuestPieton_ON | EstPieton_ON | OuestVoiture_ON | EstVoiture_ON)

// Vérifier si l'un des boutons du groupe Nord-Sud est appuyé
#define groupe_Nord_Sud (NordPieton_ON | SudPieton_ON | NordVoiture_ON | SudVoiture_ON)

// Identifiants des directions pour la file d'attente
enum Direction {
  DIR_AUCUNE = 0, // Aucune direction est pris (aucun bouton est appuyé ou aucun )
  DIR_OE = 1,     // Ouest-Est
  DIR_NS = 2,     // Nord-Sud
};

// Fonction utilitaire reliant automatiquement le groupe de bits à la Direction
inline Direction obtenirDirection(EventBits_t bits) {
  if (bits & groupe_Nord_Sud) {
    return DIR_NS;
  }
  if (bits & groupe_Ouest_Est) {
    return DIR_OE;
  }
  return DIR_AUCUNE;
}

extern EventGroupHandle_t groupeEvenements;
extern QueueHandle_t fileAttente;

#endif
