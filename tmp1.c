#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Définition des structures
typedef struct Etudiant {
    int id;
    char nom[50];
    float solde;
    int plats_reserves;
    struct Etudiant *suivant;
} Etudiant;

typedef struct PersonnelAdmin {
    int id;
    char nom[50];
    float solde;
    int plats_reserves;
    struct PersonnelAdmin *suivant;
} PersonnelAdmin;

typedef struct Historique {
    int id;
    char nom[50];
    char action[50];
    struct Historique *suivant;
} Historique;

// Fonctions d'ajout et gestion
Etudiant* ajouterEtudiant(Etudiant *tete, int id, char *nom, float solde) {
    Etudiant *nouveau = (Etudiant*) malloc(sizeof(Etudiant));
    if (!nouveau) return tete;
    nouveau->id = id;
    strcpy(nouveau->nom, nom);
    nouveau->solde = solde;
    nouveau->plats_reserves = 0;
    nouveau->suivant = tete;
    return nouveau;
}

PersonnelAdmin* ajouterPersonnel(PersonnelAdmin *tete, int id, char *nom, float solde) {
    PersonnelAdmin *nouveau = (PersonnelAdmin*) malloc(sizeof(PersonnelAdmin));
    if (!nouveau) return tete;
    nouveau->id = id;
    strcpy(nouveau->nom, nom);
    nouveau->solde = solde;
    nouveau->plats_reserves = 0;
    nouveau->suivant = tete;
    return nouveau;
}

Historique* ajouterHistorique(Historique *tete, int id, char *nom, char *action) {
    Historique *nouveau = (Historique*) malloc(sizeof(Historique));
    if (!nouveau) return tete;
    nouveau->id = id;
    strcpy(nouveau->nom, nom);
    strcpy(nouveau->action, action);
    nouveau->suivant = tete;
    return nouveau;
}

void reserverPlat(Etudiant *etudiant, PersonnelAdmin *personnel, Historique **historique, int id, int type) {
    char action[100];
    if (type == 1) {
        while (etudiant) {
            if (etudiant->id == id) {
                if (etudiant->solde >= 1000) {
                    etudiant->solde -= 1000;
                    etudiant->plats_reserves++;
                    sprintf(action, "Reserve un plat. Solde restant: %.2f", etudiant->solde);
                    *historique = ajouterHistorique(*historique, id, etudiant->nom, action);
                } else {
                    printf("Solde insuffisant !\n");
                }
                return;
            }
            etudiant = etudiant->suivant;
        }
    } else {
        while (personnel) {
            if (personnel->id == id) {
                if (personnel->solde >= 1000) {
                    personnel->solde -= 1000;
                    personnel->plats_reserves++;
                    sprintf(action, "Reserve un plat. Solde restant: %.2f", personnel->solde);
                    *historique = ajouterHistorique(*historique, id, personnel->nom, action);
                } else {
                    printf("Solde insuffisant !\n");
                }
                return;
            }
            personnel = personnel->suivant;
        }
    }
    printf("Utilisateur introuvable !\n");
}

void consommerPlat(Etudiant *etudiant, PersonnelAdmin *personnel, Historique **historique, int id, int type) {
    char plat[50];
    printf("Choisissez un plat : (1) Riz, (2) Haricot, (3) Spaghetti, (4) Tot\n");
    int choix;
    scanf("%d", &choix);
    switch (choix) {
        case 1: strcpy(plat, "Riz"); break;
        case 2: strcpy(plat, "Haricot"); break;
        case 3: strcpy(plat, "Spaghetti"); break;
        case 4: strcpy(plat, "Tot"); break;
        default: printf("Choix invalide !\n"); return;
    }

    char action[100];
    if (type == 1) {
        while (etudiant) {
            if (etudiant->id == id) {
                if (etudiant->plats_reserves > 0) {
                    etudiant->plats_reserves--;
                    sprintf(action, "A consomme %s. Plats restants: %d", plat, etudiant->plats_reserves);
                    *historique = ajouterHistorique(*historique, id, etudiant->nom, action);
                } else {
                    printf("Aucun plat reserve !\n");
                }
                return;
            }
            etudiant = etudiant->suivant;
        }
    } else {
        while (personnel) {
            if (personnel->id == id) {
                if (personnel->plats_reserves > 0) {
                    personnel->plats_reserves--;
                    sprintf(action, "A consomme %s. Plats restants: %d", plat, personnel->plats_reserves);
                    *historique = ajouterHistorique(*historique, id, personnel->nom, action);
                } else {
                    printf("Aucun plat reserve !\n");
                }
                return;
            }
            personnel = personnel->suivant;
        }
    }
    printf("Utilisateur introuvable !\n");
}

void afficherHistorique(Historique *historique) {
    while (historique) {
        printf("ID: %d, Nom: %s, Action: %s\n", historique->id, historique->nom, historique->action);
        historique = historique->suivant;
    }
}

int main() {
    Etudiant *etudiants = NULL;
    PersonnelAdmin *personnels = NULL;
    Historique *historique = NULL;

    etudiants = ajouterEtudiant(etudiants, 1, "Alice", 5000);
    personnels = ajouterPersonnel(personnels, 2, "Prof Jean", 8000);

    reserverPlat(etudiants, personnels, &historique, 1, 1);
    consommerPlat(etudiants, personnels, &historique, 1, 1);
    afficherHistorique(historique);

    return 0;
}






void reservation_plats_menu(pile *personnelAdmin, file *etudiant, liste *historique) {
    int choix, test1, id, N;
    char motdepasse[100];
    bool estEtudiant;
    personne *pers;

    puts("|================= Reservation de plats ===================|");
    puts("|   Bienvenue au restaurant universitaire !!!             |");
    puts("|   Vous pouvez réserver au maximum 3 plats aujourd'hui ! |");
    puts("|   1 - Personnel administratif (200 FCFA par plat)       |");
    puts("|   2 - Étudiant (100 FCFA par plat)                      |");
    puts("|   0 - Retour                                           |");
    puts("|===================== MERCI ============================|");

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

    pers = findPersonById(estEtudiant ? (void *)etudiant : (void *)personnelAdmin, id);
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
    printf("1 - Confirmer la réservation\n0 - Annuler\n");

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

personne* findPersonById(void *list, int id) {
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
