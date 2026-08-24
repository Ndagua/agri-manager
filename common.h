#ifndef COMMON_H
#define COMMON_H
#define HISTORIQUE_FILE "REPORTS/HISTORY.txt"

int genererNouvelId(char *nomFichier, int tailleStruct);
void enregistrerHistorique(const char *login, const char *operation);
void creeDossiersProjet(void);

#endif
