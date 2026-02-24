#include <stdio.h>
#include <stdlib.h>
#include "prototype.h"

//Parcours par Profondeur 
void parcoursProfondeurMatAdj(int sommet, MatAdjacence m){
    int* tabvisite;
    allocTab(m.nbSom, &tabvisite);
    initTableau(tabvisite, m.nbSom, 0);
    afficheTab(tabvisite, m.nbSom);
    int n = m.nbSom;
    int s = sommet-1;
    int nbSomVisite = 0;
    int finParcours = 1; //Faux = 1 et Vrai =0

    while (finParcours!=0)
    {
        //reParcoursProfondeurMatAdj(s, m,tabvisite, &nbSomVisite);
        itParcoursProfondeurMatAdj(s+1, m,tabvisite, &nbSomVisite);
        printf("\n\t nbSomVisite = %d\n", nbSomVisite);
        if(nbSomVisite<n){
            s= somSuivant(s, n, tabvisite);
            printf("\tLa valeur de s : %d\n", s);
        }else{
            finParcours = 0;
        }
    }
    


}

int somSuivant(int s, int taille, int *tabvisite){
    int n=0;
    int t = 1; //Faux =1 Vrai =0
    int final;
    while(n<taille && t!=0){
        if(tabvisite[n]==0){
            t=0;
            final=n;
        }
        n++;
    }

    return final;
}

void reParcoursProfondeurMatAdj(int sommet, MatAdjacence m, int *visite, int *nbSomVisite){
    File file;
    initFile(&file);
    visite[sommet]=1;
    afficheTab(visite, m.nbSom);
    printf("\tNbSommetViste : %d\n", *nbSomVisite);
    *nbSomVisite=*nbSomVisite+1;
    printf("\tNbSommetViste : %d\n", *nbSomVisite);
    int compt = cmpTelementLigneMatrice(m.mat, sommet, m.nbSom, &file);
    afficheListe(file);

    while (!estVideListe(file)){
        if(visite[SommetFile(file)-1]==0){
            reParcoursProfondeurMatAdj(SommetFile(file)-1, m, visite, nbSomVisite);
        }
        defile(&file);
    }

    printf("\n\t La boucle de reParcoursProfondeur de %d est fini.\n", sommet+1);
    

}
void itParcoursProfondeurMatAdj(int sommet, MatAdjacence m, int *visite, int *nbSomVisite){
    Pile pile;
    Pile autre;
    initPile(&pile);
    initPile(&autre);
    empile(&pile, sommet);
    int u;
    
    while (!estVideListe(pile))
    {
        u=Sommetpile(pile);
        depile(&pile);
        if(!visite[u-1]==1){
            int compt = cmpTelementLigneMatrice2(m.mat, u-1, m.nbSom, &autre);
            afficheListe(autre);

            *nbSomVisite=*nbSomVisite+1;
            printf("NbSommetVisite : %d\n", *nbSomVisite);
            visite[u-1]=1;
            afficheTab(visite, m.nbSom);

            while (!estVideListe(autre))
            {
                if(visite[Sommetpile(autre)-1]==0){
                    empile(&pile, Sommetpile(autre));
                    depile(&autre);
                }else{
                    depile(&autre);
                }
            }
            printf("\t Fin While autre\n");
            afficheListe(pile);
            afficheListe(autre);
            

        }
    }
    
}

/*-------------------------------------------------------------------------*/

//Parcours par Largueur
void parcoursLargueurMatAdj(int sommet, MatAdjacence m){
    int* tabvisite;
    allocTab(m.nbSom, &tabvisite);
    initTableau(tabvisite, m.nbSom, 0);
    afficheTab(tabvisite, m.nbSom);
    int n = m.nbSom;
    int s = sommet-1;
    int nbSomVisite = 0;
    int finParcours = 1; //Faux = 1 et Vrai =0

    while(finParcours!=0){
        itParcoursLargeurMatAdj(s+1, m, tabvisite, &nbSomVisite);
        if(nbSomVisite<n){
            s=somSuivant(s, m.nbSom, tabvisite);
            
        }else{
            finParcours=0;
        }
    }
}

void itParcoursLargeurMatAdj(int sommet, MatAdjacence m, int *visite, int *nbSommetVisit){
    File file;
    File autre;
    initFile(&file);
    initFile(&autre);
    emfile(&file,sommet);
    int u;
    while (!estVideListe(file)){
        u=SommetFile(file);
        defile(&file);
        if(visite[u-1]==0){
            visite[u-1]=1;
            int compt = cmpTelementLigneMatrice(m.mat, u-1, m.nbSom, &autre);
            afficheListe(autre);
            *nbSommetVisit=*nbSommetVisit+1;

            while (!estVideListe(autre)){
                if(visite[SommetFile(autre)-1]==0){
                    emfile(&file, SommetFile(autre));
                }
                defile(&autre);
            }

            afficheTab(visite, m.nbSom);
            

        }
    }
    
}


/*-------------------------------------------------------------*/
void exerciceParcours(MatAdjacence m){
    printf("\n\tDebut du parcours par profondeurMatAdj\n\n");

    parcoursProfondeurMatAdj(3, m);

    printf("\n\tDebut du parcours par profondeurMatAdj\n\n");

    parcoursLargueurMatAdj(3, m);
}


