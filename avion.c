#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include "avion.h"

int CARBURANT(int i) //Génération aléatoire du carburant
{
  int kerozen = rand()%i;
  return kerozen;
}

int *avion_id(int *identifiant) //Génération aléatoire du carburant
{
	identifiant[0] = 'A' + CARBURANT(26);
	identifiant[1] = 'A' + CARBURANT(26);
	identifiant[2] = 32;

	for (int i = 3; i < 13; i++)
		identifiant[i] = CARBURANT(9);
	
  return identifiant;
}

int METEO()
{
   int alea, meteo = 0;
      alea = CARBURANT(5);
      if(alea==0) meteo = 1;
      else meteo = 0;

      if(meteo == 0){
        printf("\033[%d;%dH", 6, 172); printf("      \\ | /   "); printf("\033[%d;%dH", 7, 172); printf("    '-.;;;.-' ");
        printf("\033[%d;%dH", 8, 172); printf("   -==;;;;;==-"); printf("\033[%d;%dH", 9, 172); printf("    .-';;;'-. ");
        printf("\033[%d;%dH", 10, 172); printf("      / | \\   ");
      } 
      else{
        printf("\033[%d;%dH", 5, 172); printf("      __   _   "); printf("\033[%d;%dH", 6, 172); printf("    _(  )_( )_ ");
        printf("\033[%d;%dH", 7, 172); printf("   (_   _    _)"); printf("\033[%d;%dH", 8, 172); printf("  / /(_) (__)  ");
        printf("\033[%d;%dH", 9, 172); printf(" / / / / / /   "); printf("\033[%d;%dH", 10, 172); printf("/ / / / / /    ");
      }

    return meteo;
}

int verification_id(int *identifiant, char *saisie, char *convertion_saisie)
{
	int taille=-1;

	for (int i = 0; i < 3; i++)
		if (saisie[i]==identifiant[i]) taille++;
    else taille=0; 

	for (int i = 0; i < 10; i++)
		convertion_saisie[i]=identifiant[i+3] + '0';

	for (int i = 3; i < 13; i++)
		if (saisie[i]== convertion_saisie[i-3]) taille++;
    else taille=0;

	return taille;
}

int SAISIE_CHOIX(int choix, int BON)
{
 while(choix<1 || choix>13 || BON != 1)
    {
      printf("\033[%d;%dH", 11, 14);
      BON = scanf("%d", &choix);
      int c;
    while ((c=getchar()) != '\n' && c != EOF) {
      system("clear && cat menu_principal.txt");
      printf("\033[%d;%dH", 11, 14);
    }
    if(choix<1 || choix>13) {
      system("clear && cat menu_principal.txt");
      printf("\033[%d;%dH", 11, 14);
        }
    } 
    return choix;
}

COMPAGNIE *ajout_compagnie(COMPAGNIE *ma_compagnie, char *NOM, char *ACRONYME)
{
	COMPAGNIE *NVCompagnie = malloc(sizeof(COMPAGNIE));
	NVCompagnie->suivant = NULL;

	// Allocation mémoire pour le noms de compagnie et acronyme et affectation des valeurs.
	NVCompagnie->nom = malloc((strlen(NOM) + 1) * sizeof(char));
  memcpy(NVCompagnie->nom, NOM, (strlen(NOM) + 1) * sizeof(char));

	NVCompagnie->acronyme = malloc((strlen(ACRONYME) + 1) * sizeof(char));
  memcpy(NVCompagnie->acronyme, ACRONYME, (strlen(ACRONYME) + 1) * sizeof(char));


	/* Contrôle si la liste contient au moins un élément. Si ce
   * n'est pas le cas on ne fait qu'affecter le nouvel élément.
   */
	if (ma_compagnie == NULL) return NVCompagnie;
	else
	{
    	COMPAGNIE *comp_temp = ma_compagnie;

		// Recherche du dernier élément de la liste actuelle
		while (comp_temp->suivant != NULL) comp_temp = comp_temp->suivant;

		// Affectation de la nouvelle compagnie à la liste de compagnies
    	comp_temp->suivant = NVCompagnie;
	}

  return ma_compagnie;
}

