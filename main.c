#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include "avion.h"



int main()
{
	srand(time(NULL));

	int choix=0, BON=0, aleatoire=0, i=0, ok=-1, ok2=0, choix2=-1, c=0, x=0, meteo=0;
	COMPAGNIE *Compagnies=NULL, *Compagnies_temp=NULL, *Blacklist=NULL;
	AVION *Avions=NULL, *Avion_temp=NULL;
	AVION_AD *AVDecollage=NULL, *AVAtterrissage=NULL, *AV_temp=NULL;
	char NOM[50]={0}, CONVERTION_SAISIE_ID[10]={0}, ACRONYME[50]={0};

	aleatoire = CARBURANT(14); //Variable définissant le nombre d'avions dans les listes de décollage et d'atterrissage.

	//Initialisation des différentes listes
	Compagnies = initialisation_compagnie(Compagnies);
	Avions = initialisation_avion(Avions, Compagnies);
	AVDecollage = initialisation_avion_ad(AVDecollage, Avions, 0, aleatoire, 1);
	Avion_temp=Avions;	while(i != aleatoire){	Avion_temp = Avion_temp->suivant;	i++;}//Mise à jour de "Avions" pour la création de la liste d'atterrissage.
	AVAtterrissage = initialisation_avion_ad(AVAtterrissage, Avion_temp, aleatoire, 14, 2); Avion_temp=NULL;

	do
	{
		system("clear && cat menu_principal.txt");
		meteo=METEO();
		choix = SAISIE_CHOIX(choix, BON);

		switch(choix)
		{
			case 1 :
					do{
						ok=-1;
						system("clear && cat add_airplanes.txt"); 
						affichage_avion_ad(AVDecollage);
						printf("\033[%d;%dH", 45, 118);
						scanf("%[^\n]%*c", NOM);
						Compagnies_temp=Compagnies; while(Compagnies_temp!=NULL){ if(strcmp(NOM, Compagnies_temp->nom)==0) {ok = 1;} Compagnies_temp=Compagnies_temp->suivant;}	Compagnies_temp=NULL;		
						if (ok==1){
							Avion_temp=ajout_avion(Avion_temp, NULL, NOM, 1);
							AVDecollage=ajout_avion_ad(AVDecollage, Avion_temp, NOM, 1);
							Avion_temp=NULL;
							sleep(0.5); system("clear && cat delete_airplanes.txt"); affichage_avion_ad(AVDecollage); sleep(1); ok=0; 
						}
						else{
							printf("\033[%d;%dH", 47, 97);
							printf("Company not present in the airport. Enter a new name.\n");
							sleep(2);
						}
					}while(ok!=0);
				break;
			case 2 :
					do
					{
						ok=-1;
						system("clear && cat add_airplanes.txt"); 
						affichage_avion_ad(AVAtterrissage);
						printf("\033[%d;%dH", 45, 118);
						scanf("%[^\n]%*c", NOM);
						Compagnies_temp=Compagnies; while(Compagnies_temp!=NULL){ if(strcmp(NOM, Compagnies_temp->nom)==0) {ok = 1;} Compagnies_temp=Compagnies_temp->suivant;}	Compagnies_temp=NULL;		
						if (ok==1){
							Avion_temp=ajout_avion(Avion_temp, NULL, NOM, 2);
							AVAtterrissage=ajout_avion_ad(AVAtterrissage, Avion_temp, NOM, 2);
							Avion_temp=NULL;
							sleep(0.5); system("clear && cat delete_airplanes.txt"); affichage_avion_ad(AVAtterrissage); sleep(1); ok=0;
						}
						else{
							printf("\033[%d;%dH", 47, 97);
							printf("Company not present in the airport. Enter a new name.\n");
							sleep(2);
						}
					}while (ok!=0);
				break;
			case 3 :
					do
					{
						ok=-1;
						if (AVDecollage==NULL)
						{
							printf("\033[%d;%dH", 46, 7); printf("Empty list. Cannot delete a plane.\n");
							sleep(2);
							printf("\033[%d;%dH", 46, 7); printf("                                    ");
						}
						else{
							system("clear && cat delete_airplanes.txt"); 
							affichage_avion_ad(AVDecollage);
							printf("\033[%d;%dH", 45, 118);
							scanf("%[^\n]%*c", NOM);
							AV_temp=AVDecollage;
							while(AV_temp!=NULL){
								ok2 = verification_id(AV_temp->avion->identifiant, NOM, CONVERTION_SAISIE_ID);
								if (ok2==12) ok=1;
								AV_temp=AV_temp->suivant;
							}
							AV_temp=NULL;
							if (ok==1){
								AVDecollage=suppression_avion_ad(AVDecollage, NOM); 
								sleep(0.5); system("clear && cat delete_airplanes.txt"); affichage_avion_ad(AVDecollage); sleep(1); ok=0;
							}
							else{
								printf("\033[%d;%dH", 47, 97);
								printf("Plane not present in the airport. Enter a new username.\n");
								sleep(2);
							}
						}
					} while (ok!=0);
				break;
			case 4 :
					do
					{
						ok=-1;
						if (AVAtterrissage==NULL)
						{
							printf("\033[%d;%dH", 46, 7); printf("Empty list. Cannot delete a plane.\n");
							sleep(2);
							printf("\033[%d;%dH", 46, 7); printf("                                    ");
						}
						else{
							system("clear && cat delete_airplanes.txt"); 
							affichage_avion_ad(AVAtterrissage);
							printf("\033[%d;%dH", 45, 118);
							scanf("%[^\n]%*c", NOM);
							AV_temp=AVAtterrissage;
							while(AV_temp!=NULL){
								ok2 = verification_id(AV_temp->avion->identifiant, NOM, CONVERTION_SAISIE_ID);
								if (ok2==12) ok=1;
								AV_temp=AV_temp->suivant;
							}
							AV_temp=NULL;
							if (ok==1){
								AVAtterrissage=suppression_avion_ad(AVAtterrissage, NOM); 
								sleep(0.5); system("clear && cat delete_airplanes.txt"); affichage_avion_ad(AVAtterrissage); sleep(1); ok=0;
							}
							else{
								printf("\033[%d;%dH", 47, 97);
								printf("Plane not present in the airport. Enter a new username.\n");
								sleep(2);
							}
						}
					} while (ok!=0);
				break;
			case 5 :
					do
					{
						ok=-1;
						if (AVAtterrissage==NULL)
						{
							printf("\033[%d;%dH", 46, 7); printf("Empty list. Cannot delete a plane.\n");
							sleep(2);
							printf("\033[%d;%dH", 46, 7); printf("                                    ");
						}
						else{
							system("clear && cat delete_airplanes.txt"); 
							affichage_avion_ad(AVAtterrissage);
							printf("\033[%d;%dH", 45, 118);
							scanf("%[^\n]%*c", NOM);
							AV_temp=AVAtterrissage;
							while(AV_temp!=NULL){
								ok2 = verification_id(AV_temp->avion->identifiant, NOM, CONVERTION_SAISIE_ID);
								if (ok2==12) ok=1;
								AV_temp=AV_temp->suivant;
							}
							AV_temp=NULL;
							if (ok==1){
								AV_temp=recuperation_avion_a_deplacer(AVAtterrissage, NOM);
								AVAtterrissage=suppression_avion_ad(AVAtterrissage, NOM);
								AVAtterrissage=insertion_en_tete(AVAtterrissage, AV_temp); 
								sleep(0.5); system("clear && cat delete_airplanes.txt"); affichage_avion_ad(AVAtterrissage); sleep(1); ok=0;
							}
							else{
								printf("\033[%d;%dH", 47, 97);
								printf("Plane not present in the airport. Enter a new username.\n");
								sleep(2); 
							}
						}
					} while (ok!=0);
				break;
			case 6 :
					do
					{
						ok=-1;
						if (Compagnies==NULL)
						{
							printf("\033[%d;%dH", 46, 7); printf("Empty list. Cannot delete a Company.\n");
							sleep(2);
							printf("\033[%d;%dH", 46, 7); printf("                                      ");
						}
						else{
							system("clear && cat display_company.txt"); 
							affichage_compagnie(Compagnies);
							printf("\033[%d;%dH", 45, 98);
							scanf("%[^\n]%*c", NOM);
							Compagnies_temp=Compagnies; 
							while(Compagnies_temp!=NULL){
								if(strcmp(NOM, Compagnies_temp->nom)==0) {ok=1; Blacklist=ajout_compagnie(Blacklist, NOM, Compagnies_temp->acronyme);}
								Compagnies_temp=Compagnies_temp->suivant;
							}
							Compagnies_temp=NULL;		
							if (ok==1){
								AVDecollage=suppression_avion_ad(AVDecollage, NOM);
								Compagnies=suppression_compagnie(Compagnies, NOM);
								sleep(1); system("clear && cat blacklist.txt"); affichage_compagnie(Blacklist); ok=0;

								while(choix2!=0)
				   				{
				     				printf("\033[%d;%dH", 45, 49);
				        			scanf("%d", &choix2);
									while ((c=getchar()) != '\n' && c != EOF) {
									system("clear && cat blacklist.txt");
									affichage_compagnie(Blacklist);
									printf("\033[%d;%dH", 45, 49);
									}
									if(choix2!=0) {
									system("clear && cat blacklist.txt");
									affichage_compagnie(Blacklist);
									printf("\033[%d;%dH", 45, 49);
				        			}
				    			}
							}
							else{
								printf("\033[%d;%dH", 47, 97);
								printf("Company not present in the airport. Enter a new name.\n");
								sleep(2);
							}
						}
					} while (ok!=0);
				break;
			case 7 :
					do
					{
						choix2=-1;
						if(Compagnies==NULL)
						{
							printf("\033[%d;%dH", 46, 7); printf("Empty list. Cannot display the characteristics of a Company.\n");
							sleep(2);
							printf("\033[%d;%dH", 46, 7); printf("                                                              ");
						}
						else{
							system("clear && cat comp.txt");
							affichage_compagnie(Compagnies); 
							 printf("\033[%d;%dH", 46, 66);
							scanf("%[^\n]%*c", NOM);
							Compagnies_temp=Compagnies; 
							while(Compagnies_temp!=NULL){
								if(strcmp(NOM, Compagnies_temp->nom)==0) ok = 1;
								Compagnies_temp=Compagnies_temp->suivant;
							}
							Compagnies_temp=NULL;		
							if (ok==1){
								system("clear && cat caracteristique.txt"); 
								x=affichage_avion_ad7(AVDecollage, NOM, 9);
								affichage_avion_ad7(AVAtterrissage, NOM, x);
								ok=0;
								while(choix2!=0)
				   				{
				     				printf("\033[%d;%dH", 45, 49);
				        			scanf("%d", &choix2);
									while ((c=getchar()) != '\n' && c != EOF) {
										system("clear && cat caracteristique.txt");
										x=affichage_avion_ad7(AVDecollage, NOM, 9);
										affichage_avion_ad7(AVAtterrissage, NOM, x);
										printf("\033[%d;%dH", 45, 49);
									}
									if(choix2!=0) {
										system("clear && cat caracteristique.txt");
										x=affichage_avion_ad7(AVDecollage, NOM, 9);
										affichage_avion_ad7(AVAtterrissage, NOM, x);
										printf("\033[%d;%dH", 45, 49);
				        			}
				    			}
							}
							else{
								printf("\033[%d;%dH", 46, 97);
								printf("Company not present in the airport. Enter a new name.\n");
								sleep(2);
							}
						}
					} while (choix2!=0);
				break;
			case 8 :
					ok=-1;
					if (AVDecollage==NULL)
					{
						printf("\033[%d;%dH", 46, 7); printf("Empty list. No plane to display.\n");
						sleep(2);
						printf("\033[%d;%dH", 46, 7); printf("                                     ");
					}
					else{
						system("clear && cat display_airplane.txt"); 
						printf("\033[%d;%dH", 45, 118);
						affichage_avion_ad(AVDecollage);
						while(choix2!=0){
		     				printf("\033[%d;%dH", 45, 49);
		        			scanf("%d", &choix2);
							while ((c=getchar()) != '\n' && c != EOF) {
								system("clear && cat display_airplane.txt");
								affichage_avion_ad(AVDecollage);
								printf("\033[%d;%dH", 45, 49);
							}
							if(choix2!=0) {
								system("clear && cat display_airplane.txt");
								affichage_avion_ad(AVDecollage);
								printf("\033[%d;%dH", 45, 49);
		        			}
		    			}
		    			choix2=-1;
		    		}
				break;
			case 9 :
					if (AVAtterrissage==NULL){
					printf("\033[%d;%dH", 46, 7); printf("Empty list. No plane to display.\n");
					sleep(2);
					printf("\033[%d;%dH", 46, 7); printf("                                  ");
					}
					else{
						system("clear && cat display_airplane.txt"); 
						printf("\033[%d;%dH", 45, 118);
						affichage_avion_ad(AVAtterrissage);
						while(choix2!=0){
		     				printf("\033[%d;%dH", 45, 49);
		        			scanf("%d", &choix2);
							while ((c=getchar()) != '\n' && c != EOF){
								system("clear && cat display_airplane.txt");
								affichage_avion_ad(AVAtterrissage);
								printf("\033[%d;%dH", 45, 49);
							}
							if(choix2!=0){
								system("clear && cat display_airplane.txt");
								affichage_avion_ad(AVAtterrissage);
								printf("\033[%d;%dH", 45, 49);
		        			}
		    			}
	    			choix2=-1;
					}
				break;
			case 10:
					ok=-1;
					system("clear && cat comp2.txt"); 
					affichage_compagnie(Compagnies);
					printf("\033[%d;%dH", 46, 45);
		        	scanf("%[^\n]%*c", NOM);
					Compagnies_temp=Compagnies; while(Compagnies_temp!=NULL){ if(strcmp(NOM, Compagnies_temp->nom)==0) {ok=1;} Compagnies_temp=Compagnies_temp->suivant;}	Compagnies_temp=NULL;
					if (ok==1)
					{
						printf("\033[%d;%dH", 44, 102); printf("Company present in the airport. Return to principal menu.\n");
						sleep(2);
					}
					else{
						printf("\033[%d;%dH", 46, 147);
						scanf("%3s", ACRONYME);
						Compagnies=ajout_compagnie(Compagnies, NOM, ACRONYME);
						sleep(0.5); ok=0; 
					}	        	
				break;
			case 11:
					system("clear && cat notice.txt"); 
					while(choix2!=0)
	   				{
	     				printf("\033[%d;%dH", 45, 49);
	        			scanf("%d", &choix2);
						while ((c=getchar()) != '\n' && c != EOF) {
							system("clear && cat notice.txt");
						}
						if(choix2!=0) {
							system("clear && cat notice.txt");
	        			}
	    			}	
	    			choix2=-1;						        	
				break;
			case 12:
					system("clear");
		        	return 0;
				break;

		}
	} while (choix!=0);

	return 0;
}