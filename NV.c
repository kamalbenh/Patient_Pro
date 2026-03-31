#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<string.h>
#include<windows.h>
typedef struct{
 int JOUR;
 int MOIS;
 int ANNEE;
}DATE_PAT;
typedef struct{
 char *NOM_P;
 char *PRENOM_P;
 DATE_PAT DATE_NAISS;
 char *SEXE;
 char GS[4];
 char CIN[9];
 char NUMTEL[11];
 int NBR_VISIT;
 char **MALADIE;
 char ADRESSE[80];
 int NBR_MALADIE;
 int AGE;
 char **ALERGIE;
 int NBR_ALERGIE;
 char PROBLEME[40];
 float POIDS;
 int HAUTEUR;
}INFO;
typedef struct PATIENT{
  INFO DATA;
  struct PATIENT *PAT_PREV;
  struct PATIENT *PAT_NEXT;
}PATIENT;
void sauvegarder_patient_fichier(PATIENT *malade) {
    FILE *fichier = fopen("patients.txt", "a");
    if (!fichier) {
        printf("Erreur ouverture fichier patients.txt\n");
        return;
    }

    fprintf(fichier, "%s %s %s %d/%d/%d %d %s %s %s %s %.2f %d %d ",
            malade->DATA.NOM_P,
            malade->DATA.PRENOM_P,
            malade->DATA.CIN,
            malade->DATA.DATE_NAISS.JOUR,
            malade->DATA.DATE_NAISS.MOIS,
            malade->DATA.DATE_NAISS.ANNEE,
            malade->DATA.AGE,
            malade->DATA.SEXE,
            malade->DATA.GS,
            malade->DATA.NUMTEL + 1,
            malade->DATA.ADRESSE,
            malade->DATA.POIDS,
            malade->DATA.HAUTEUR,
            malade->DATA.NBR_VISIT);

    for (int i = 0; i < malade->DATA.NBR_MALADIE; i++)
        fprintf(fichier, "%s%s", malade->DATA.MALADIE[i], i < malade->DATA.NBR_MALADIE - 1 ? ";" : " ");

    if (malade->DATA.ALERGIE != NULL) {
        for (int i = 0; i < malade->DATA.NBR_ALERGIE; i++)
            fprintf(fichier, "%s%s", malade->DATA.ALERGIE[i], i < malade->DATA.NBR_ALERGIE - 1 ? ";" : " ");
    } else fprintf(fichier, "Aucun ");

    fprintf(fichier, "%s\n", malade->DATA.PROBLEME);
    fclose(fichier);
}

