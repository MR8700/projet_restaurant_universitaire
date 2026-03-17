#include<stdio.h>
#include<ctype.h>
#include<windows.h>
#include<locale.h>
#include<stdlib.h>
#include<stdbool.h>
#include<string.h>
#include <time.h>

typedef struct personnel
{
    int id;
    char nom[100], prenom[100], profession[100];
    char contact[20], motPasse[100];
    float solde;
    bool estEtudiant;
    int nombrePlatsReserves;
    struct personnel *next;

}personne;

typedef struct file
{
    personne *tete;
    personne *queue;
    int taille;
}file;

typedef struct pile
{
    personne *sommet;
    int taille;
}pile;

typedef struct liste {
    int identifiant;
    int nbrPlatReserver;
    char dateReservation[100];
    char nom[100];
    char prenom[100], contact[100];
    bool estEtudiant;
    struct liste *next;
} liste;

/// Début des prototypes
void menu();
file *enfile_ajoutEtudiant(file *etudiant, personne *pers);
void recharge_solde(bool estEtudiant, pile *personnelAdmin, file *etudiant, int id, char motdepasse[100], float montant);
liste *reservationPlat(bool estEtudiant, pile *personnelAdmin, file *etudiant, liste *historique, int id, char motdepasse[100], int N);
void affiche_tout_historique(liste *historique);
void affiche_en_fonction(liste *historique, bool estEtudiant);
personne* saisiePersonne(bool vraiFauxEtudiant);
void suppression_defilement_etudiant(file *etudiant);
void suppression_listeHistorique(liste *historique);
void suppression_depilement_personnelAdmin(pile *personnelAdmin);
pile* empile_ajoutPersonnelAdmin(pile *personnelAdmin, personne *pers);
void reservation_plats_menu(pile *personnelAdmin, file *etudiant, liste *historique);
void historique_menu(liste *historique, pile* personnelAdmin, file* etudiant);
void menu_inscription(pile *personnelAdmin, file *etudiant);
void recharge_solde_menu(pile *personnelAdmin, file *etudiant);
personne* rechercherPar_id(void *list, int id);

/// Fin des prototypes

/// Début de la Fonction principale

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    menu();
    return 0;
}

/// Début de la Fonction principale

/// Implémentation des fonctions

