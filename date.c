#include<stdio.h>
#include<time.h>
#include "date.h"


int estBissextile(int year){
    if (year % 4 != 0) return 0;
    if (year % 100 != 0) return 1;
    if (year % 400 != 0) return 0;
    return 1;
}
int dateValide(Date d){

    if (d.annee < 0){
        return 0;
    }

    if (d.mois < 1 || d.mois > 12){
        return 0;
    }

    int jours_par_mois[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int bis = estBissextile(d.annee);

    if (bis && d.mois == 2){
      jours_par_mois[1]++;
    }

    if (d.jour > jours_par_mois[d.mois-1] || d.jour < 1 ){
        return 0;
    }

    return 1;
}

int parseDate(char *chaine, Date *d) {
    if (!chaine || !d) return 0;
    int nblus = sscanf(chaine,"%d/%d/%d", &d->jour, &d->mois, &d->annee);
    if(nblus != 3) return 0;
    if(!dateValide(*d)) return 0;
    return 1;
}

int differenceJours(Date d1, Date d2) {
    struct tm tm1 = {0};
    struct tm tm2 = {0};

    tm1.tm_mday = d1.jour;
    tm1.tm_mon = d1.mois - 1;
    tm1.tm_year = d1.annee - 1900;

    tm2.tm_mday = d2.jour;
    tm2.tm_mon = d2.mois - 1;
    tm2.tm_year = d2.annee - 1900;

    time_t t1 = mktime(&tm1);
    time_t t2 = mktime(&tm2);

    double diffSecondes = difftime(t1, t2);

    return (int)(diffSecondes / 86400);
}

Date dateDuJour(void)
{
    time_t t = time(NULL);
    struct tm *info = localtime(&t);
    Date d;
    d.jour = info->tm_mday;
    d.mois = info->tm_mon + 1;
    d.annee = info->tm_year + 1900;
    return d;
}