COMPAGNIE *suppression_compagnie(COMPAGNIE *ma_compagnie, char *NOM)
{
    if(ma_compagnie==NULL) return NULL;

    COMPAGNIE *courant = ma_compagnie;
    COMPAGNIE *precedant = ma_compagnie;
 
    while(courant != NULL)
    {
        if(strcmp(courant->nom, NOM) == 0)
        {
            COMPAGNIE *successeur = courant->suivant;
            if(courant==ma_compagnie) ma_compagnie = successeur;
 
            else precedant->suivant = successeur;
            free(courant);
            courant = successeur;
        }
        else
        {
            precedant = courant;
            courant = courant->suivant;
        }
    }
    return ma_compagnie;
}

int affichage_compagnie(COMPAGNIE *ma_compagnie)
{
  int x=16, y = 39;

  if (ma_compagnie == NULL) return 0;
  else
  {
    COMPAGNIE *comp_temp = ma_compagnie;
    while(comp_temp != NULL && (x<43 && y<158))
    {
      if (x>40){ x=16; y=118;  }
      printf("\033[%d;%dH", x, y);
      printf("%s", comp_temp->nom);
      printf("\033[%d;%dH", x, y+42);
      printf("%s", comp_temp->acronyme); 
      x = x+2;
      comp_temp = comp_temp->suivant;
    }
  }
  return 0;
}

COMPAGNIE *initialisation_compagnie(COMPAGNIE *ma_compagnie)
{
	char ligne[50], *NOM, *ACRONYME; //tableau tampon ligne
	FILE * fichier = fopen("companies.txt","r"); //ouverture du fichier en lecture avec la fonction fopen()
  	
  	if (fichier == NULL) //on teste si le fichier existe
  	{
    	printf("Ouverture du fichier impossible\n"); //affiche «ouverture ok» si l’ouverture s’est bien passée
    	exit(1); //on force la sortie de la boucle
  	}

  // Extraction des données du fichier texte et insertion dans la liste chaînée.
  while (fgets(ligne,50,fichier) != NULL)
  {
    NOM = strtok(ligne,"_");
    ACRONYME = strtok(NULL,"_");
    if (ACRONYME != NULL) ACRONYME[strcspn(ACRONYME, "\n")] = '\0'; //retrait du retour à la ligne final
    ma_compagnie = ajout_compagnie(ma_compagnie, NOM, ACRONYME);
  }

  fclose(fichier); //fermeture du fichier après lecture

  return ma_compagnie;
}


AVION *ajout_avion(AVION *mon_avion, COMPAGNIE *ma_compagnie, char *NOM, int mode)
{
  AVION *NVAvion = malloc(sizeof(AVION));
  NVAvion->suivant = NULL;  

  //Tampon contenant l'identifiant : 2 lettres + 1 espace + 10 chiffres = 13 cases
  int *identifiant = malloc(13 * sizeof(int));
  identifiant = avion_id(identifiant);

  // Affectation des données de l'avion.

    NVAvion->identifiant = identifiant;

    if(mode == 0 || mode == 2) NVAvion->carburant = CARBURANT(100)+1;
    else if(mode == 1) NVAvion->carburant = 100;

    if (mode == 0)
    {
      NVAvion->nom = malloc((strlen(ma_compagnie->nom) + 1) * sizeof(char));
      memcpy(NVAvion->nom, ma_compagnie->nom, (strlen(ma_compagnie->nom) + 1) * sizeof(char));
    }
    else
    {
      NVAvion->nom = malloc((strlen(NOM) + 1) * sizeof(char));
      memcpy(NVAvion->nom, NOM, (strlen(NOM) + 1) * sizeof(char));
    }

  AVION *avion_temp = mon_avion;

  /* Contrôle si la liste contient au moins un avion. Si ce
   * n'est pas le cas on ne fait qu'affecter le nouvel avion.
   */
  if (mon_avion == NULL) mon_avion = NVAvion;
  else
  {
    // Recherche du dernier élément de la liste actuelle
    while (avion_temp->suivant != NULL) avion_temp = avion_temp->suivant;

    // Affectation du nouvel avion à la liste
    avion_temp->suivant = NVAvion;
  }

  return mon_avion;

}

AVION *suppression_avion(AVION *mon_avion, char *IDENTIFIANT)
{
    if(mon_avion==NULL) return NULL;

    AVION *courant = mon_avion;
    AVION *precedant = mon_avion;
    char convertion_saisie[10];
 	  int a=0;

    while(courant != NULL)
    {
    	a = verification_id(courant->identifiant, IDENTIFIANT, convertion_saisie);
        if(a==12) //12 correspond à la taille du tableau contenant l'identifiant
        {
            AVION *successeur = courant->suivant;
            if(courant==mon_avion) mon_avion = successeur;
 
            else precedant->suivant = successeur;
            free(courant);
            courant = successeur;
        }
        else
        {
            precedant = courant;
            courant = courant->suivant;
        }
    }
    return mon_avion;
}