void menu() {
    int test, test1, choix, id;
    float montant;
    char motdepasse[100];
    personne *pers;
    pile *personnelAdmin;
    file *etudiant;
    liste *historique;
    bool estEtudiant;

    personnelAdmin = (pile*)malloc(sizeof(pile));
    if (personnelAdmin == NULL) {
        perror("Erreur de memoire pour personnelAdmin");
        exit(EXIT_FAILURE);
    }
    personnelAdmin->taille = 0;

    etudiant = (file*)malloc(sizeof(file));
    if (etudiant == NULL) {
        perror("Erreur de memoire pour etudiant");
        exit(EXIT_FAILURE);
    }
    etudiant->taille = 0;
    historique=NULL;
    historique = (liste*)malloc(sizeof(liste));
    if (historique == NULL) {
        perror("Erreur de memoire pour etudiant");
        exit(EXIT_FAILURE);}

    do {
        puts("|===================ACCUEIL======================|");
        puts("|    Bienvenu au restaurant universitaire!!!     |");
        puts("|    1-Faire une inscription                     |");
        puts("|    2-Recharger votre solde                     |");
        puts("|    3-Reservez des plats(maximum 3 par jour)    |");
        puts("|    4-Consultez l'historique des transactions   |");
        puts("|    5-Quitter                                   |");
        puts("|====================MERCI=======================|");

        do {
            printf("Votre choix: ");
            test = scanf("%d", &choix);
            fflush(stdin);
        } while (test == 0);

        switch (choix) {
            case 1:
                menu_inscription(personnelAdmin, etudiant);
                break;

            case 2:
                recharge_solde_menu(personnelAdmin, etudiant);
                break;

            case 3:
                reservation_plats_menu(personnelAdmin, etudiant, historique);
                break;

            case 4:
                historique_menu(historique, personnelAdmin, etudiant);
                break;

            case 5:
                puts("Au revoir!!");
                suppression_defilement_etudiant(etudiant);
                suppression_listeHistorique(historique);
                suppression_depilement_personnelAdmin(personnelAdmin);
                break;

            default:
                puts("Ce choix n'existe pas!!");
                break;
        }

        system("pause");
        system("cls");

    } while (choix != 5);
}
//************************************************************************
void menu_inscription(pile *personnelAdmin, file *etudiant) {
    int choix;
    int test1;
    bool estEtudiant;
    personne *pers;

    puts("|=================INSCRIPTION====================|");
    puts("|    Bienvenu au restaurant universitaire!!!     |");
    puts("|    1-Personnel administratif                   |");
    puts("|    2-Etudiant                                  |");
    puts("|    0-Retour                                    |");
    puts("|====================MERCI=======================|");

    do {
        printf("Votre choix: ");
        test1 = scanf("%d", &choix);
        fflush(stdin);
    } while (test1 == 0);

    switch (choix) {
        case 1:
            puts("Inscription de personnel administratif...");
            pers = (personne *)malloc(sizeof(personne));
            if (pers == NULL) {
                perror("Erreur de memoire");
                puts("\a Veuillez reessayer !!");
                return;
            }
            estEtudiant = false;
            pers = saisiePersonne(estEtudiant);
            pers->id = personnelAdmin->taille + 1;
            personnelAdmin = empile_ajoutPersonnelAdmin(personnelAdmin, pers);
            printf("%s %s, votre enregistrement a reussi avec succes!!! Votre identifiant est %d.\n", pers->prenom, pers->nom, pers->id);
            break;
        case 2:
            puts("Inscription d'etudiant...");
            pers = (personne *)malloc(sizeof(personne));
            if (pers == NULL) {
                perror("Erreur de memoire");
                puts("\a Veuillez reessayer !!");
                return;
            }
            estEtudiant = true;
            pers = saisiePersonne(estEtudiant);
            pers->id = etudiant->taille + 1;
            etudiant = enfile_ajoutEtudiant(etudiant, pers);
            printf("%s %s, votre enregistrement a reussi avec succes!!! Votre identifiant est %d.\n", pers->prenom, pers->nom, pers->id);
            break;
        case 0:
            return;
        default:
            puts("Choix invalide !!!");
            break;
    }
}
//**********************************************************************

void recharge_solde_menu(pile *personnelAdmin, file *etudiant) {
    int choix;
    int test1, id;
    float montant;
    char motdepasse[100];
    bool estEtudiant;

    puts("|=============Recharger votre solde==============|");
    puts("|    Bienvenu au restaurant universitaire!!!     |");
    puts("|    1-Personnel administratif                   |");
    puts("|    2-Etudiant                                  |");
    puts("|    0-Retour                                    |");
    puts("|====================MERCI=======================|");

    do {
        printf("Votre choix: ");
        test1 = scanf("%d", &choix);
        fflush(stdin);
    } while (test1 == 0);

    switch (choix) {
        case 1:
            if (personnelAdmin->taille == 0) {
                puts("Veuillez d'abord faire une inscription!!!");
                return;
            }
            printf("Veuillez entrer votre identifiant, votre mot de passe et le montant à recharger: \n");
            do {
                printf("Votre identifiant : ");
                scanf("%d", &id);
            } while (id < 0);

            do {
                printf("\nVeuillez entrer votre mot de passe: ");
                fgets(motdepasse, sizeof(motdepasse), stdin);
                 motdepasse[strcspn(motdepasse, "\n")] = '\0';
            } while (strlen(motdepasse) < 8);

            do {
                printf("Veuillez saisir le montant a recharger (minimum 100 FCFA) : ");
                scanf("%f", &montant);
            } while (montant < 100);

            estEtudiant = false;

            recharge_solde(estEtudiant, personnelAdmin, etudiant, id, motdepasse, montant);
            break;

        case 2:
            if (etudiant->taille == 0) {
                puts("Veuillez d'abord faire une inscription!!!");
                return;
            }
            printf("Veuillez entrer votre identifiant, votre mot de passe et le montant a recharger: \n");
            do {
                printf("Votre identifiant : ");
                scanf("%d", &id);
            } while (id < 0);

            do {
                printf("\nVeuillez entrer votre mot de passe: ");
                fgets(motdepasse, sizeof(motdepasse), stdin);
                motdepasse[strcspn(motdepasse, "\n")] = '\0';
            } while (strlen(motdepasse) < 8);

            do {
                printf("Veuillez saisir le montant a recharger (minimum 100 FCFA) : ");
                scanf("%f", &montant);
            } while (montant < 100);

            estEtudiant = true;
            recharge_solde(estEtudiant, personnelAdmin, etudiant, id, motdepasse, montant);
            break;

        case 0:
            return;

        default:
            puts("Choix invalide !!!");
            break;
    }
}

