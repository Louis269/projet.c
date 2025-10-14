#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int main() {
    // Coordonnées du pentagone
    int x[] = {100, 190, 160, 40, 10};
    int y[] = {10, 60, 180, 180, 60};
    int n = 5;

    FILE *f = fopen("pentagone.svg", "w");
    if (!f) return 1;

    // Ouverture du SVG
    fprintf(f,"<svg width='100%%' height='100%%' xmlns='http://www.w3.org/2000/svg'>\n" );

    // Pentagone avec id
    fprintf(f, "<polygon id='pentagon' points=\"");
    for(int i = 0; i < n; i++)
        fprintf(f, "%d,%d ", x[i], y[i]);
    fprintf(f, "\" style=\"fill:green;stroke:black;stroke-width:2\" />\n");

    // Script interaction (clic + drag)
    fprintf(f,
        "<script><![CDATA[\n"
        "const pent = document.getElementById('pentagon');\n"
        "let drag=false, dx=0, dy=0;\n"
        "pent.onclick=()=>{pent.setAttribute('fill', pent.getAttribute('fill')==='green'?'red':'green');};\n"
        "pent.onmousedown=e=>{drag=true; dx=e.clientX; dy=e.clientY;};\n"
        "window.onmouseup=()=>drag=false;\n"
        "window.onmousemove=e=>{\n"
        " if(drag){\n"
        "  let moveX=e.clientX-dx, moveY=e.clientY-dy;\n"
        "  dx=e.clientX; dy=e.clientY;\n"
        "  let pts=pent.getAttribute('points').trim().split(' ');\n"
        "  for(let i=0;i<pts.length;i++){\n"
        "   let [px,py]=pts[i].split(',').map(Number);\n"
        "   pts[i]=(px+moveX)+','+(py+moveY);\n"
        "  }\n"
        "  pent.setAttribute('points', pts.join(' '));\n"
        " }\n"
        "}\n"
        "]]></script>\n"
    );

    fprintf(f, "</svg>");
    fclose(f);

    return 0;
}
