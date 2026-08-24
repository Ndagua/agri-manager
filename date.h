#ifndef DATE_H
#define DATE_H
#include "struct.h"

int estBissextile(int annee);
int dateValide(Date d);
int parseDate(char *chaine, Date *d);
int differenceJours(Date d1, Date d2);
Date dateDuJour(void);

#endif