file *enfile_ajoutEtudiant(file *etudiant, personne *pers) {
    if (etudiant->taille == 0) {
        pers->id = 1;
    } else {
        pers->id = etudiant->taille + 1;
    }

    if (etudiant->taille == 0) {
        etudiant->tete = pers;
        etudiant->queue = pers;
    } else {
        etudiant->queue->next = pers;
        etudiant->queue = pers;
    }

    etudiant->taille++;
    pers->next = NULL;

    return etudiant;
}

personne* saisiePersonne(bool vraiFauxEtudiant) {
    char fonction[100];
    personne *pers = (personne *)malloc(sizeof(personne));
    if (pers == NULL) {
        perror("Erreur d'allocation de memoire");
        return NULL;
    }

    if (vraiFauxEtudiant==true)
    {
        strcpy(fonction, "filiere");
    }
    else
    {
        strcpy(fonction, "profession");
    }

    printf("Entrez le prenom : ");
    fgets(pers->prenom, 100, stdin);
    pers->prenom[strcspn(pers->prenom, "\n")] = '\0';

    printf("Entrez le nom : ");
    fgets(pers->nom, 100, stdin);
    pers->nom[strcspn(pers->nom, "\n")] = '\0';

    printf("Entrez la %s : ",fonction);
    fgets(pers->profession, 100, stdin);
    pers->profession[strcspn(pers->profession, "\n")] = '\0';

    printf("Entrez le contact : ");
    fgets(pers->contact, 20, stdin);
    pers->contact[strcspn(pers->contact, "\n")] = '\0';

    do
    {
        printf("Entrez le mot de passe : ");
        fgets(pers->motPasse, 100, stdin);
        pers->motPasse[strcspn(pers->motPasse, "\n")] = '\0';
    }while(strlen(pers->motPasse)<8);


    pers->solde = 0.0;
    pers->estEtudiant = vraiFauxEtudiant;
    pers->nombrePlatsReserves=0;

    return pers;
}

pile* empile_ajoutPersonnelAdmin(pile *personnelAdmin, personne *pers) {
    pers->id = personnelAdmin->taille + 1;

    pers->next = personnelAdmin->sommet;
    personnelAdmin->sommet = pers;
    personnelAdmin->taille++;

    return personnelAdmin;
}

void recharge_solde(bool estEtudiant, pile *personnelAdmin, file *etudiant, int id, char motdepasse[100], float montant) {
    personne *pers = NULL;
    int cpt=0;

    if (estEtudiant==true)
        {
        personne *temp = etudiant->tete;
        while (temp != NULL) {
            if (temp->id == id && strcmp(temp->motPasse, motdepasse) == 0) {
                pers = temp;
                cpt=1;
                break;
            }
            temp = temp->next;
        }
        if (pers != NULL) {
        pers->solde += montant;
        printf("Recharge reussi! Nouveau solde: %.2f FCFA\n", pers->solde);
        }
        }
    else
        {
            personne *temp = personnelAdmin->sommet;
            while (temp != NULL)
            {
                if (temp->id == id && strcmp(temp->motPasse, motdepasse) == 0)
                {
                    pers = temp;
                    cpt=1;
                    break;
                }
                temp = temp->next;
            }
            if (pers != NULL)
            {
            pers->solde += montant;
            printf("Recharge reussi! Nouveau solde: %.2f FCFA\n", pers->solde);
            }
        }


    if (cpt==0)
        {
        printf("Identifiant ou mot de passe incorrect!\n");
        }
}


