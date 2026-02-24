#include <stdio.h>
#include <stdlib.h>
#include "prototype.h"


void triTopologiqueMatAdj(MatAdjacence m, File *file, int *circuit){
    int n = m.nbSom;
    int *tabpredecesseur;
    Liste M;
    File autre;
    initFile(&autre);
    int cmpt=0;
    int sommet;
    int sommetsucceseur;
    initFile(&M);
    allocTab(n, &tabpredecesseur);
    initTableau(tabpredecesseur, m.nbSom, 0);
    afficheTab(tabpredecesseur, n);
    for (int i = 0; i < n; i++)
    {
        tabpredecesseur[i]=cmpPredecesseurSommet(m, i+1);
    }
    afficheTab(tabpredecesseur, n);


    for (int i = 0; i < n; i++){
        if(tabpredecesseur[i]==0){
            inserOrdreCroissant(&M, i+1);
        }
    }

    while (!estVideListe(M)){
        cmpt++;
        sommet = SommetFile(M);
        defile(&M);
        tabpredecesseur[sommet-1]--;
        afficheTab(tabpredecesseur, n);
        emfile(file, sommet);

        //On cherche tous les successeur du sommet
        int compt = cmpTelementLigneMatrice(m.mat,sommet-1, m.nbSom , &autre);
        while (!estVideListe(autre)){
            sommetsucceseur = SommetFile(autre);
            tabpredecesseur[sommetsucceseur-1]--;
            afficheTab(tabpredecesseur, n);
            if(tabpredecesseur[sommetsucceseur-1]==0){
                inserOrdreCroissant(&M, sommetsucceseur);
            }
            defile(&autre);
        }
    }
    
    *circuit = (cmpt<n);

    if(*circuit){
        suppListe(file);
        initFile(file);
    }
    

}

void exerciceTriTopologique(MatAdjacence m){
    File file;
    initFile(&file);
    int circuit;
    printf("\n");
    triTopologiqueMatAdj(m, &file, &circuit);
    afficheListe(file);
}