//Définition des structures et listes chaînées nécessaires au bon fonctionnement de l'aéroport 

//liste des avions de la compagnie
typedef struct avion AVION;
struct avion{
	int *identifiant;
	int carburant;
	char *nom; 
	AVION * suivant;	
};

//compagnies de l'aéroport
typedef struct compagnie_aerienne COMPAGNIE;
struct compagnie_aerienne{
	char *nom;
	char *acronyme; //acronyme de royal air maroc = RAM
	COMPAGNIE * suivant;
};

// structure contenant le temps
typedef struct {
	int H;
	int M;
}TEMP;

// avions en attente d'atterissage
typedef struct avion_decollage_atterrissage AVION_AD;
struct avion_decollage_atterrissage{
	AVION *avion;
	TEMP HORAIRE;
	char *MODE;
	AVION_AD * suivant;
};

int METEO();
int CARBURANT(int i);
int *avion_id(int *identifiant);
int verification_id(int *identifiant, char *saisie, char *convertion_saisie);
int SAISIE_CHOIX(int choix, int BON);

void saisie_informations_fichier(AVION_AD *mon_avion);

COMPAGNIE *ajout_compagnie(COMPAGNIE *ma_compagnie, char *NOM, char *ACRONYME);
COMPAGNIE *suppression_compagnie(COMPAGNIE *ma_compagnie, char *NOM);
COMPAGNIE *initialisation_compagnie(COMPAGNIE *ma_compagnie);
int affichage_compagnie(COMPAGNIE *ma_compagnie);


AVION *ajout_avion(AVION *mon_avion, COMPAGNIE *ma_compagnie, char *NOM, int mode);
AVION *suppression_avion(AVION *mon_avion, char *IDENTIFIANT);
AVION *initialisation_avion(AVION *mon_avion, COMPAGNIE *ma_compagnie);
int affichage_avion(AVION *mon_avion, int x, int y);

AVION_AD *ajout_avion_ad(AVION_AD *mon_avion_ad, AVION *mon_avion, char *NOM, int mode);
AVION_AD *suppression_avion_ad(AVION_AD *mon_avion_ad, char *IDENTIFIANT);
AVION_AD *initialisation_avion_ad(AVION_AD *mon_avion_ad, AVION *mon_avion, int debut, int fin, int Amode);
AVION_AD *recuperation_avion_a_deplacer(AVION_AD *mon_avion_ad, char *IDENTIFIANT);
AVION_AD *insertion_en_tete(AVION_AD *mon_avion_ad, AVION_AD *avion_recuperer);
int affichage_avion_ad7(AVION_AD *mon_avion, char *NOM, int x);
int affichage_avion_ad(AVION_AD *mon_avion);

TEMP *LE_TEMPS(TEMP *mon_temps, AVION_AD *mon_avion);
TEMP *initialisation_temps(TEMP *mon_temps);