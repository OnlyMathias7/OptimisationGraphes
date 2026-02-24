#include "prototype.h"
#include <stdio.h>

int fordFulkersen(int somdepart, int somarrive, MatAdjacence m){
    MatAdjacence mI;
    copieMatAdj(m, &mI);
    int fmax=0;
    int fmin;
    int u; 
    int v;
    int *tabparent;
    allocTab(mI.nbSom, &tabparent);
    initTableau(tabparent, mI.nbSom, -1);
    int *tabvisite;
    allocTab(mI.nbSom, &tabvisite);
    initTableau(tabvisite, mI.nbSom, 0);
    Liste liste; 
    allocListe(&liste);
    initFile(&liste);
    printf("\033[0;32m\nDebut du programme de Ford&Fulkersen :\n\n\033[0m");
    printf("\033[0;32mInitialisation :\n\033[0m");
    printf("\033[0;31m\tDebut des Matrice :\n\033[0m");
    printf("\033[0;31m\n\t Tableau parent :  \n\033[0m");
    afficheTab(tabparent, m.nbSom);
    printf("\033[0;31m\n\t Tableau visite :  \n\033[0m");
    afficheTab(tabvisite, m.nbSom);
    printf("\033[0;31m\n\t Graphe au Début :  \n\033[0m");
    afficheMatrice(mI.mat, mI.nbSom, mI.nbSom);
    printf("\n");

    int compt = 1;
    while (chemin(somdepart, somarrive, mI, tabvisite, tabparent, compt))
    {
        fmin=capaciteResiduelle(somdepart, somarrive, tabparent, mI);
        printf("\033[0;31m\n\t Tableau parent :  \n\033[0m");
        afficheTab(tabparent, m.nbSom);
        printf("\033[0;31m\n\t Tableau visite :  \n\033[0m");
        afficheTab(tabvisite, m.nbSom);
        fmax+=fmin;
        v=somarrive;
        while (v!=somdepart)
        {
            u=tabparent[v-1];
            mI.mat[u-1][v-1]-=fmin;
            mI.mat[v-1][u-1]+=fmin;
            inserOrdreCroissantSup(&liste, (CoordonneMatrice) {u-1, v-1});
            inserOrdreCroissantSup(&liste, (CoordonneMatrice) {v-1, u-1});
            v=u;
        }
        printf("\033[0;31m\n\t Graphe à l'instant k  = %d :  \n\033[0m", compt);
        afficheMatriceSup(mI.mat, mI.nbSom, mI.nbSom, liste);
        suppAllListe(&liste);
        printf("\033[0;30m\n\tFMax = %d\n\n\033[0m", fmax);
        compt++;
    }
    
    printf("\033[0;32m\n\nFin du Programme :\n\033[0m");
    return fmax;
}

void copieMatAdj(MatAdjacence m, MatAdjacence *mI){
    AllocSMatAdj(mI, m.nbSom);
    initMatrice(mI->mat, mI->nbSom, mI->nbSom, 0);
    for(int i = 0; i<m.nbSom; i++){
        for (int j = 0; j < m.nbSom; j++)
        {
            if(m.mat[i][j]!=0){
                mI->mat[i][j]=m.mat[i][j];
            }
        }
        
    }
}

int chemin(int source, int destination, MatAdjacence m, int *visite, int *parent, int compt){
    printf("\033[0;32mIter %d :\n\033[0m", compt);
    File file; 
    allocListe(&file);
    initFile(&file);
    emfile(&file, source);
    initTableau(visite, m.nbSom, 0); 
    initTableau(parent, m.nbSom, -1);

    int arret = 0; //Faux =1 && Vrai =0
    int u; int v; 

    while (!estVideListe(file) && arret!=1)
    {
       u=SommetFile(file);
       defile(&file);
       if(visite[u-1]!=1){
            visite[u-1]=1;
            v=0;
            
            while (v<m.nbSom && arret!=1){
                if(m.mat[u-1][v]>0 && visite[v]!=1){
                    if(parent[v]==-1){
                        parent[v]=u;
                    }
                    if(v+1!=destination){
                        emfile(&file, v+1);
                    }else{
                        arret=1;
                    }
                }
                v++;
            }
            
       }
    }
    if(arret){
        printf("\033[0;34m\n\tIl existe une chemin.\n\t\033[0m");
        
    }else{
        printf("\033[0;34m\n\tIl n'existe  pas de chemin.\033[0m");
    }

    return arret;
}

int capaciteResiduelle(int source, int destination, int *parent,  MatAdjacence m){
    int fmin = __INT_MAX__;
    int v = destination;
    int u = destination;
    Pile file2; 
    allocListe(&file2);
    initFile(&file2);
    Pile pile;
    allocListe(&pile);
    initFile(&pile);
    while (v!=source)
    {
        u=parent[v-1];
        empile(&pile, m.mat[u-1][v-1]);
        empile(&file2, u);
        if(fmin>m.mat[u-1][v-1]){
            fmin=m.mat[u-1][v-1];
        }
        v=u;
    }
    emfile(&file2, destination);

    printf("\033[0;34mLe chemin est :\033[0m");
    while (!estVideListe(file2))
    {
        printf("\033[0;34m %d\033[0m", SommetFile(file2));
        defile(&file2);
    }
    printf("\033[0;30m\n\tMin {\33[0m");
    while (!estVideListe(pile))
    {
        printf("\033[0;30m%d \33[0m", SommetFile(pile));
        defile(&pile);
    }
    printf("\33[0;30m} = %d\n\33[0m", fmin);
    
    return fmin;
}

void execiceFordFulkhensen(MatAdjacence m){
    int i = fordFulkersen(1, m.nbSom, m);
    printf("\033[0;34m\n\tResultat FordFulkersen :\n\033[0m");
    printf("\033[0;30m\tLe flot max est de = %d\n\033[0m", i);
}