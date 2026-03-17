#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_TRANSACTIONS 100

typedef struct {
    char nom[50];
    char prenom[50];
    char email[100];
    char motDePasse[50];
    double solde;
} Utilisateur;

typedef struct {
    char email[100];
    double montant;
    char type[10];
} Transaction;

Utilisateur utilisateurs[MAX_USERS];
Transaction transactions[MAX_TRANSACTIONS];
int nombreUtilisateurs = 0;
int nombreTransactions = 0;

void sauvegarderUtilisateurs() {
    FILE *f = fopen("utilisateurs.dat", "wb");
    if (f) {
        fwrite(&nombreUtilisateurs, sizeof(int), 1, f);
        fwrite(utilisateurs, sizeof(Utilisateur), nombreUtilisateurs, f);
        fclose(f);
    }
}

void chargerUtilisateurs() {
    FILE *f = fopen("utilisateurs.dat", "rb");
    if (f) {
        fread(&nombreUtilisateurs, sizeof(int), 1, f);
        fread(utilisateurs, sizeof(Utilisateur), nombreUtilisateurs, f);
        fclose(f);
    }
}

void sauvegarderTransactions() {
    FILE *f = fopen("transactions.dat", "wb");
    if (f) {
        fwrite(&nombreTransactions, sizeof(int), 1, f);
        fwrite(transactions, sizeof(Transaction), nombreTransactions, f);
        fclose(f);
    }
}

void chargerTransactions() {
    FILE *f = fopen("transactions.dat", "rb");
    if (f) {
        fread(&nombreTransactions, sizeof(int), 1, f);
        fread(transactions, sizeof(Transaction), nombreTransactions, f);
        fclose(f);
    }
}

void ajouterUtilisateur() {
    if (nombreUtilisateurs >= MAX_USERS) {
        printf("Limite d'utilisateurs atteinte.\n");
        return;
    }
    printf("Nom : ");
    scanf("%s", utilisateurs[nombreUtilisateurs].nom);
    printf("Prénom : ");
    scanf("%s", utilisateurs[nombreUtilisateurs].prenom);
    printf("Email : ");
    scanf("%s", utilisateurs[nombreUtilisateurs].email);
    printf("Mot de passe : ");
    scanf("%s", utilisateurs[nombreUtilisateurs].motDePasse);
    utilisateurs[nombreUtilisateurs].solde = 0.0;
    nombreUtilisateurs++;
    sauvegarderUtilisateurs();
    printf("Utilisateur ajouté avec succès.\n");
}

void afficherUtilisateurs() {
    for (int i = 0; i < nombreUtilisateurs; i++) {
        printf("%d. %s %s, Email: %s, Solde: %.2f\n",
               i + 1,
               utilisateurs[i].nom,
               utilisateurs[i].prenom,
               utilisateurs[i].email,
               utilisateurs[i].solde);
    }
}

void deposerArgent() {
    char email[100];
    double montant;
    printf("Email de l'utilisateur : ");
    scanf("%s", email);
    printf("Montant à déposer : ");
    scanf("%lf", &montant);

    for (int i = 0; i < nombreUtilisateurs; i++) {
        if (strcmp(utilisateurs[i].email, email) == 0) {
            utilisateurs[i].solde += montant;
            strcpy(transactions[nombreTransactions].email, email);
            transactions[nombreTransactions].montant = montant;
            strcpy(transactions[nombreTransactions].type, "Dépôt");
            nombreTransactions++;
            sauvegarderUtilisateurs();
            sauvegarderTransactions();
            printf("Dépôt réussi.\n");
            return;
        }
    }
    printf("Utilisateur non trouvé.\n");
}

void afficherHistorique() {
    for (int i = 0; i < nombreTransactions; i++) {
        printf("Email: %s, Type: %s, Montant: %.2f\n",
               transactions[i].email,
               transactions[i].type,
               transactions[i].montant);
    }
}

int main() {
    chargerUtilisateurs();
    chargerTransactions();
    int choix;
    do {
        printf("\n1. Ajouter utilisateur\n");
        printf("2. Afficher utilisateurs\n");
        printf("3. Déposer de l'argent\n");
        printf("4. Afficher historique\n");
        printf("5. Quitter\n");
        printf("Choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: ajouterUtilisateur(); break;
            case 2: afficherUtilisateurs(); break;
            case 3: deposerArgent(); break;
            case 4: afficherHistorique(); break;
            case 5: printf("Au revoir !\n"); break;
            default: printf("Choix invalide.\n");
        }
    } while (choix != 5);
    return 0;
}
