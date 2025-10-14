#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int x;          // coin supérieur gauche
    int y;
    int size;       // largeur et hauteur
    char color[20];
} Square;

int main() {
    Square *s = malloc(sizeof(Square));
    if (!s) {
        printf("Erreur d'allocation mémoire.\n");
        return 1;
    }

    // --- Saisie utilisateur ---
    printf("=== Création d'un carré SVG interactif ===\n");
    printf("Entrez la position du coin supérieur gauche (x) : ");
    scanf("%d", &s->x);
    printf("Entrez la position du coin supérieur gauche (y) : ");
    scanf("%d", &s->y);
    printf("Entrez la taille du carré : ");
    scanf("%d", &s->size);
    printf("Entrez la couleur initiale (ex: red, blue, green, #ff0000) : ");
    scanf("%19s", s->color);

    FILE *f = fopen("carre_interactif.svg", "w");
    if (!f) {
        printf("Erreur lors de la création du fichier.\n");
        free(s);
        return 1;
    }

    // --- SVG interactif pour le carré ---
    fprintf(f,
        "<svg width='100%%' height='100%%' xmlns='http://www.w3.org/2000/svg'>\n"
        "  <rect id='r' x='%d' y='%d' width='%d' height='%d' fill='%s' stroke='black' stroke-width='2'/>\n"
        "  <script><![CDATA[\n"
        "    const r = document.getElementById('r');\n"
        "    let drag = false, dx = 0, dy = 0;\n"
        "    r.onclick = () => { r.setAttribute('fill', r.getAttribute('fill') === 'red' ? 'blue' : 'red'); };\n"
        "    r.onmousedown = e => { drag = true; dx = e.clientX - r.x.baseVal.value; dy = e.clientY - r.y.baseVal.value; };\n"
        "    window.onmouseup = () => drag = false;\n"
        "    window.onmousemove = e => { if(drag){ r.setAttribute('x', e.clientX - dx); r.setAttribute('y', e.clientY - dy); } };\n"
        "  ]]></script>\n"
        "</svg>\n",
        s->x, s->y, s->size, s->size, s->color
    );

    fclose(f);
    free(s);

    printf(" Fichier 'carre_interactif.svg' créé avec succès !\n");
    printf(" Ouvrez-le dans un navigateur pour déplacer et colorer le carré.\n");

    return 0;
}