int affichage_avion(AVION *mon_avion, int x, int y)
{

  if (mon_avion == NULL) return 0;
  else
  {
    printf("\033[%d;%dH", x, y); printf("%s", mon_avion->nom);
    printf("\033[%d;%dH", x, y+39);
    for (int i = 0; i < 3; i++) printf("%c", mon_avion->identifiant[i]);
    for (int i = 3; i < 13; i++) printf("%d", mon_avion->identifiant[i]);
    printf("\033[%d;%dH", x, y+75); printf("%d", mon_avion->carburant);
  }

  return 0;
}

AVION *initialisation_avion(AVION *mon_avion, COMPAGNIE *ma_compagnie)
{
  if (ma_compagnie == NULL) return 0;
  else
  {
    mon_avion = ajout_avion(mon_avion, ma_compagnie, NULL, 0);
    initialisation_avion(mon_avion, ma_compagnie->suivant);
  }
  return mon_avion;
}

//Ajout d'avions en attente d'atterrissage ou de décollage
AVION_AD *ajout_avion_ad(AVION_AD *mon_avion_ad, AVION *mon_avion, char *NOM, int mode)
{
  //Allocation mémoire pour l'avion et son mode (atterrissage ou décollage)
  AVION_AD *NVDavion = malloc(sizeof(AVION_AD));
  NVDavion->suivant = NULL;

  //Utilisation de carburant() pour générer les horaires
  NVDavion->HORAIRE.H = CARBURANT(24);
  NVDavion->HORAIRE.M = CARBURANT(60);

  if (mode == 1)
  {
    NVDavion->MODE = malloc((strlen("TAKEOFF") + 1) * sizeof(char));
    memcpy(NVDavion->MODE, "TAKEOFF", (strlen("TAKEOFF") + 1) * sizeof(char));
  }
  else if (mode == 2)
  {
    NVDavion->MODE = malloc((strlen("LANDING") + 1) * sizeof(char));
    memcpy(NVDavion->MODE, "LANDING", (strlen("LANDING") + 1) * sizeof(char));
  }

  NVDavion->avion = mon_avion;

  if (mon_avion_ad == NULL) return NVDavion;
  else
  {
    AVION_AD *avion_ad_temp = mon_avion_ad;

    // Recherche du dernier élément de la liste actuelle
    while (avion_ad_temp->suivant != NULL) avion_ad_temp = avion_ad_temp->suivant;

    // Affectation du nouvel avion à la liste
    avion_ad_temp->suivant = NVDavion;
  }

  return mon_avion_ad;
}

AVION_AD *suppression_avion_ad(AVION_AD *mon_avion_ad, char *IDENTIFIANT)
{
    if(mon_avion_ad==NULL) return NULL;

    AVION_AD *courant = mon_avion_ad;
    AVION_AD *precedant = mon_avion_ad;
    char convertion_saisie[10];
    int a=0;

    while(courant != NULL)
    {
      a = verification_id(courant->avion->identifiant, IDENTIFIANT, convertion_saisie);
        if(a==12 || strcmp(IDENTIFIANT, courant->avion->nom) == 0) //12 correspond à la taille du tableau contenant l'identifiant
        {
            AVION_AD *successeur = courant->suivant;
            if(courant==mon_avion_ad) mon_avion_ad = successeur;
 
            else precedant->suivant = successeur;
            courant->avion = suppression_avion(courant->avion, IDENTIFIANT);
            free(courant);
            courant = successeur;
        }
        else
        {
            precedant = courant;
            courant = courant->suivant;
        }
    }
    return mon_avion_ad;
}

int affichage_avion_ad7(AVION_AD *mon_avion, char *NOM, int x) //Fonction utilisée pour l'affichage du mode 7
{
  int y = 34;
  if (mon_avion == NULL) return 0;
  else
  {
    AVION_AD *avion_ad_temp = mon_avion; 
    while(avion_ad_temp != NULL){
      if (strcmp(NOM, avion_ad_temp->avion->nom)==0){
          affichage_avion(avion_ad_temp->avion, x, y);
          printf("\033[%d;%dH", x, y+105); printf("%02d:%02d", avion_ad_temp->HORAIRE.H, avion_ad_temp->HORAIRE.M);
          printf("\033[%d;%dH", x, y+130); printf("%s\n", avion_ad_temp->MODE);
          x=x+2;
        }
        avion_ad_temp = avion_ad_temp->suivant;
      }
    }
  return x;
}