liste *reservationPlat(bool estEtudiant, pile *personnelAdmin, file *etudiant, liste *historique, int id, char motdepasse[100], int N) {
    personne *pers = NULL;
    float cota = estEtudiant ? 100 : 200;

    if (historique == NULL) {
        historique = (liste*)malloc(sizeof(liste));
        if (historique == NULL) {
            perror("Erreur de memoire pour historique");
            exit(EXIT_FAILURE);
        }
    }

    personne *temp = estEtudiant ? etudiant->tete : personnelAdmin->sommet;
    while (temp != NULL) {
        if (temp->id == id && strcmp(temp->motPasse, motdepasse) == 0) {
            pers = temp;
            break;
        }
        temp = temp->next;
    }

    if (pers == NULL) {
        printf("Identifiant ou mot de passe incorrect!\n");
        return historique;
    }

    if (pers->solde < N * cota) {
        printf("Solde insuffisant! Veuillez recharger votre solde\n");
        return historique;
    }

    if (pers->nombrePlatsReserves + N > 3) {
        printf("Vous avez atteint le nombre maximal de reservations de plats (3).\n");
        return historique;
    }

    pers->solde -= N * cota;
    pers->nombrePlatsReserves += N;

    liste *new_reservation = (liste *)malloc(sizeof(liste));
    if (new_reservation == NULL) {
        perror("Erreur de mémoire");
        exit(EXIT_FAILURE);
    }

    new_reservation->identifiant = pers->id;
    new_reservation->nbrPlatReserver = N;
    new_reservation->estEtudiant = estEtudiant;

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    snprintf(new_reservation->dateReservation, sizeof(new_reservation->dateReservation), "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);

    strcpy(new_reservation->nom, pers->nom);
    strcpy(new_reservation->prenom, pers->prenom);
    strcpy(new_reservation->contact, pers->contact);

    new_reservation->next = historique->next;
    historique->next = new_reservation;

    printf("Reservation effectuee avec succes!\n");
    return historique;
}
void affiche_tout_historique(liste *historique) {
    liste *temp = historique->next;
    if (temp == NULL) {
        puts("L'historique est vide!");
        return;
    }
    while (temp != NULL) {
        printf("%s avec ID %d, %s %s a fait une reservation de %d plat(s) le %s\n",
            temp->estEtudiant ? "Etudiant" : "Personnel administratif",
            temp->identifiant, temp->nom, temp->prenom, temp->nbrPlatReserver, temp->dateReservation);
        temp = temp->next;
    }
    return;
}

void affiche_en_fonction(liste *historique, bool estEtudiant) {
    liste *temp = historique->next;
    if (temp == NULL) {
        puts("L'historique est vide!");
        return;
    }
    while (temp != NULL) {
        if (temp->estEtudiant == estEtudiant) {
            printf("%s avec ID %d, %s %s a fait une reservation de %d plat(s) le %s\n",
                temp->estEtudiant ? "Etudiant" : "Personnel administratif",
                temp->identifiant, temp->nom, temp->prenom, temp->nbrPlatReserver, temp->dateReservation);
        }
        temp = temp->next;
    }
    return;
}

void historique_menu(liste *historique, pile* personnelAdmin, file* etudiant)
{
    int choix;
    puts("|==============HISTORIQUE DES CONSOMMATIONS====|");
    puts("|    1 - Personnel administratif               |");
    puts("|    2 - Etudiant                              |");
    puts("|    3 - Tout afficher                         |");
    puts("|    0 - Retour                                |");
    puts("|==============================================|");

    do {
        printf("Votre choix: ");
        scanf("%d", &choix);
    } while (choix <0 || choix > 3);

    switch (choix) {
        case 1:
            if (personnelAdmin->taille == 0) {
                puts("Veuillez d'abord faire une reservation!!!");
                return;
            }
            affiche_en_fonction(historique, false);
            break;
        case 2:
            if (etudiant->taille == 0) {
                puts("Veuillez d'abord faire une reservation!!!");
                return;
            }
            affiche_en_fonction(historique, true);
            break;
        case 3:
            if (etudiant->taille == 0 && personnelAdmin->taille == 0) {
                puts("Veuillez d'abord faire une reservation!!!");
                return;
            }
            affiche_tout_historique(historique);
            break;
        case 0:
            return;
    }
}
//******************************************************************
void reservation_plats_menu(pile *personnelAdmin, file *etudiant, liste *historique) {
    int choix, test1, id, N;
    char motdepasse[100];
    bool estEtudiant;
    personne *pers;

    puts("|================= Reservation de plats ==================|");
    puts("|   Bienvenue au restaurant universitaire !!!             |");
    puts("|   Vous pouvez réserver au maximum 3 plats aujourd'hui ! |");
    puts("|   1 - Personnel administratif (200 FCFA par plat)       |");
    puts("|   2 - Étudiant (100 FCFA par plat)                      |");
    puts("|   0 - Retour                                            |");
    puts("|===================== MERCI =============================|");

    do {
        printf("Votre choix : ");
        test1 = scanf("%d", &choix);
        while (getchar() != '\n');
    } while (test1 == 0);

    if (choix == 0) return;


    if (choix == 1) {
        if (personnelAdmin->taille == 0) {
            puts("Veuillez d'abord faire une inscription !!!");
            return;
        }
        estEtudiant = false;
    } else if (choix == 2) {
        if (etudiant->taille == 0) {
            puts("Veuillez d'abord faire une inscription !!!");
            return;
        }
        estEtudiant = true;
    } else {
        puts("Choix invalide !!!");
        return;
    }

    printf("Veuillez entrer votre identifiant et votre mot de passe : \n");
    do {
        printf("Votre identifiant : ");
        scanf("%d", &id);
        while (getchar() != '\n');
    } while (id < 0);

    do {
        printf("Veuillez entrer votre mot de passe : ");
        fgets(motdepasse, sizeof(motdepasse), stdin);
        motdepasse[strcspn(motdepasse, "\n")] = '\0';
    } while (strlen(motdepasse) < 8);


    pers = rechercherPar_id(estEtudiant ? (void *)etudiant : (void *)personnelAdmin, id);
    if (pers == NULL) {
        printf("Identifiant incorrect !\n");
        return;
    }

    if (pers->nombrePlatsReserves >= 3) {
        printf("Vous avez deja fait le maximum de reservations de plats pour aujourd'hui.\n");
        return;
    }

    do {
        printf("Veuillez saisir le nombre de plats a reserver (1 a 3) : ");
        scanf("%d", &N);
        while (getchar() != '\n');
    } while (N < 1 || N > 3 || pers->nombrePlatsReserves + N > 3);

    int prix = estEtudiant ? 100 * N : 200 * N;
    printf("Vous voulez reserver %d plat(s), cette operation vous coutera %d FCFA.\n", N, prix);
    printf("1 - Confirmer la reservation\n0 - Annuler\n");

    do {
        printf("Votre choix : ");
        test1 = scanf("%d", &choix);
        while (getchar() != '\n');
    } while (test1 == 0);

    if (choix == 1) {
        historique = reservationPlat(estEtudiant, personnelAdmin, etudiant, historique, id, motdepasse, N);
        printf("Reservation confirmee !\n");
    } else {
        printf("Reservation annulee.\n");
    }
}

personne* rechercherPar_id(void *list, int id) {
    personne *temp;
    if (list == NULL) return NULL;

    pile *p = (pile*) list;
    file *f = (file*) list;

    if (p->taille > 0) {
        temp = p->sommet;
    } else {
        temp = f->tete;
    }

    while (temp != NULL) {
        if (temp->id == id) {
            return temp;
        }
        temp = temp->next;
    }

    return NULL;
}


/// les fonctions pour vider l'espace memoire
void suppression_defilement_etudiant(file *etudiant) {
    personne *temp;
    while (etudiant->tete != NULL) {
        temp = etudiant->tete;
        etudiant->tete = etudiant->tete->next;
        free(temp);
    }
    etudiant->queue = NULL;
    etudiant->taille = 0;
}

void suppression_listeHistorique(liste *historique) {
    liste *temp;
    while (historique != NULL) {
        temp = historique;
        historique = historique->next;
        free(temp);
    }
}

void suppression_depilement_personnelAdmin(pile *personnelAdmin) {
    personne *temp;
    while (personnelAdmin->sommet != NULL) {
        temp = personnelAdmin->sommet;
        personnelAdmin->sommet = personnelAdmin->sommet->next;
        free(temp);
    }
    personnelAdmin->taille = 0;
}
