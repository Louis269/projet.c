#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int cx;
    int cy;
    int r;
} circle;


int main() {
    // On crée le cercle dans la mémoire
    circle *c = malloc(sizeof(circle)); // allocation dynamique

    if (c == NULL) {
        printf("Erreur d’allocation mémoire.\n");
        return 1;
    }

    // On accède aux membres avec "->" car c est un pointeur
    c->cx = 100;
    c->cy = 100;
    c->r = 50;

    FILE *f = fopen("cercle.svg", "w"); // créer un fichier SVG
    if (f == NULL) {
        printf("Erreur lors de la création du fichier.\n");
        free(c);
        return 1;
    }

    // Écriture de l’en-tête SVG
    fprintf(f, "<svg width=\"200\" height=\"200\ xmlns=\"http://www.w3.org/2000/svg\">\n");

    // Écriture du cercle
    fprintf(f, "  <circle cx=\"%d\" cy=\"%d\" r=\"%d\" stroke=\"black\" stroke-width=\"2\" fill=\"red\" />\n",
            c->cx, c->cy, c->r);

    // Fermeture de la balise SVG
    fprintf(f, "</svg>\n");

    fclose(f);
    free(c); //Libération de mémoire
    printf("Fichier cercle.svg créé avec succès !\n");

    return 0;
}
