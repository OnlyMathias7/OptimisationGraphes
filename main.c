#include <stdio.h>
#include <stdlib.h>
#include "prototype.h"


int main(int argc, char *argv[]){

    char filename[20];
    MatAdjacence m;

    printf("\n Entrer le nom du fichier : ");
	scanf("%s", filename);
	if (readFile2(filename, &m) == 0) return 0;
    printf("\n");
    afficheMatrice(m.mat, m.nbSom, m.nbSom);


    //exerciceTestFloyd(m);
    //exerciceTestBellman(m);
    //exerciceTestDijkstra(m);
    exerciceTestFord(m);
    //execiceFordFulkhensen(m);

    //int **matrice;
    //fermetureTransitiveMatAdj(m, matrice);
    
    //exerciceTriTopologique(m);
    
    //exerice2(m);

    //exerciceParcours(m);

    return 0;
}