#ifdef _WIN32
    #include <direct.h>
    #define MKDIR(dir) _mkdir(dir)
#else
    #include <sys/stat.h>
    #define MKDIR(dir) mkdir(dir,0777)
#endif
#include <stdio.h>
#include "struct.h"
#include "common.h"
#include <time.h>




int genererNouvelId(char *nomFichier, int tailleStruct)
{
    FILE*f = fopen( nomFichier, "rb");
    if (!f)
    {
        return 1;
    }
    fseek(f, 0, SEEK_END);
    long taille = ftell(f);
    if (!taille)
    {
        fclose(f);
        return 1;
    }
    fseek(f, -tailleStruct, SEEK_END);

    int dernierId;
    fread(&dernierId,sizeof(int), 1, f);
    fclose(f);
    return (dernierId+1);
}
void enregistrerHistorique(const char *login, const char *operation)
{
    time_t t = time(NULL);
    struct tm *infos = localtime(&t);

    FILE *f = fopen(HISTORIQUE_FILE,"a");
    if(!f)
    {
        return;
    }
    fprintf(f,"%02d/%02d/%d %02d:%02d:%02d %s %s\n",
            infos->tm_mday, infos->tm_mon + 1, infos->tm_year + 1900,
            infos->tm_hour, infos->tm_min, infos->tm_sec, login, operation);
    fclose(f);
}

void creeDossiersProjet(void)
{
    MKDIR("DATABASE");
    MKDIR("REPORTS");
    MKDIR("REPORTS/ORDERS");
    MKDIR("REPORTS/DELIVERIES");
    MKDIR("REPORTS/DAILY");
}
