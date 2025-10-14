#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int cx, cy, r;
} Circle;

typedef struct {
    int x, y, size;
} Square;

typedef struct {
    int x[10], y[10], n;
} Polygon;

typedef union {
    Circle circle;
    Square square;
    Polygon polygon;
} ShapeData;

typedef struct {
    char type;       // 'C' = Cercle, 'S' = Carré, 'P' = Polygone
    ShapeData data;
} Shape;

int main() {
    Shape forme;
    printf("Choisis une forme : (C): cercle, (S): carré, (P): pentagone : ");
    scanf(" %c", &forme.type); // Espace avant %c pour ignorer les retours à la ligne

    FILE *f = fopen("forme.svg", "w");
    if (!f) return 1;

    fprintf(f, "<svg width='100%%' height='100%%' xmlns='http://www.w3.org/2000/svg'>\n");

    // Création de la forme selon le choix
    if (forme.type == 'C' || forme.type == 'c') {
        forme.data.circle.cx = 100;
        forme.data.circle.cy = 100;
        forme.data.circle.r = 50;
        fprintf(f, "<circle id='forme' cx='%d' cy='%d' r='%d' fill='blue' stroke='black' stroke-width='2'/>\n",
                forme.data.circle.cx, forme.data.circle.cy, forme.data.circle.r);
    }
    else if (forme.type == 'S' || forme.type == 's') {
        forme.data.square.x = 100;
        forme.data.square.y = 100;
        forme.data.square.size = 100;
        fprintf(f, "<rect id='forme' x='%d' y='%d' width='%d' height='%d' fill='red' stroke='black' stroke-width='2'/>\n",
                forme.data.square.x, forme.data.square.y,
                forme.data.square.size, forme.data.square.size);
    }
    else if (forme.type == 'P' || forme.type == 'p') {
        forme.data.polygon.n = 5;
        forme.data.polygon.x[0]=100; forme.data.polygon.y[0]=10;
        forme.data.polygon.x[1]=190; forme.data.polygon.y[1]=60;
        forme.data.polygon.x[2]=160; forme.data.polygon.y[2]=180;
        forme.data.polygon.x[3]=40;  forme.data.polygon.y[3]=180;
        forme.data.polygon.x[4]=10;  forme.data.polygon.y[4]=60;

        fprintf(f, "<polygon id='forme' points='");
        for (int i=0; i<forme.data.polygon.n; i++)
            fprintf(f, "%d,%d ", forme.data.polygon.x[i], forme.data.polygon.y[i]);
        fprintf(f, "' fill='green' stroke='black' stroke-width='2'/>\n");
    }
    else {
        printf("Erreur : forme inconnue.\n");
        fclose(f);
        return 1;
    }

    // Script d’interaction
    fprintf(f,
        "<script><![CDATA[\n"
        "const forme = document.getElementById('forme');\n"
        "let drag=false, dx=0, dy=0;\n"
        "forme.onclick=()=>{\n"
        "  const c = forme.getAttribute('fill');\n"
        "  forme.setAttribute('fill', c==='blue'||c==='red'||c==='green'?'orange':'blue');\n"
        "};\n"
        "forme.onmousedown=e=>{drag=true; dx=e.clientX; dy=e.clientY;};\n"
        "window.onmouseup=()=>drag=false;\n"
        "window.onmousemove=e=>{\n"
        "  if(!drag) return;\n"
        "  const moveX=e.clientX-dx, moveY=e.clientY-dy;\n"
        "  dx=e.clientX; dy=e.clientY;\n"
        "  if(forme.tagName==='circle'){\n"
        "    forme.setAttribute('cx', parseFloat(forme.getAttribute('cx'))+moveX);\n"
        "    forme.setAttribute('cy', parseFloat(forme.getAttribute('cy'))+moveY);\n"
        "  } else if(forme.tagName==='rect'){\n"
        "    forme.setAttribute('x', parseFloat(forme.getAttribute('x'))+moveX);\n"
        "    forme.setAttribute('y', parseFloat(forme.getAttribute('y'))+moveY);\n"
        "  } else if(forme.tagName==='polygon'){\n"
        "    let pts=forme.getAttribute('points').trim().split(' ');\n"
        "    for(let i=0;i<pts.length;i++){\n"
        "      let [px,py]=pts[i].split(',').map(Number);\n"
        "      pts[i]=(px+moveX)+','+(py+moveY);\n"
        "    }\n"
        "    forme.setAttribute('points', pts.join(' '));\n"
        "  }\n"
        "}\n"
        "]]></script>\n"
    );

    fprintf(f, "</svg>");
    fclose(f);

    printf("SVG généré avec succès : forme.svg\n");
    return 0;
}