void lire_patients_fichier() {
    FILE *fichier = fopen("patients.txt", "r");
    if (!fichier) {
        printf("Aucun fichier patients.txt trouvé.\n");
        return;
    }

    char ligne[500];
    printf("\n===== Liste des patients (fichier) =====\n");

    while (fgets(ligne, sizeof(ligne), fichier)) {
        char nom[50], prenom[50], cin[10], sexe[10], gs[5], numtel[20], adresse[50], probleme[50];
        int jour, mois, annee, age, hauteur, nb_visites;
        float poids;
        char maladies[200], allergies[200];

        int lu = sscanf(ligne, "%s %s %s %d/%d/%d %d %s %s %s %s %f %d %d",
                        nom, prenom, cin, &jour, &mois, &annee, &age, sexe, gs, numtel,
                        adresse, &poids, &hauteur, &nb_visites);
        if (lu != 14) continue;

        char *ptr = ligne;
        for (int i = 0; i < 14; i++) {
            ptr = strchr(ptr, ' ');
            if (!ptr) break;
            ptr++;
        }
        if (!ptr) continue;

        sscanf(ptr, "%s %s %s", maladies, allergies, probleme);

        printf("\nNom: %s\nPrénom: %s\nCIN: %s\nDate: %d/%d/%d\nAge: %d\nSexe: %s\nGS: %s\nTel: %s\nAdresse: %s\nPoids: %.2f kg\nHauteur: %d cm\nVisites: %d\n",
               nom, prenom, cin, jour, mois, annee, age, sexe, gs, numtel, adresse, poids, hauteur, nb_visites);

        printf("Maladies: ");
        char maladies_copy[200]; strcpy(maladies_copy, maladies);
        char *tok = strtok(maladies_copy, ";");
        while (tok) { printf("%s ", tok); tok = strtok(NULL, ";"); }
        printf("\nAllergies: ");
        char allergies_copy[200]; strcpy(allergies_copy, allergies);
        tok = strtok(allergies_copy, ";");
        while (tok) { printf("%s ", tok); tok = strtok(NULL, ";"); }
        printf("\nProblème: %s\n", probleme);
    }
    fclose(fichier);
}
void vider_fichier() {
    FILE *fichier = fopen("patients.txt", "w");
    if (fichier) {
        fclose(fichier);
        printf("Fichier patients.txt vidé.\n");
    }
}
void reecrire_fichier(PATIENT *tete) {
    FILE *fichier = fopen("patients.txt", "w");
    if (!fichier) {
        printf("Erreur ouverture fichier patients.txt\n");
        return;
    }

    PATIENT *malade = tete;
    while (malade) {
        fprintf(fichier, "%s %s %s %d/%d/%d %d %s %s %s %s %.2f %d %d ",
                malade->DATA.NOM_P, malade->DATA.PRENOM_P, malade->DATA.CIN,
                malade->DATA.DATE_NAISS.JOUR, malade->DATA.DATE_NAISS.MOIS, malade->DATA.DATE_NAISS.ANNEE,
                malade->DATA.AGE, malade->DATA.SEXE, malade->DATA.GS, malade->DATA.NUMTEL +1,
                malade->DATA.ADRESSE, malade->DATA.POIDS, malade->DATA.HAUTEUR, malade->DATA.NBR_VISIT);

        for (int i = 0; i < malade->DATA.NBR_MALADIE; i++)
            fprintf(fichier, "%s%s", malade->DATA.MALADIE[i], i < malade->DATA.NBR_MALADIE -1 ? ";" : " ");

        if (malade->DATA.ALERGIE != NULL) {
            for (int i = 0; i < malade->DATA.NBR_ALERGIE; i++)
                fprintf(fichier, "%s%s", malade->DATA.ALERGIE[i], i < malade->DATA.NBR_ALERGIE -1 ? ";" : " ");
        } else fprintf(fichier, "Aucun ");

        fprintf(fichier, "%s\n", malade->DATA.PROBLEME);
        malade = malade->PAT_NEXT;
    }
    fclose(fichier);
}
int JOUR( int MOIS , int ANNEE ){
 int JOUR;
  switch( MOIS ){
    case 1 : do{
                printf("saisir le jour : ") ;
                scanf("%d",&JOUR) ;
             }while( JOUR < 1 || JOUR > 31 ) ;
             break ;
    case 2 : if( ( ANNEE % 4 == 0 && ANNEE % 100 != 0) || ( ANNEE % 4 == 0 && ANNEE % 100 == 0 && ANNEE % 400 == 0 ) ){
              do{
                 printf("saisir le jour : ") ;
                 scanf("%d",&JOUR) ;
              }while( JOUR < 1 || JOUR > 29 ) ;
             }
             else{
              do{
                 printf("saisir le jour : ") ;
                 scanf("%d",&JOUR) ;
              }while( JOUR < 1 || JOUR > 28 ) ;
            }
            break ;
    case 3 : do{
                printf("saisir le jour : ") ;
                scanf("%d",&JOUR) ;
             }while( JOUR < 1 || JOUR > 31 ) ;
             break ;
    case 4 : do{
                printf("saisir le jour : ") ;
                scanf("%d",&JOUR) ;
             }while( JOUR < 1 || JOUR > 30 ) ;
             break ;
    case 5 : do{
                printf("saisir le jour : ") ;
                scanf("%d",&JOUR) ;
             }while( JOUR < 1 || JOUR > 31 ) ;
             break ;
    case 6 : do{
                printf("saisir le jour : ") ;
                scanf("%d",&JOUR) ;
             }while( JOUR < 1 || JOUR > 30 ) ;
             break ;
    case 7 : do{
                printf("saisir le jour : ") ;
                scanf("%d",&JOUR) ;
             }while( JOUR < 1 || JOUR > 31 ) ;
             break ;
    case 8 : do{
                printf("saisir le jour : ") ;
                scanf("%d",&JOUR) ;
             }while( JOUR < 1 || JOUR > 31 ) ;
             break ;
    case 9: do{
               printf("saisir le jour : ") ;
               scanf("%d",&JOUR) ;
            }while( JOUR < 1 || JOUR > 30 ) ;
            break ;
    case 10 : do{
                 printf("saisir le jour : ") ;
                 scanf("%d",&JOUR) ;
              }while( JOUR < 1 || JOUR > 31 ) ;
              break ;
    case 11 : do{
                 printf("saisir le jour : ") ;
                 scanf("%d",&JOUR) ;
              }while( JOUR < 1 || JOUR > 30 ) ;
              break ;
    case 12 : do{
                 printf("saisir le jour : ") ;
                 scanf("%d",&JOUR) ;
              }while( JOUR < 1 || JOUR > 31 ) ;
              break ;
  }
 return JOUR;
}
PATIENT* CREER_PATIENT(){
 PATIENT* MALADE;
 int TAILLE[3], COUNT, SEMICOUNT, I;
  MALADE = (PATIENT*)malloc( sizeof(PATIENT) ) ;
  if( MALADE ){
    MALADE->PAT_PREV = MALADE->PAT_NEXT = NULL ;
    printf("saisir votre probleme : ") ;
    scanf(" %[^\n]",MALADE->DATA.PROBLEME) ;
    do{
       printf("saisir le nombre de maladie chronique : ") ;
       scanf("%d",&MALADE->DATA.NBR_MALADIE) ;
    }while( MALADE->DATA.NBR_MALADIE < 0 ) ;
    for( COUNT = 0 ; COUNT < 3 ; COUNT++ ){
      if( COUNT == 0 ){
        do{
           printf("preciser le nombre de caractere dans le nom : ") ;
           scanf("%d", TAILLE + COUNT ) ;
        }while( *(TAILLE + COUNT) <= 0 );
        (*(TAILLE+COUNT))++ ;
        MALADE->DATA.NOM_P = (char*)malloc( *(TAILLE + COUNT) * sizeof(char) ) ;
      }
      else{
        if( COUNT == 1 ){
          do{
             printf("saisir le nombre de caractere dans le prenom : ") ;
             scanf("%d",TAILLE + COUNT) ;
          }while( *(TAILLE + COUNT) <= 0 );
          (*(TAILLE+COUNT))++ ;
          MALADE->DATA.PRENOM_P = (char*)malloc( *(TAILLE + COUNT) * sizeof(char) ) ;
        }
        else{
          do{
             printf("si vous etes un homme taper 1 sinon taper 0 : ") ;
             scanf("%d",TAILLE+COUNT) ;
          }while( *(TAILLE+COUNT) != 0 && *(TAILLE+COUNT) != 1 ) ;
          MALADE->DATA.SEXE = (char*)malloc( 6 * sizeof(char) ) ;
        }
      }
    }
    if( MALADE->DATA.NOM_P && MALADE->DATA.PRENOM_P && MALADE->DATA.SEXE ){
      printf("saisir le nom : ") ;
      scanf(" %[^\n]",MALADE->DATA.NOM_P) ;
      printf("saisir le prenom : ") ;
      scanf(" %[^\n]",MALADE->DATA.PRENOM_P) ;
      if( *(TAILLE+COUNT-1) == 1 ){
        strcpy(MALADE->DATA.SEXE,"HOMME") ;
      }
      else{
        strcpy(MALADE->DATA.SEXE,"FEMME") ;
      }
      printf("saisir votre CIN : ") ;
      scanf(" %[^\n]",MALADE->DATA.CIN) ;
      do{
        printf("\nsaisir 1 pour A+") ;
        printf("\nsaisir 2 pour A-") ;
        printf("\nsaisir 3 pour B+") ;
        printf("\nsaisir 4 pour B-") ;
        printf("\nsaisir 5 pour AB+") ;
        printf("\nsaisir 6 pour AB-") ;
        printf("\nsaisir 7 pour O+") ;
        printf("\nsaisir 8 pour O-") ;
        printf("\nchoisir un nombre entre 1 et 8 pour indiquer votre groupe sanguin : ") ;
        scanf("%d",&COUNT) ;
      }while( COUNT < 1 || COUNT > 8 ) ;
      switch( COUNT ){
        case 1 : strcpy(MALADE->DATA.GS,"A+") ;
                 break ;
        case 2 : strcpy(MALADE->DATA.GS,"A-") ;
                 break ;
        case 3 : strcpy(MALADE->DATA.GS,"B+") ;
                 break ;
        case 4 : strcpy(MALADE->DATA.GS,"B-") ;
                 break ;
        case 5 : strcpy(MALADE->DATA.GS,"AB+") ;
                 break ;
        case 6 : strcpy(MALADE->DATA.GS,"AB-") ;
                 break ;
        case 7 : strcpy(MALADE->DATA.GS,"O+") ;
                 break ;
        case 8 : strcpy(MALADE->DATA.GS,"O-") ;
                 break ;
      }
      MALADE->DATA.NUMTEL[0] = 0 ;
      printf("saisir votre numero de telephone : \n") ;
      for( COUNT = 1 ; COUNT < 10 ; COUNT++ ){
        do{
           if( COUNT == 1 ){
            do{
              printf("saisir soit 6 soit 7 : ") ;
              scanf(" %c",&MALADE->DATA.NUMTEL[COUNT]) ;
            }while( MALADE->DATA.NUMTEL[COUNT] != '6' && MALADE->DATA.NUMTEL[COUNT] != '7' ) ;
           }
           else{
            printf("saisir un nombre : ") ;
            scanf(" %c",&MALADE->DATA.NUMTEL[COUNT]) ;
           }
        }while( MALADE->DATA.NUMTEL[COUNT] < '0' || MALADE->DATA.NUMTEL[COUNT] > '9' ) ;
      }
      printf("saisir votre adresse : ") ;
      scanf(" %[^\n]",MALADE->DATA.ADRESSE) ;
      do{
         printf("saisir votre age : ") ;
         scanf("%d",&MALADE->DATA.AGE) ;
      }while( MALADE->DATA.AGE <= 0 ) ;
      do{
        printf("saisir l'année de naissance : ") ;
        scanf("%d",&MALADE->DATA.DATE_NAISS.ANNEE);
      }while( MALADE->DATA.DATE_NAISS.ANNEE < 1903 || MALADE->DATA.DATE_NAISS.ANNEE > 2025 );
      do{
        printf("saisir le mois de la naissance : ") ;
        scanf("%d",&MALADE->DATA.DATE_NAISS.MOIS) ;
      }while( MALADE->DATA.DATE_NAISS.MOIS < 1 || MALADE->DATA.DATE_NAISS.MOIS > 12 ) ;
      MALADE->DATA.DATE_NAISS.JOUR = JOUR(MALADE->DATA.DATE_NAISS.MOIS,MALADE->DATA.DATE_NAISS.ANNEE) ;
      do{
         printf("saisir votre poids : ") ;
         scanf("%f",&MALADE->DATA.POIDS) ;
      }while( MALADE->DATA.POIDS <= 0 ) ;
      do{
         printf("saisir votre hauteur en CM : ") ;
         scanf("%d",&MALADE->DATA.HAUTEUR) ;
      }while( MALADE->DATA.HAUTEUR <= 0 ) ;
      MALADE->DATA.NBR_VISIT = 1 ;
      MALADE->DATA.MALADIE = (char**)malloc( MALADE->DATA.NBR_MALADIE * sizeof(char*) ) ;
      printf(" nbr maladie : %d\n",MALADE->DATA.NBR_MALADIE) ;
      if( MALADE->DATA.MALADIE ){
          for( COUNT = 0 ; COUNT < MALADE->DATA.NBR_MALADIE ; COUNT++ ){
            do{
               printf("saisir le nombre de caracteres dans la maladie chronique %d : ",COUNT+1) ;
               scanf("%d",&I) ;
            }while( I <= 0 ) ;
            I++ ;
            *( MALADE->DATA.MALADIE + COUNT ) = (char*)malloc( I * sizeof(char) ) ;
            if( *( MALADE->DATA.MALADIE + COUNT ) ){
              printf("saisir maladie chronique N %d :",COUNT+1) ;
              scanf(" %[^\n]",*(MALADE->DATA.MALADIE + COUNT)) ;
            }
            else{
              for( I = 0 ; I < COUNT ; I++ ){
                free( *(MALADE->DATA.MALADIE + COUNT) ) ;
              }
              free( MALADE->DATA.MALADIE) ;
              goto X;
            }
          }
          do{
            printf("saisir 1 si le patient a des allergie sinon 0 ") ;
            scanf("%d",&COUNT) ;
          }while( COUNT != 1 && COUNT != 0) ;
          if( COUNT == 0 ){
            MALADE->DATA.ALERGIE = NULL ;
            MALADE->DATA.NBR_ALERGIE = 0 ;
          }
          else{
            do{
                printf("saisir le nombre des alergies : ") ;
                scanf("%d",&MALADE->DATA.NBR_ALERGIE) ;
            }while( MALADE->DATA.NBR_ALERGIE <= 0 ) ;
            MALADE->DATA.ALERGIE = (char**)malloc( MALADE->DATA.NBR_ALERGIE * sizeof(char*) ) ;
            if( MALADE->DATA.ALERGIE ){
              for( COUNT = 0 ; COUNT < MALADE->DATA.NBR_ALERGIE ; COUNT++ ){
                 do{
                   printf("saisir le nombre de caracteres dans l'alergie %d : ",COUNT+1) ;
                   scanf("%d",&I) ;
                 }while( I <= 0 ) ;
                 I++ ;
               *( MALADE->DATA.ALERGIE + COUNT) = (char*)malloc( I * sizeof(char) ) ;
               if(*( MALADE->DATA.ALERGIE + COUNT)){
                printf("saisir le nom de l'alergie : ") ;
                scanf(" %[^\n]",*(MALADE->DATA.ALERGIE + COUNT)) ;
               }
               else{
                 for( SEMICOUNT = 0 ; SEMICOUNT < COUNT ; SEMICOUNT++ ){
                  free( *( MALADE->DATA.ALERGIE + SEMICOUNT ) ) ;
                 }
                 free(MALADE->DATA.ALERGIE) ;
                 free(MALADE->DATA.NOM_P) ;
                 free(MALADE->DATA.PRENOM_P) ;
                 free(MALADE->DATA.SEXE) ;
                 for( I = 0 ; I < MALADE->DATA.NBR_MALADIE ; I++ ){
                  free(*(MALADE->DATA.MALADIE + I )) ;
                 }
                 free(MALADE->DATA.MALADIE) ;
                 return NULL ;
               }
              }
            }
            else{
              for( I = 0 ; I < MALADE->DATA.NBR_MALADIE; I++ ){
                free( *(MALADE->DATA.MALADIE + I) ) ;
               }
               free(MALADE->DATA.MALADIE);
               goto X ;
            }
          }
      }
      else{
        goto X;
      }
    }
    else{
     X :free(MALADE->DATA.NOM_P) ;
       free(MALADE->DATA.PRENOM_P) ;
       free(MALADE->DATA.SEXE) ;
       free(MALADE) ;
       MALADE = NULL ;
    }
  }
 return MALADE;
}
PATIENT* PARCOURS( PATIENT *TETE ){
 PATIENT* PARC = NULL;
  if( !(TETE) ){
    return PARC ;
  }
  PARC = TETE ;
  while( PARC->PAT_NEXT ){
    PARC = PARC->PAT_NEXT ;
  }
 return PARC ;
}
PATIENT* PARCOURS_P( PATIENT *TETE ){
 char CIN[9] ;
 PATIENT *MALADE = TETE, *COMALADE;
  do{
     printf("fournir un CIN : ") ;
     scanf(" %[^\n]",CIN) ;
     while( MALADE && strcmp(MALADE->DATA.CIN,CIN) != 0 ){
      MALADE = MALADE->PAT_NEXT ;
     }
  }while( !MALADE ) ;
 return MALADE ;
}
void MODIFICATION( PATIENT *MALADE , int MODIF_TYPE , PATIENT *TETE ){
 char *HELP, HELP1[9];
 bool DET;
 PATIENT *COMALADE;
 int TAILLE, CHOIX, COUNT;
  if( MALADE ){
   switch( MODIF_TYPE ){
     case 1 : do{
                 printf("saisir la nouvelle taille pour le nom : ") ;
                 scanf("%d",&TAILLE) ;
              }while( TAILLE <= 0 ) ;
              HELP = (char*)realloc(MALADE->DATA.NOM_P,( TAILLE + 1 ) * sizeof(char) ) ;
              if( HELP ){
                MALADE->DATA.NOM_P = HELP ;
                printf("saisir le nouveau nom : ") ;
                scanf(" %[^\n]",MALADE->DATA.NOM_P) ;
              }
              else{
                printf("Desolé on ne peut pas modifier le nom") ;
              }
              break ;
     case 2 : do{
                 printf("saisir la nouvelle taille pour le prenom : ") ;
                 scanf("%d",&TAILLE) ;
              }while( TAILLE <= 0 ) ;
              HELP = (char*)realloc(MALADE->DATA.PRENOM_P,(TAILLE+1) * sizeof(char) ) ;
              if( HELP ){
                MALADE->DATA.PRENOM_P = HELP ;
                printf("saisir votre prenom : ") ;
                scanf(" %[^\n]",MALADE->DATA.PRENOM_P) ;
              }
              else{
                printf("Desolé on ne peut pas modifier le prenom") ;
              }
              break ;
     case 3 : do{
                 printf("saisir votre nouveau age : ");
                 scanf("%d",&MALADE->DATA.AGE) ;
              }while( MALADE->DATA.AGE <= 0 ) ;
              break ;
     case 4 :  X : DET = false ;
               printf("saisir votre CIN : ") ;
               scanf(" %[^\n]",HELP1) ;
               COMALADE = TETE ;
               while( COMALADE ){
                if( strcmp(COMALADE->DATA.CIN,HELP1) == 0 ){
                  DET = true ;
                  break ;
                }
                COMALADE = COMALADE->PAT_NEXT ;
               }
               if( DET == true ){
                goto X ;
               }
               else{
                strcpy(MALADE->DATA.CIN,HELP1) ;
               }
               break ;
     case 5 :  printf("saisir votre nouvelle adresse : ") ;
               scanf(" %[^\n]s",MALADE->DATA.ADRESSE);
               break ;
     case 6 :  do{
                  printf("saisir 1 pour modifier l'année : ") ;
                  printf("saisir 2 pour modifier le mois : ") ;
                  printf("saisir 3 pour modifier le jour : ") ;
                  printf("Veulliez saisir votre choix : ") ;
                  scanf("%d",&CHOIX) ;
               }while( CHOIX < 1 || CHOIX > 3 ) ;
               switch( CHOIX ){
                 case 1 : do{
                             printf("saisir la nouvelle année : ") ;
                             scanf("%d",&MALADE->DATA.DATE_NAISS.ANNEE) ;
                          }while( MALADE->DATA.DATE_NAISS.ANNEE < 1903 || MALADE->DATA.DATE_NAISS.ANNEE > 2025 ) ;
                          break ;
                 case 2 : do{
                             printf("saisir le nouveau MOIS : ") ;
                             scanf("%d",&MALADE->DATA.DATE_NAISS.MOIS) ;
                          }while( MALADE->DATA.DATE_NAISS.MOIS < 1 || MALADE->DATA.DATE_NAISS.MOIS > 12 ) ;
                          break ;
                 case 3 : MALADE->DATA.DATE_NAISS.JOUR = JOUR(MALADE->DATA.DATE_NAISS.MOIS,MALADE->DATA.DATE_NAISS.ANNEE) ;
                          break ;
               }
               break ;
    case 7 : printf("saisir le nouveau numero de telephone : ") ;
             for( COUNT = 1 ; COUNT < 10 ; COUNT++ ){
              do{
               if( COUNT == 1 ){
                do{
                   printf("saisir soit 6 soit 7 : ") ;
                   scanf(" %c",&MALADE->DATA.NUMTEL[COUNT]) ;
                }while( MALADE->DATA.NUMTEL[COUNT] != '6' && MALADE->DATA.NUMTEL[COUNT] != '7' ) ;
               }
               else{
                   printf("saisir un nombre : ") ;
                   scanf(" %c",&MALADE->DATA.NUMTEL[COUNT]) ;
               }
              }while( MALADE->DATA.NUMTEL[COUNT] < '0' || MALADE->DATA.NUMTEL[COUNT] > '9' ) ;
             }
             break ;
    case 8 : do{
                printf("saisir le nouveau POIDS :") ;
                scanf("%f",&MALADE->DATA.POIDS) ;
             }while( MALADE->DATA.POIDS <= 0 ) ;
             break ;
    case 9 : do{
                printf("saisir la nouvelle hauteur : ") ;
                scanf("%d",&MALADE->DATA.HAUTEUR) ;
             }while( MALADE->DATA.HAUTEUR <= 0 );
             break ;
    case 10 : MALADE->DATA.NBR_VISIT++ ;
              break ;
   }
  }
}
void RECHERCHE_CIN( PATIENT *TETE , char *CIN ){
 PATIENT *MALADE;
 int I;
  if( !TETE ){
    printf("Pas de patient") ;
  }
  else{
    MALADE = TETE ;
    while( MALADE && strcmp(MALADE->DATA.CIN,CIN) != 0 ){
      MALADE = MALADE->PAT_NEXT ;
    }
    if( MALADE ){
      printf("patient trouvé") ;
      printf("le nom du patient : %s\n",MALADE->DATA.NOM_P) ;
      printf("le prenom du patient : %s\n",MALADE->DATA.PRENOM_P) ;
      printf("l'age du patient : %d\n",MALADE->DATA.AGE) ;
      printf("La date de naissance %d/%d/%d\n",MALADE->DATA.DATE_NAISS.JOUR,MALADE->DATA.DATE_NAISS.MOIS,MALADE->DATA.DATE_NAISS.ANNEE) ;
      printf("le poids du patient : %.2f\n",MALADE->DATA.POIDS) ;
      printf("l'hauteur du patient : %d\n",MALADE->DATA.HAUTEUR) ;
      printf("groupe sanguin du patient : %s\n",MALADE->DATA.GS) ;
      printf("Le sexe du patient : %s\n",MALADE->DATA.GS) ;
      printf("le numero du telephone de patient : %s\n",MALADE->DATA.NUMTEL) ;
      printf("l'adresse du patient : %s\n",MALADE->DATA.ADRESSE) ;
      printf("le nombre de visite effectuer :  %d\n",MALADE->DATA.NBR_VISIT) ;
      printf("voila la liste des maladies chroniques : ") ;
      for( I = 0 ; I < MALADE->DATA.NBR_MALADIE ; I++ ){
        printf("maladie chronique N %d : %s\n",I+1,*(MALADE->DATA.MALADIE + I)) ;
      }
      printf("voila la liste des alergies : ") ;
      for( I = 0 ; I < MALADE->DATA.NBR_ALERGIE ; I++ ){
        printf("alergie N %d : %s\n",I+1,*(MALADE->DATA.ALERGIE + I)) ;
      }
      printf("Probléme du patient : %s\n",MALADE->DATA.PROBLEME) ;
    }
    else{
      printf("le cin que vous avez fournis n'as est invalide") ;
    }
  }
}
void RECEHRCHE_NOM_PRENOM( PATIENT *TETE , char *NOM , char *PRENOM ){
 PATIENT *MALADE;
 int I;
  if( !TETE ){
    printf("la liste est vide, pas de patient") ;
  }
  else{
    MALADE = TETE ;
    while( MALADE && ( strcmp(MALADE->DATA.NOM_P,NOM) != 0 || strcmp(MALADE->DATA.PRENOM_P,PRENOM) != 0 ) ){
      MALADE = MALADE->PAT_NEXT ;
    }
    if( MALADE ){
      printf("patient trouvé") ;
      printf("le nom du patient : %s\n",MALADE->DATA.NOM_P) ;
      printf("le prenom du patient : %s\n",MALADE->DATA.PRENOM_P) ;
      printf("l'age du patient : %d\n",MALADE->DATA.AGE) ;
      printf("La date de naissance %d/%d/%d\n",MALADE->DATA.DATE_NAISS.JOUR,MALADE->DATA.DATE_NAISS.MOIS,MALADE->DATA.DATE_NAISS.ANNEE) ;
      printf("le poids du patient : %.2f\n",MALADE->DATA.POIDS) ;
      printf("l'hauteur du patient : %d\n",MALADE->DATA.HAUTEUR) ;
      printf("groupe sanguin du patient : %s\n",MALADE->DATA.GS) ;
      printf("Le sexe du patient : %s\n",MALADE->DATA.SEXE) ;
      printf("le numero du telephone de patient : %s\n",MALADE->DATA.NUMTEL) ;
      printf("l'adresse du patient : %s\n",MALADE->DATA.ADRESSE) ;
      printf("le nombre de visite effectuer :  %d\n",MALADE->DATA.NBR_VISIT) ;
      printf("voila la liste des maladies chroniques : ") ;
      for( I = 0 ; I < MALADE->DATA.NBR_MALADIE ; I++ ){
        printf("maladie chronique N %d : %s\n",I+1,*(MALADE->DATA.MALADIE + I)) ;
      }
      printf("voila la liste des alergies : ") ;
      for( I = 0 ; I < MALADE->DATA.NBR_ALERGIE ; I++ ){
        printf("alergie N %d : %s\n",I+1,*(MALADE->DATA.ALERGIE + I)) ;
      }
      printf("Probléme du patient : %s\n",MALADE->DATA.PROBLEME) ;
    }
    else{
      printf("n'existe plus un patient avec se nom et prenom") ;
    }
  }
}
void TRI_PRENOM( PATIENT **TETE ){
 PATIENT *MALADE, *COMALADE, *LINK;
 int I;
  if( !(*TETE) ){
    printf("la liste est vide pad de patient") ;
  }
  else{
    MALADE = *TETE ;
    do{
       printf("saisir 1 pour un tri croissant saisir 0 ppour un tri decroissant : ") ;
       scanf("%d",&I) ;
    }while( I != 0 && I != 1 ) ;
    while( MALADE->PAT_NEXT ){
      LINK = MALADE ;
      COMALADE = LINK->PAT_NEXT ;
      while( COMALADE ){
        if( I == 1 ){
          if( strcmp(LINK->DATA.PRENOM_P,COMALADE->DATA.PRENOM_P) > 0 ){
            LINK = COMALADE ;
          }
          COMALADE = COMALADE->PAT_NEXT ;
        }
        else{
          if( strcmp(LINK->DATA.PRENOM_P,COMALADE->DATA.PRENOM_P) < 0 ){
            LINK = COMALADE ;
          }
          COMALADE = COMALADE->PAT_NEXT ;
        }
      }
      if( LINK != MALADE ){
        if( MALADE->PAT_NEXT == LINK ){
          if( MALADE->PAT_PREV ){
            MALADE->PAT_PREV->PAT_NEXT = LINK;
          }
          else{
            *TETE = LINK ;
          }
          if( LINK->PAT_NEXT ){
            LINK->PAT_NEXT->PAT_PREV = MALADE ;
          }
          MALADE->PAT_NEXT = LINK->PAT_NEXT ;
          LINK->PAT_PREV = MALADE->PAT_PREV ;
          LINK->PAT_NEXT = MALADE ;
          MALADE->PAT_PREV = LINK ;
        }
        else{
         if( MALADE->PAT_PREV){
          MALADE->PAT_PREV->PAT_NEXT = LINK ;
         }
         else{
          *TETE = LINK ;
         }
         MALADE->PAT_NEXT->PAT_PREV = LINK ;
         if( LINK->PAT_NEXT ){
          LINK->PAT_NEXT->PAT_PREV = MALADE ;
         }
         LINK->PAT_PREV->PAT_NEXT = MALADE ;
         COMALADE = LINK->PAT_NEXT ;
         LINK->PAT_NEXT = MALADE->PAT_NEXT ;
         MALADE->PAT_NEXT = COMALADE ;
         COMALADE = LINK->PAT_PREV ;
         LINK->PAT_PREV = MALADE->PAT_PREV ;
         MALADE->PAT_PREV = COMALADE ;
        }
        MALADE = LINK ;
      }
      MALADE = MALADE->PAT_NEXT ;
    }
  }
}
void TRI_AGE( PATIENT **TETE ){
  PATIENT *MALADE, *COMALADE, *LINK;
  int I;
   if( !(*TETE) ){
     printf("la liste est vide pas de patient") ;
   }
   else{
     MALADE = *TETE ;
     do{
        printf("saisir 1 pour un tri croissant saisir 0 pour un tri decroissant : ") ;
        scanf("%d",&I) ;
     }while( I != 0 && I != 1 ) ;
     while( MALADE->PAT_NEXT ){
       LINK = MALADE ;
       COMALADE = LINK->PAT_NEXT ;
       while( COMALADE ){
         if( I == 1 ){
           if( LINK->DATA.AGE > COMALADE->DATA.AGE ){
             LINK = COMALADE ;
           }
           COMALADE = COMALADE->PAT_NEXT ;
         }
         else{
           if( LINK->DATA.AGE < COMALADE->DATA.AGE ){
             LINK = COMALADE ;
           }
           COMALADE = COMALADE->PAT_NEXT ;
         }
       }
       if( LINK != MALADE ){
         if( MALADE->PAT_NEXT == LINK ){
           if( MALADE->PAT_PREV ){
             MALADE->PAT_PREV->PAT_NEXT = LINK;
           }
           else{
             *TETE = LINK ;
           }
           if( LINK->PAT_NEXT ){
             LINK->PAT_NEXT->PAT_PREV = MALADE ;
           }
           MALADE->PAT_NEXT = LINK->PAT_NEXT ;
           LINK->PAT_PREV = MALADE->PAT_PREV ;
           LINK->PAT_NEXT = MALADE ;
           MALADE->PAT_PREV = LINK ;
         }
         else{
          if( MALADE->PAT_PREV){
           MALADE->PAT_PREV->PAT_NEXT = LINK ;
          }
          else{
           *TETE = LINK ;
          }
          MALADE->PAT_NEXT->PAT_PREV = LINK ;
          if( LINK->PAT_NEXT ){
           LINK->PAT_NEXT->PAT_PREV = MALADE ;
          }
          LINK->PAT_PREV->PAT_NEXT = MALADE ;
          COMALADE = LINK->PAT_NEXT ;
          LINK->PAT_NEXT = MALADE->PAT_NEXT ;
          MALADE->PAT_NEXT = COMALADE ;
          COMALADE = LINK->PAT_PREV ;
          LINK->PAT_PREV = MALADE->PAT_PREV ;
          MALADE->PAT_PREV = COMALADE ;
         }
         MALADE = LINK ;
       }
       MALADE = MALADE->PAT_NEXT ;
     }
   }
 }
 void TRI_NBR_VISIT( PATIENT **TETE ){
  PATIENT *MALADE, *COMALADE, *LINK;
  int I;
   if( !(*TETE) ){
     printf("la liste est vide pas de patient") ;
   }
   else{
     MALADE = *TETE ;
     do{
        printf("saisir 1 pour un tri croissant saisir 0 ppour un tri decroissant : ") ;
        scanf("%d",&I) ;
     }while( I != 0 && I != 1 ) ;
     while( MALADE->PAT_NEXT ){
       LINK = MALADE ;
       COMALADE = LINK->PAT_NEXT ;
       while( COMALADE ){
         if( I == 1 ){
           if( LINK->DATA.NBR_VISIT > COMALADE->DATA.NBR_VISIT ){
             LINK = COMALADE ;
           }
           COMALADE = COMALADE->PAT_NEXT ;
         }
         else{
           if( LINK->DATA.NBR_VISIT < COMALADE->DATA.NBR_VISIT ){
             LINK = COMALADE ;
           }
           COMALADE = COMALADE->PAT_NEXT ;
         }
       }
       if( LINK != MALADE ){
         if( MALADE->PAT_NEXT == LINK ){
           if( MALADE->PAT_PREV ){
             MALADE->PAT_PREV->PAT_NEXT = LINK;
           }
           else{
             *TETE = LINK ;
           }
           if( LINK->PAT_NEXT ){
             LINK->PAT_NEXT->PAT_PREV = MALADE ;
           }
           MALADE->PAT_NEXT = LINK->PAT_NEXT ;
           LINK->PAT_PREV = MALADE->PAT_PREV ;
           LINK->PAT_NEXT = MALADE ;
           MALADE->PAT_PREV = LINK ;
         }
         else{
          if( MALADE->PAT_PREV){
           MALADE->PAT_PREV->PAT_NEXT = LINK ;
          }
          else{
           *TETE = LINK ;
          }
          MALADE->PAT_NEXT->PAT_PREV = LINK ;
          if( LINK->PAT_NEXT ){
           LINK->PAT_NEXT->PAT_PREV = MALADE ;
          }
          LINK->PAT_PREV->PAT_NEXT = MALADE ;
          COMALADE = LINK->PAT_NEXT ;
          LINK->PAT_NEXT = MALADE->PAT_NEXT ;
          MALADE->PAT_NEXT = COMALADE ;
          COMALADE = LINK->PAT_PREV ;
          LINK->PAT_PREV = MALADE->PAT_PREV ;
          MALADE->PAT_PREV = COMALADE ;
         }
         MALADE = LINK ;
       }
       MALADE = MALADE->PAT_NEXT ;
     }
   }
 }
