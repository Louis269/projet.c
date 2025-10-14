#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct{
    int cx;
    int cy;
    int size;
}Rectangle;

int main(){
    Rectangle *c = malloc(sizeof(Rectangle));

    if (c == NULL){
        printf("Erreur d'allocation mémoire.\n");
        return 1;
    }
    cx = 50;
    cy = 100;
    size = 20;

    FILE *f = fopen("Rectangle.svg", "w");
    if (f == NULL) {
        printf("Erreur lors de la création du fichier.\n");
        free(c);
        return 1;
    }

    fprintf(f, "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">\n");
    fprintf(f, "  <rectangle cx=\"%d\" cy=\"%d\" r=\"%d\" stroke=\"black\" stroke-width=\"2\" fill=\"red\" />\n",
            c->cx, c->cy, c->r);
    fprintf(f, "</svg>\n");

    fclose(f);
    free(c);
    printf("Fichier Square.svg créé avec succès !\n");

    return 0;
}