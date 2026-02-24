#include <stdio.h>
#include <stdlib.h>
#include "prototype.h"

void fermetureTransitiveMatAdj(MatAdjacence m, int **matrice){
    allocMatrice(m.nbSom, m.nbSom, &matrice);
    initMatrice(matrice, m.nbSom, m.nbSom, 0);
    for (int i = 0; i < m.nbSom; i++)
    {
        for (int j = 0; j < m.nbSom; j++)
        {
            if(m.mat[i][j]==1){
                matrice[i][j]=1;
            }
            if(i==j){
                matrice[i][j]=1;
            }
        }
        
    }
    printf("\n");
    afficheMatrice(matrice, m.nbSom, m.nbSom);

    for (int k = 0; k < m.nbSom; k++)
    {
        for (int i = 0; i < m.nbSom; i++){
            for (int j = 0; j < m.nbSom; j++)
            {
                matrice[i][j]=matrice[i][j] || (matrice[i][k]&&matrice[k][j]);
            }  
        }
        printf("k = %d\n", k);
        afficheMatrice(matrice, m.nbSom, m.nbSom);
    }
    
    

}

void ComposanteFortementConnexe(MatAdjacence m, int *CFC, int nbCFC){
    int *tabvisite;
    int n  = m .nbSom;
    allocTab(n, &CFC);
    allocTab(n, &tabvisite);
    initTableau(tabvisite, n, 0);
    initTableau(CFC, n, 0);
    int nbSommetVisite = 0;
    int finParcours = 1; //Vrai=0 && Faux =1
    int s = 1;
    Liste L;
    initFile(&L);


    while (finParcours!=0)
    {
        parcoursProfondeurSuffixe(s, tabvisite, m, &L, &nbSommetVisite);
        if(nbSommetVisite<n){
            s=somSuivant(s, m.nbSom, tabvisite);
        }else{
            finParcours=0;
        }
    }

    //Il faut la transitive de m;
    MatAdjacence mI = transposerMatAdj(m);

    initTableau(tabvisite, n, 0);
    nbCFC = 0;
    finParcours = 1; //Vrai=0 && Faux =1
    s=n;
    while (finParcours!=0)
    {
        nbCFC++;
        parcoursProfondeurTransposeG(s, tabvisite, mI, CFC, nbCFC, &nbSommetVisite);
        if(nbSommetVisite<n){
            //s=;
        }else{
            finParcours=0;
        }
        
    }
}

void parcoursProfondeurSuffixe(int sommet, int *visite, MatAdjacence m, Liste *l, int *nbSomVisite){
    File file;
    visite[sommet-1]=1;
    int cmp = cmpTelementLigneMatrice(m.mat, sommet-1, m.nbSom, &file);

    while (!estVideListe(file)){
        if(visite[SommetFile(file)-1]!=1){
            parcoursProfondeurSuffixe(sommet, visite, m, l, nbSomVisite);
        }
        defile(&file);
    }

    *nbSomVisite++;
    emfile(l, sommet);

}

void parcoursProfondeurTransposeG(int sommet, int *visite, MatAdjacence m,int *CFC, int nunCFC, int *nbSomVisite){
    visite[sommet-1]=1;
    CFC[sommet-1]=nunCFC;
    *nbSomVisite++;
    File file;
    initFile(&file);
    int cmp = cmpPredecesseurSommetL(m, sommet, &file);

    while (!estVideListe(file))
    {
        if(visite[SommetFile(file)-1]!=1){
            parcoursProfondeurTransposeG(SommetFile(file), visite, m, CFC, nunCFC, nbSomVisite);
        }
        defile(&file);
    }
    
}

MatAdjacence transposerMatAdj(MatAdjacence m){
    MatAdjacence mI;
    AllocSMatAdj(&mI, m.nbSom);
    initMatrice(mI.mat,mI.nbSom, mI.nbSom, 0);
    for (int i = 0; i < m.nbSom; i++)
    {
        for(int j = 0; j <m.nbSom; j++){
            if(m.mat[i][j]!=0){
                mI.mat[j][i]=m.mat[i][j];
            }
        }
    }

    return mI;
    
}

int sommSuivant_PPTG(){
    
}