void RECHERCHE_DATENAISS( PATIENT *TETE , int MOIS , int JOUR , int ANNEE ){
 PATIENT *FIRST, *LAST, *MALADE;
 bool DET = false;
 int I;
  if( TETE ){
    printf("la liste est vide pas de patient enregistré") ;
  }
  else{
    MALADE = TETE ;
    while( MALADE ){
      if( MALADE->DATA.DATE_NAISS.JOUR == JOUR && MALADE->DATA.DATE_NAISS.MOIS == MOIS && MALADE->DATA.DATE_NAISS.ANNEE == ANNEE ){
        if( DET = false ){
          DET = true ;
          FIRST = MALADE ;
        }
        LAST = MALADE ;
      }
      MALADE = MALADE->PAT_NEXT ;
    }
    printf("voila la liste des patients ayant la date de naissance que vous avez fournis : ") ;
    while( FIRST != LAST->PAT_NEXT ){
      printf("le nom du patient : %s\n",FIRST->DATA.NOM_P) ;
      printf("le prenom du patient : %s\n",FIRST->DATA.PRENOM_P) ;
      printf("l'age du patient : %d\n",FIRST->DATA.AGE) ;
      printf("La date de naissance %d/%d/%d\n",FIRST->DATA.DATE_NAISS.JOUR,FIRST->DATA.DATE_NAISS.MOIS,FIRST->DATA.DATE_NAISS.ANNEE) ;
      printf("le poids du patient : %.2f\n",FIRST->DATA.POIDS) ;
      printf("l'hauteur du patient : %d\n",FIRST->DATA.HAUTEUR) ;
      printf("groupe sanguin du patient : %s\n",FIRST->DATA.GS) ;
      printf("Le sexe du patient : %s\n",FIRST->DATA.GS) ;
      printf("le numero du telephone de patient : %s\n",FIRST->DATA.NUMTEL) ;
      printf("l'adresse du patient : %s\n",FIRST->DATA.ADRESSE) ;
      printf("le nombre de visite effectuer :  %d\n",FIRST->DATA.NBR_VISIT) ;
      printf("voila la liste des maladies chroniques : ") ;
      for( I = 0 ; I < FIRST->DATA.NBR_MALADIE ; I++ ){
        printf("maladie chronique N %d : %s\n",I+1,*(FIRST->DATA.MALADIE + I)) ;
      }
      printf("voila la liste des alergies : \n") ;
      for( I = 0 ; I < FIRST->DATA.NBR_ALERGIE ; I++ ){
        printf("alergie N %d : %s\n",I+1,*(FIRST->DATA.ALERGIE + I)) ;
      }
      printf("Probléme du patient : %s\n",FIRST->DATA.PROBLEME) ;
      FIRST = FIRST->PAT_NEXT ;
    }
  }
}
void SUPPRESION_TPAT( PATIENT **TETE ){
 PATIENT *MALADE;
 int  COUNT;
  if( !( *TETE ) ){
    printf("la liste est vide : ") ;
  }
  else{
    MALADE = *TETE ;
    while( MALADE ){
      *TETE = (*TETE)->PAT_NEXT ;
      free(MALADE->DATA.NOM_P) ;
      free(MALADE->DATA.PRENOM_P) ;
      free(MALADE->DATA.SEXE) ;
      for( COUNT = 0 ; COUNT < MALADE->DATA.NBR_MALADIE ; COUNT++ ){
        free( *( MALADE->DATA.MALADIE + COUNT ) ) ;
      }
      free( MALADE->DATA.MALADIE ) ;
      for( COUNT = 0 ; COUNT < MALADE->DATA.NBR_ALERGIE ; COUNT++ ){
        free(*( MALADE->DATA.ALERGIE + COUNT ) ) ;
      }
      free( MALADE->DATA.ALERGIE) ;
      free(MALADE) ;
      MALADE = *TETE ;
    }
  }
}
void AJOUTD(PATIENT **head) {
    PATIENT*np,*aide;
    
    np = CREER_PATIENT();
    if(!np) {
        printf("ERREUR D'ALLOCATION DE PATIENT");
        return;
    } else {
        do {
            aide=*head;
            while(aide!=NULL&&strcmp(aide->DATA.CIN,np->DATA.CIN)!=0){
                aide = aide->PAT_NEXT;
            }
          
            if(aide != NULL) {
                printf("Ce CIN existe déjà. Saisir une autre CIN valide: ");
                scanf(" %[^\n]", np->DATA.CIN);
            }
        } while(aide!=NULL); 
        
        np->PAT_NEXT=*head;
        if(*head) {
            (*head)->PAT_PREV=np;
        }
        *head=np;
        sauvegarder_patient_fichier(np);
    }
}