int affichage_avion_ad(AVION_AD *mon_avion)
{
  int x=9, y = 34;

  if (mon_avion == NULL) return 0;
  else
  {
    AVION_AD *avion_ad_temp = mon_avion; 
    while(avion_ad_temp != NULL)
    {
      affichage_avion(avion_ad_temp->avion, x, y);
      printf("\033[%d;%dH", x, y+105); printf("%02d:%02d", avion_ad_temp->HORAIRE.H, avion_ad_temp->HORAIRE.M); 
      printf("\033[%d;%dH", x, y+130); printf("%s\n", avion_ad_temp->MODE);
      x=x+2;
      avion_ad_temp = avion_ad_temp->suivant;
    }
  }

  return 0;
}

AVION_AD *initialisation_avion_ad(AVION_AD *mon_avion_ad, AVION *mon_avion, int debut, int fin, int Amode)
{
  if (debut == fin) return 0;
  else
  {
      mon_avion_ad = ajout_avion_ad(mon_avion_ad, mon_avion, NULL, 0);
      initialisation_avion_ad(mon_avion_ad, mon_avion->suivant, debut+1, fin, Amode);
  }


  //Mode de L'avion
  AVION_AD *avion_ad_temp = mon_avion_ad;

  while(avion_ad_temp != NULL)
  {
    if (Amode==1)
    {
      avion_ad_temp->MODE = malloc((strlen("TAKEOFF") + 1) * sizeof(char));
      memcpy(avion_ad_temp->MODE, "TAKEOFF", (strlen("TAKEOFF") + 1) * sizeof(char));
      avion_ad_temp->avion->carburant = 100;
    }
    else if (Amode==2)
    {
      avion_ad_temp->MODE = malloc((strlen("LANDING") + 1) * sizeof(char));
      memcpy(avion_ad_temp->MODE, "LANDING", (strlen("LANDING") + 1) * sizeof(char));
    }

    avion_ad_temp = avion_ad_temp->suivant;
  }
  return mon_avion_ad;
}

AVION_AD *recuperation_avion_a_deplacer(AVION_AD *mon_avion_ad, char *IDENTIFIANT)
{
  AVION_AD *avion_ad_temp=mon_avion_ad, *NV_AD_avion=NULL;

  if (avion_ad_temp==NULL) return 0;
  else{
    int ok;
    char convertion_saisie[10];
    AVION *NV_avion=NULL;

    while(avion_ad_temp!=NULL){
      ok=verification_id(avion_ad_temp->avion->identifiant, IDENTIFIANT, convertion_saisie);
      if (ok==12){
        NV_avion=ajout_avion(NV_avion, NULL, avion_ad_temp->avion->nom, 1); 
        NV_avion->identifiant=avion_ad_temp->avion->identifiant; 
        NV_avion->carburant=avion_ad_temp->avion->carburant; 

        NV_AD_avion=ajout_avion_ad(NV_AD_avion, NV_avion, avion_ad_temp->avion->nom, 1);
        NV_AD_avion->HORAIRE=avion_ad_temp->HORAIRE;
        NV_AD_avion->MODE=avion_ad_temp->MODE;
      }
      avion_ad_temp=avion_ad_temp->suivant;
    }
  }
  return NV_AD_avion;
}

AVION_AD *insertion_en_tete(AVION_AD *mon_avion_ad, AVION_AD *avion_recuperer)
{
  avion_recuperer->suivant = mon_avion_ad;
  return avion_recuperer;
}


TEMP *LE_TEMPS(TEMP *mon_temps, AVION_AD *mon_avion) //fonction permettant d'atteindre l'heure de décollage 
{                                                   //ou d'atterrissage du prochain avion sur la liste.
  int h,m,i, diff_temp;

  diff_temp=mon_avion->HORAIRE.H - mon_temps->H;

  if (diff_temp==0) return mon_temps;
  else{
    for (h = mon_temps->H; h < 24; h++)
    {
      if (h==24) h=0;

      for (m = mon_temps->M; m < 60; m++)
      {
        for (i = 0; i < 55999999; i++)
        {
          if(diff_temp==1) { i=i+2; i=i-2; }
          else if(diff_temp>1 && diff_temp<=6) i=i+15;
          else i=i+20;

          if(h==mon_avion->HORAIRE.H && m==mon_avion->HORAIRE.M) goto retour_temp;
        }
      }
    m=0;
    }
  }  
  retour_temp :
  return mon_temps;
}

