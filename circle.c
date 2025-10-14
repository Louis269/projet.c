#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int cx;
    int cy;
    int r;
    char color[20];
} Circle;

int main() {
    Circle *c = malloc(sizeof(Circle)); // allocation dynamique

    if (c == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        return 1;
    }

    // --- Interaction avec l'utilisateur ---
    printf("=== Création d'un cercle SVG interactif ===\n");
    printf("Entrez la position du centre (cx) : ");
    scanf("%d", &c->cx);
    printf("Entrez la position du centre (cy) : ");
    scanf("%d", &c->cy);
    printf("Entrez le rayon (r) : ");
    scanf("%d", &c->r);
    printf("Entrez la couleur initiale (ex: red, blue, #ff0000) : ");
    scanf("%19s", c->color);

    FILE *f = fopen("circle.svg", "w");//création du fichier
    if (f == NULL) {
        printf("Erreur lors de la création du fichier.\n");
        free(c);
        return 1;
    }
     // --- SVG interactif simplifié (changement de couleur + déplacement) ---
    fprintf(f,
        "<svg width= '100%%' height= '100%%' xmlns='http://www.w3.org/2000/svg'>\n"
        "  <circle id='c' cx='%d' cy='%d' r='%d' fill='%s' stroke='black' stroke-width='2'/>\n"
        "  <script><![CDATA[\n"
        "    const c = document.getElementById('c');\n"
        "    let drag = false, dx = 0, dy = 0;\n"
        "    c.onclick = () => { c.setAttribute('fill', c.getAttribute('fill') === 'red' ? 'blue' : 'red'); };\n"
        "    c.onmousedown = e => { drag = true; dx = e.clientX - c.cx.baseVal.value; dy = e.clientY - c.cy.baseVal.value; };\n"
        "    window.onmouseup = () => drag = false;\n"
        "    window.onmousemove = e => { if(drag){ c.setAttribute('cx', e.clientX - dx); c.setAttribute('cy', e.clientY - dy); } };\n"
        "  ]]></script>\n"
        "</svg>\n",
        c->cx, c->cy, c->r, c->color
    );

    fclose(f);
    free(c);
    printf("Fichier circle.svg créé avec succès !\n");
    printf(" Ouvrez-le dans un navigateur pour déplacer et colorier le cercle.\n");
    return 0;
}