void AJOUTF(PATIENT **HEAD) {
    PATIENT *NP,*AIDE;
    
    NP=CREER_PATIENT();
    if(!NP){
        printf("ERREUR D'ALLOCATION");
        return;
    } else {
        do {
            AIDE=*HEAD; 
            while(AIDE!=NULL&& strcmp(AIDE->DATA.CIN, NP->DATA.CIN) !=0){
                AIDE=AIDE->PAT_NEXT;
            }
            
            if(AIDE!=NULL) {
                printf("Ce CIN existe déjà. Saisir une autre CIN valide: ");
                scanf(" %[^\n]", NP->DATA.CIN);
            }
        } while(AIDE!=NULL); 
        if(*HEAD == NULL) {
            *HEAD=NP;
            NP->PAT_PREV=NULL;
        } else {
            AIDE=*HEAD;
            while(AIDE->PAT_NEXT!=NULL){
                AIDE=AIDE->PAT_NEXT;
            }
            
            AIDE->PAT_NEXT=NP;
            NP->PAT_PREV=AIDE;
        }
        NP->PAT_NEXT = NULL;
        sauvegarder_patient_fichier(NP);
    }
}
void AJOUTP(PATIENT**head){
    if(*head == NULL){
        printf("la liste est vide ");
        AJOUTD(head);
        return;}
    PATIENT *np,*aide,*aide1=NULL;
    char cin[20];
    int COUNT;
    np = CREER_PATIENT();
    if(!np){
        printf("ERREUR D'ALLOCATION DE PATIENT");
        return;
    }
    
    do {
        aide =*head;
        while(aide!=NULL&&strcmp(aide->DATA.CIN,np->DATA.CIN)!= 0) {
            aide=aide->PAT_NEXT;
        }
        
        if(aide != NULL) {
            printf("Ce CIN existe déjà. Saisir une autre CIN valide: ");
            scanf(" %[^\n]",np->DATA.CIN);
        }
    } while(aide != NULL);
    
    printf("\nRechercher le patient de positionnement:\n");
    printf("ENTREZ LE CIN POUR CHERCHER: ");
    scanf(" %[^\n]",cin);
       aide = *head;
    while(aide!= NULL){
        if(strcmp(aide->DATA.CIN, cin) == 0){
            aide1 = aide;
            break;
        }
        aide = aide->PAT_NEXT;
    }
    
    if(aide1 == NULL) {
        printf("Patient introuvable\n");
        free(np->DATA.NOM_P);
        free(np->DATA.PRENOM_P);
        free(np->DATA.SEXE);
        for(COUNT = 0; COUNT < np->DATA.NBR_MALADIE; COUNT++) {
            free(*(np->DATA.MALADIE + COUNT));
        }
        free(np->DATA.MALADIE);
        for(COUNT = 0; COUNT < np->DATA.NBR_ALERGIE; COUNT++) {
            free(*(np->DATA.ALERGIE + COUNT));
        }
        free(np->DATA.ALERGIE);
        free(np);
        return;
    }
    np->PAT_PREV = aide1;
    np->PAT_NEXT = aide1->PAT_NEXT;
    if(aide1->PAT_NEXT != NULL) {
        aide1->PAT_NEXT->PAT_PREV = np;
    }
    aide1->PAT_NEXT = np;
    
    printf("\npatient ajoute apres[ %s %s ]!\n", aide1->DATA.NOM_P, aide1->DATA.PRENOM_P);
    sauvegarder_patient_fichier(np);
}
void SUPP_PAT( PATIENT *MALADE ){
 int COUNT ;
  free( MALADE->DATA.NOM_P ) ;
  free( MALADE->DATA.PRENOM_P ) ;
  free( MALADE->DATA.SEXE) ;
  for( COUNT = 0  ; COUNT < MALADE->DATA.NBR_MALADIE ; COUNT++ ){
    free( *( MALADE->DATA.MALADIE + COUNT ) ) ;
  }
  free( MALADE->DATA.MALADIE ) ;
  for( COUNT = 0  ; COUNT < MALADE->DATA.NBR_ALERGIE ; COUNT++ ){
    free( *( MALADE->DATA.ALERGIE + COUNT ) ) ;
  }
  free( MALADE->DATA.ALERGIE ) ;
}
void SUPPRESSIONDEBUT( PATIENT **HEAD ){
 PATIENT *MALADE;
  if( !(*HEAD) ){
    printf("la liste est vide") ;
  }
  else{
    MALADE = *HEAD ;
    *HEAD = (*HEAD)->PAT_NEXT ;
    SUPP_PAT(MALADE) ;
  }
}
void SUPPRESSIONFIN( PATIENT **HEAD ){
 PATIENT *MALADE;
  if( !(*HEAD) ){
    printf("la liste est vide") ;
  }
  else{
    if( !( (*HEAD)->PAT_NEXT ) ){
      SUPP_PAT( *HEAD ) ;
    }
    else{
      MALADE = *HEAD ;
      while( MALADE->PAT_NEXT->PAT_NEXT ){
        MALADE = MALADE->PAT_NEXT ;
      }
      SUPP_PAT( MALADE->PAT_NEXT ) ;
      MALADE->PAT_NEXT = NULL ;
    }
  }
}
void SUPPRESSIONPOSITION(PATIENT **HEAD){
 PATIENT *MALADE;
 char CIN[9];
  if( !(*HEAD) ){
    printf("la liste est deja vide\n") ;
  }
  else{
    printf("saisir le CIN que vous voulez supprimer :") ;
    scanf(" %c",CIN) ;
    MALADE = *HEAD ;
    while( MALADE && strcmp(MALADE->DATA.CIN,CIN) != 0 ){
      MALADE = MALADE->PAT_NEXT ;
    }
    if( MALADE ){
      MALADE = MALADE->PAT_NEXT ;
      if( MALADE->PAT_PREV ){
        MALADE->PAT_PREV->PAT_NEXT = MALADE->PAT_NEXT ;
      }
      else{
        *HEAD = MALADE->PAT_NEXT ;
      }
      if( MALADE->PAT_NEXT ){
        MALADE->PAT_NEXT->PAT_PREV = MALADE->PAT_PREV ;
      }
      SUPP_PAT(MALADE) ;
    }
    else{
      printf("aucun patient possede ce CIN") ;
    }
  }
}
void AFFICHER_PATIENT( PATIENT *TETE , int RANG){
 int COUNT;
 if( TETE ){
  printf("\n********************PATIENT %d :*****************\n",RANG) ;
  printf("le nom : %s\n",TETE->DATA.NOM_P) ;
  printf("le prenom : %s\n",TETE->DATA.PRENOM_P) ;
  printf(" CIN : %s",TETE->DATA.CIN) ;
  printf("l'age  : %d\n",TETE->DATA.AGE) ;
  printf("le numero de telephone : %d\n",TETE->DATA.NUMTEL) ;
  printf("le sexe : %s\n",TETE->DATA.SEXE) ;
  printf("le groupe sanguin : %s\n",TETE->DATA.GS) ;
  printf("la date de naissance : %d/%d/%d\n",TETE->DATA.DATE_NAISS.JOUR,TETE->DATA.DATE_NAISS.MOIS,TETE->DATA.DATE_NAISS.ANNEE) ;
  printf("l'adresse : %s\n",TETE->DATA.ADRESSE) ;
  printf("le poids en Kg: %.2f\n",TETE->DATA.POIDS) ;
  printf("la hauteur en Cm: %d\n",TETE->DATA.HAUTEUR) ;
  printf("le nombre de visit : %d\n",TETE->DATA.NBR_VISIT) ;
  printf("le nombre de maladie chronique : %d\n",TETE->DATA.NBR_MALADIE) ;
  printf("      liste des maladies chroniques  \n") ;
  for( COUNT = 0  ; COUNT < TETE->DATA.NBR_MALADIE ; COUNT++ ){
   printf("%s\n",*( TETE->DATA.MALADIE + COUNT )) ;
  }
  printf("le nombre d'alergie : %d\n",TETE->DATA.NBR_ALERGIE) ;
  printf("      liste des alergies :\n") ;
  for( COUNT = 0 ; COUNT < TETE->DATA.NBR_ALERGIE ; COUNT++ ){
   printf("%s\n",*(TETE->DATA.ALERGIE + COUNT )) ;
  }
    printf("probleme : %s\n",TETE->DATA.PROBLEME) ;
    printf("*************************************************\n") ; 
  }
}
void AFFICHER_PATIENTS( PATIENT *TETE , int CAT ){
 PATIENT *MALADE;
 int I = 0 ;
  if( !TETE ){
    printf("la liste est vide, pas de patients") ;
  }
  else{
    MALADE = TETE ;
    switch( CAT ){
      case 1 : while( MALADE ){
                 I++ ;
                 AFFICHER_PATIENT(MALADE,I) ;
                 MALADE = MALADE->PAT_NEXT ;
                }
                break ;
      case 2 : while( MALADE ){
                 if( MALADE->DATA.AGE > 0 && MALADE->DATA.AGE <= 17 ){
                  I++ ;
                  AFFICHER_PATIENT(MALADE,I) ;
                 }
                 MALADE = MALADE->PAT_NEXT ;
               }
               break ;
      case 3 : while( MALADE ){
                 if( MALADE->DATA.AGE > 17 && MALADE->DATA.AGE < 26 ){
                  I++ ;
                  AFFICHER_PATIENT(MALADE,I) ;
                 }
                 MALADE = MALADE->PAT_NEXT ;
               }
               break ;
      case 4 : while( MALADE ){
                if( MALADE->DATA.AGE >= 26 && MALADE->DATA.AGE < 50 ){
                  I++ ;
                  AFFICHER_PATIENT(MALADE,I) ;
                }
                MALADE = MALADE->PAT_NEXT ;
               }
      case 5 : while( MALADE ){
                if( MALADE->DATA.AGE >= 50 ){
                  I++ ;
                  AFFICHER_PATIENT(MALADE,I) ;
                }
                MALADE = MALADE->PAT_NEXT ;
               }
               break ;
    }
  }
}
int main(){
 char USER_AY[] = "44abC55", MDP_AY[] = "Aymen@emsi2025", USER_KAM[] = "Simoka247", MDP_KAM[] = "742lamak", USER_YAS[] = "emsEMSIEiyassine", MDP_YAS[] = "delegue2025", USER_ID[15], MDP[15], NOM[20], PRENOM[20], CIN[9];
 int TENTA = 0, JOURS, MOIS, ANNEE, CHOIX_PH1, CHOIX_PH2, CHOIX_PH3, CHOIX_PH4, MODIF_TYPE;
 PATIENT *TETE = NULL, *MALADE, *COMALADE;
  do{
     printf("il vous reste %d Tentatives\n",3-TENTA) ;
     printf("User ID : ") ;
     scanf(" %s",USER_ID) ;
     printf("Password : ") ;
     scanf(" %s",MDP) ;
     if( ( strcmp(USER_ID,USER_KAM) == 0 && strcmp(MDP_KAM,MDP) == 0 ) || ( strcmp(USER_ID,USER_YAS) == 0 && strcmp(MDP_YAS,MDP) == 0 ) || ( strcmp(USER_ID,USER_AY) == 0 && strcmp(MDP_AY,MDP) == 0 ) ){
      break ;
     }
     TENTA++ ;
  }while(  TENTA != 3 ) ;
  if( TENTA == 3 ){
    printf("authentification echouée\n") ;
    printf("vous avez deppassez la limite") ;
    Beep(800,3000) ;
    return 1 ;
  }
  else{
    printf("\nauthentification reussite \n") ;
      MAIN :
    do{
       printf("\nBienvenue sur PatientPro, votre assistant santé !\n") ;
       printf("==================MENU PRINCIPALE==================\n") ;
       printf("1)- Gestion des patients\n") ;
       printf("2)- Quitter\n") ;
       printf("Choix : ") ;
       scanf("%d",&CHOIX_PH1) ;
       if( CHOIX_PH1 == 1 ){
        X :
         printf("1)- Ajout d'un patient\n") ;
         printf("2)- Modification d'un patient\n") ;
         printf("3)- Suppression d'un patient\n") ;
         printf("4)- Recherche d'un patient\n") ;
         printf("5)- Afficher les patients\n") ;
         printf("6)- Gerer les  patients par categorie\n") ;
         printf("7)- Options tri personnalisé\n") ;
         printf("8)- Destruction liste patients\n") ;
         printf("9)- Menu Principal\n") ;
         printf("10)- Afficher les patients du fichier\n");
         printf("11)- Vider le fichier patients.txt\n");
         printf("CHOIX (1-11) : ") ;
         scanf("%d",&CHOIX_PH2) ;
         switch( CHOIX_PH2 ){
          case 1 : Y :
                   printf("11)- Ajout debut\n") ;
                   printf("12)- Ajout Fin\n") ;
                   printf("13)- Ajout aprés un patient specifique\n") ;
                   printf("14)- Retour page precedente\n") ;
                   printf("choix(1 - 4) : ") ;
                   scanf("%d",&CHOIX_PH3) ;
                   switch( CHOIX_PH3 ){
                    case 1 : AJOUTD(&TETE) ;
                             goto MAIN ;
                    case 2 : AJOUTF(&TETE) ;
                             goto MAIN ;
                    case 3 : AJOUTP(&TETE) ;
                             goto MAIN ;
                    case 4 : goto X ;
                    default : goto Y ;
                   }
          case 2 : Z :
                   do{
                   printf("21)- Modification du premier patient \n") ;
                   printf("22)- Modification d'un patient au milieu \n") ;
                   printf("23)- Modification du dernier patient \n") ;
                   printf("24)- page precedente\n") ;
                   printf("choix(1 - 4) : ")  ;
                   scanf("%d",&CHOIX_PH3) ;
                   }while( CHOIX_PH3 < 1 || CHOIX_PH3 > 4 ) ;
                   do{
                     printf("1)- Modifier nom\n") ;
                     printf("2)- Modifier Prenom\n") ;
                     printf("3)- Modifier Age\n") ;
                     printf("4)- Modifier CIN\n") ;
                     printf("5)- Modifier Adresse\n") ;
                     printf("6)- Modifier Date de Naissance\n") ;
                     printf("7)- Modifier Numero de Telephone\n") ;
                     printf("8)- Modifier Poids\n") ;
                     printf("9)- Modifier hauteur\n") ;
                     printf("10)- Modifier Nombre de Visit\n") ;
                     printf("CHOIX (1 - 10) : ") ;
                     scanf("%d",&MODIF_TYPE) ;
                   }while( MODIF_TYPE < 1 || MODIF_TYPE > 10) ;
                   switch( CHOIX_PH3 ){
                     case 1 : MODIFICATION(TETE,MODIF_TYPE,TETE) ;
                              goto MAIN ;
                     case 2 : MODIFICATION(PARCOURS_P(TETE),MODIF_TYPE,TETE) ;
                              goto MAIN ;
                     case 3 : MODIFICATION(PARCOURS(TETE),MODIF_TYPE,TETE) ;
                              goto MAIN ;
                     case 4 : goto X ;
                     default : goto Z ;
                   }
          case 3 : A :
                   printf("31)- Suppression Debut\n") ;
                   printf("32)- Suppression aprés un patient specefique\n") ;
                   printf("33)- Suppression Fin\n") ;
                   printf("34)- Retour page precedente\n") ;
                   printf("choix(1 - 4) : ") ;
                   scanf("%d",&CHOIX_PH3) ;
                   switch( CHOIX_PH3 ){
                     case 1 : SUPPRESSIONDEBUT(&TETE) ;
                               reecrire_fichier(TETE);

                              goto MAIN ;
                     case 2 : SUPPRESSIONPOSITION(&TETE) ;
                              reecrire_fichier(TETE);
                              goto MAIN ;
                     case 3 : SUPPRESSIONFIN(&TETE) ;
                              reecrire_fichier(TETE);
                              goto MAIN ;
                     case 4 : goto X ;
                     default : goto A ;
                   }
          case 4 : B :
                   printf("41)- Recherche par Nom et Prenom\n") ;
                   printf("42)- Recherche par CIN\n") ;
                   printf("43)- Recherche par Date de Naissance\n") ;
                   printf("44)- Retour page precedente\n") ;
                   printf("Choix (1-4) : ") ;
                   scanf("%d",&CHOIX_PH3) ;
                   switch( CHOIX_PH3 ){
                    case 1 : printf("saisir un nom : ") ;
                             scanf(" %s",NOM) ;
                             printf("saisir un prenom : ") ;
                             scanf(" %s",PRENOM) ;
                             RECEHRCHE_NOM_PRENOM(TETE,NOM,PRENOM) ;
                             goto MAIN ;
                    case 2 : printf("saisir un CIN : ") ;
                             scanf(" %s",CIN) ;
                             RECHERCHE_CIN(TETE,CIN) ;
                             goto MAIN ;
                    case 3 : do{
                                printf("saisir l'année de recherche : ") ;
                                scanf("%d",&ANNEE) ;
                             }while( ANNEE < 1900 || ANNEE > 2025 );
                             do{
                                printf("saisir le mois de recherche : ") ;
                                scanf("%d",&MOIS) ;
                             }while( MOIS < 1 || MOIS > 12 ) ;
                             RECHERCHE_DATENAISS(TETE,MOIS,JOUR(MOIS,ANNEE),ANNEE) ;
                             goto MAIN ;
                    case 4 : goto X ;
                    default : goto B ;
                   }
          case 5 : AFFICHER_PATIENTS(TETE,1) ;
                   goto X ;
          case 6 : do{
                      printf("61)- categorie des enfants\n") ;
                      printf("62)- categorie des jeunes adultes\n") ;
                      printf("63)- categorie des ages adultes\n") ;
                      printf("64)- categorie des grandes ages\n") ;
                      printf("65)- retour a la page precedente\n") ;
                      printf("Choix (1-5) : ") ;
                      scanf("%d",&CHOIX_PH3) ;
                   }while( CHOIX_PH3 < 1 || CHOIX_PH3 > 5 ) ;
                   if( CHOIX_PH3 != 5 ){
                    AFFICHER_PATIENTS(TETE,CHOIX_PH3+1) ;
                   }
                   else{
                    goto X;
                   }
                   break ;
          case 7 :  D : printf("71)- Tri par prenom\n") ;
                    printf("72)- Tri par age\n") ;
                    printf("73)- Tri par nombre de visite\n") ;
                    printf("74)- retour page precedente\n") ;
                    printf("Choix (1-4) : ") ;
                    scanf("%d",&CHOIX_PH3) ;
                    switch( CHOIX_PH3 ){
                      case 1 : TRI_PRENOM(&TETE) ;
                               goto MAIN ;
                      case 2 : TRI_AGE(&TETE) ;
                               goto MAIN;
                      case 3 : TRI_NBR_VISIT(&TETE) ;
                               goto MAIN ;
                      case 4 : goto X ;
                      default : goto D ;
                    }
          case 8 : SUPPRESION_TPAT(&TETE) ;
                   break ;
          case 9 : goto MAIN ;
          case 10: lire_patients_fichier();
                   goto MAIN;
          case 11: vider_fichier();
                   goto MAIN;
         }
       }
    }while( CHOIX_PH1 != 2 );
    return 0 ;
  }
}