TEMP *initialisation_temps(TEMP *mon_temps)
{
  mon_temps=malloc(sizeof(TEMP));
  mon_temps->H=0; mon_temps->M=0; 
  return mon_temps;
}

void saisie_informations_fichier(AVION_AD *mon_avion)
{
  FILE *fichier = fopen("log.txt", "a");

  if (fichier != NULL){
    fprintf(fichier, "%s", "La piste a ete utilisee par un avion de la compagnie ");
    fprintf(fichier, "%s a %02d:%02d.
", mon_avion->avion->nom, mon_avion->HORAIRE.H, mon_avion->HORAIRE.M);
  }
  else{
    printf("Ouverture du fichier impossible.\n");
    exit(-1);
  }
  fclose(fichier);
}

//Fonction de gestion de priorité 

/*AVION_AD *gestion_priorite(AVION_AD *AVDecollage, AVION_AD *AVAtterrissage, TEMP *mon_temps, COMPAGNIE *Blacklist)
{
  AVION *NV_avion=NULL; AVION_AD *Avion_AD=NULL;
  if (AVDecollage==NULL && AVAtterrissage==NULL) return 0;
  else{
    if ((AVAtterrissage->HORAIRE.H<=AVAtterrissage->suivant->HORAIRE.H) && (AVAtterrissage->HORAIRE.M<=AVAtterrissage->suivant->HORAIRE.M)){
      if (AVAtterrissage->avion->carburant<=AVAtterrissage->suivant->avion->carburant){
        NV_avion=ajout_avion(NV_avion, NULL, AVAtterrissage->avion->nom, 1); 
        NV_avion->identifiant=AVAtterrissage->avion->identifiant; 
        NV_avion->carburant=AVAtterrissage->avion->carburant; 

        Avion_AD=ajout_avion_ad(Avion_AD, NV_avion, AVAtterrissage->avion->nom, 1);
        Avion_AD->HORAIRE=AVAtterrissage->HORAIRE;
        Avion_AD->MODE=AVAtterrissage->MODE;
      }
      else{
        NV_avion=ajout_avion(NV_avion, NULL, AVAtterrissage->suivant->avion->nom, 1); 
        NV_avion->identifiant=AVAtterrissage->suivant->avion->identifiant; 
        NV_avion->carburant=AVAtterrissage->suivant->avion->carburant; 

        Avion_AD=ajout_avion_ad(Avion_AD, NV_avion, AVAtterrissage->suivant->avion->nom, 1);
        Avion_AD->HORAIRE=AVAtterrissage->suivant->HORAIRE;
        Avion_AD->MODE=AVAtterrissage->suivant->MODE;
      }

      if (((AVAtterrissage->HORAIRE.H<=AVDecollage->HORAIRE.H) && (AVAtterrissage->HORAIRE.M<=AVDecollage->HORAIRE.M)) && ((AVAtterrissage->avion->carburant<40)||strcmp(AVAtterrissage->avion->nom, Blacklist->nom)==0)){
        NV_avion=ajout_avion(NV_avion, NULL, AVAtterrissage->avion->nom, 1); 
        NV_avion->identifiant=AVAtterrissage->avion->identifiant; 
        NV_avion->carburant=AVAtterrissage->avion->carburant; 

        Avion_AD=ajout_avion_ad(Avion_AD, NV_avion, AVAtterrissage->avion->nom, 1);
        Avion_AD->HORAIRE=AVAtterrissage->HORAIRE;
        Avion_AD->MODE=AVAtterrissage->MODE;
      }
      else{
        NV_avion=ajout_avion(NV_avion, NULL, AVDecollage->avion->nom, 1); 
        NV_avion->identifiant=AVDecollage->avion->identifiant; 
        NV_avion->carburant=AVDecollage->avion->carburant; 

        Avion_AD=ajout_avion_ad(Avion_AD, NV_avion, AVDecollage->avion->nom, 1);
        Avion_AD->HORAIRE=AVDecollage->HORAIRE;
        Avion_AD->MODE=AVDecollage->MODE;
      }

      gestion_priorite(AVDecollage, AVAtterrissage->suivant, mon_temps, Blacklist);
    }
  }
  return Avion_AD;
}*/