#include "prototype.h"
#include <stdio.h>

void fordMatAdj(int sommet, MatAdjacence m, int *D, int *P){
    int condition = 1; // Vrai = 0 et Faux = 1
    File file; 
    int v = __INT_MAX__;
    int sp;
    allocListe(&file);
    initFile(&file);
    D[sommet-1]=0;
    P[sommet-1]=sommet-1;
    printf("\033[0;32m\nDebut du programme de Ford :\n\n\033[0m");
    printf("\033[0;32mInitialisation :\n\033[0m");
    printf("\033[0;31m\tDébut des Tableau :\n\033[0m");
    for(int i=0; i<m.nbSom; i++){
        if(i!=sommet-1){
            D[i]= __INT_MAX__;
            P[i]=-1;
        }
    }
    afficheTab(D, m.nbSom);
    afficheTab(P, m.nbSom);

    int compt = 1;
    File filecoor; 
    allocListe(&filecoor);
    initFile(&filecoor);
    while (condition)
    {
        condition = 0;
        for(int i =0; i<m.nbSom; i++){
            cmpTelementLigneMatrice(m.mat, i, m.nbSom, &file);
            printf("\033[0;32mIter %d :\n\033[0m", compt);
            compt++;
            printf("\033[0;30m\tListe de Succeseur de %d :\n\033[0m",i+1);
            afficheListe(file);
            while (!(estVideListe(file)))
            {
                sp = SommetFile(file)-1;
                if(D[i]!=__INT_MAX__){
                    v = D[i] + m.mat[i][sp];
                }else{
                    v=__INT_MAX__;
                }
                if(v<D[sp]){
                    printf("\033[0;34m\t(D[%d]=%d)>(D[%d]+cout(%d,%d)=%d)\n\033[0m",sp+1, D[sp],  i+1, i+1, sp+1, v);
                    condition = 1;
                    D[sp] = v;
                    P[sp] = i;
                    inserOrdreCroissantSup(&filecoor, (CoordonneMatrice) {sp, 0});
                    printf("\033[0;31m\tModification dans les Tableau \n\033[0m");
                    afficheTabSup(D, m.nbSom, filecoor);
                    afficheTabSup(P, m.nbSom, filecoor);
                    suppAllListe(&filecoor);
                    initFile(&filecoor);
                }

                defile(&file);
            }
            
        }
    }
    printf("\n");
    printf("\033[0;32mFin du programme :\n\033[0m");
    
}

void exerciceTestFord(MatAdjacence m){
    int *D;
    int *P;
    allocTab(m.nbSom, &D);
    allocTab(m.nbSom, &P);
    fordMatAdj(3, m, D, P);

    printf("\033[0;34m\tResultat Ford :\n\033[0m");
    afficheTab(D, m.nbSom);
    afficheTab(P, m.nbSom);
}

void Dijkstra(int sommet, MatAdjacence m, int *D, int *P){
    Liste M;
    int s = sommet-1;
    allocListe (&M);
    initFile(&M);
    for(int i =0; i <m.nbSom; i++){
        if(i!=(s)){
            inserOrdreCroissant(&M, i+1);
        }
    }
    Liste tmp=M;
    while (!(estVideListe(tmp)))
    {
        if(m.mat[s][tmp->somSucc-1]!=0){
            D[tmp->somSucc-1] = m.mat[s][tmp->somSucc-1];
            P[tmp->somSucc-1] = s;
        }else{
            D[tmp->somSucc-1] = __INT_MAX__;
            P[tmp->somSucc-1] = -1;
        }
        tmp=tmp->suiv;
    }
    D[s]= 0;
    P[s]= s;
    printf("\033[0;32m\nDebut du programme de Dijkstra :\n\n\033[0m");
    printf("\033[0;32mInitialisation :\n\033[0m");
    printf("\033[0;31m\tDébut des Tableau et la liste M :\n\033[0m");
    afficheTab(D, m.nbSom);
    afficheTab(P, m.nbSom);
    printf("\033[0;31m\tEtat de l'ensemble M :\n\033[0m");
    afficheListe(M);
    
    int accesible = 1; //Vrai =0 et Faux = 1
    int m2;
    int v;
    int compt = 1;
    File filecoor;
    allocListe(&filecoor);
    initFile(&filecoor);
    while (accesible && !estVideListe(M))
    {
        printf("\033[0;32mIter %d :\n\033[0m", compt);
        compt++;
        m2 = RechercheM(M, D);
        printf("\033[0;30m\tLe choisie est  %d\n\033[0m", m2);
        if(D[m2]==__INT_MAX__){
            accesible  = 0;
            printf("\tAccesible est Vrai!!\n");
        }else{
            SuppEltListeTrier(&M, m2+1);
            tmp=M;
            while (!estVideListe(tmp))
            {
                if(m.mat[m2][tmp->somSucc-1]!=0){
                    v = D[m2]+m.mat[m2][tmp->somSucc-1];
                    if(v<D[tmp->somSucc-1]){
                        D[tmp->somSucc-1] = v;
                        P[tmp->somSucc-1] = m2;
                        inserOrdreCroissantSup(&filecoor, (CoordonneMatrice) {tmp->somSucc-1, 0});
                    }
                }
                tmp = tmp->suiv;
            }
            printf("\033[0;31m\tModification dans les Tableau \n\033[0m");
            afficheTabSup(D, m.nbSom, filecoor);
            afficheTabSup(P, m.nbSom, filecoor);
            suppAllListe(&filecoor);
            initFile(&filecoor);
            printf("\033[0;31m\tEtat de l'ensemble M :\n\033[0m");
            afficheListe(M);
        }
    }
    printf("\033[0;32mFin du programme :\n\033[0m");
    
}

int RechercheM(Liste M, int *D){
    Liste tmp = M;
    int value  = D[tmp->somSucc-1];
    int position = tmp->somSucc-1;
    tmp=tmp->suiv;
    while (!estVideListe(tmp))
    {
        if(value>D[tmp->somSucc-1]){
            value=D[tmp->somSucc-1];
            position=D[tmp->somSucc-1]-1;
        }
        tmp=tmp->suiv;
    }

    return position;
    
}

void exerciceTestDijkstra(MatAdjacence m){
    int *D;
    int *P;
    allocTab(m.nbSom, &D);
    allocTab(m.nbSom, &P);
    Dijkstra(1, m,  D, P);

    printf("\033[0;34m\tResultat Dijksta :\n\033[0m");
    afficheTab(D, m.nbSom);
    afficheTab(P, m.nbSom);
}

void Bellman(int sommet, MatAdjacence m, int *D, int *P){
    Liste M;
    int s = sommet-1;
    allocListe (&M);
    initFile(&M);
    for(int i =0; i <m.nbSom; i++){
        if(i!=(s)){
            inserOrdreCroissant(&M, i+1);
        }
    }
    Liste tmp=M;
    while (!(estVideListe(tmp)))
    {
        D[tmp->somSucc-1] = __INT_MAX__;
        P[tmp->somSucc-1] = -1;
        tmp=tmp->suiv;
    }
    D[s]= 0;
    P[s]= s;
    printf("\033[0;32m\nDebut du programme de Bellman :\n\n\033[0m");
    printf("\033[0;32mInitialisation :\n\033[0m");
    printf("\033[0;31m\tDébut des Tableau :\n\033[0m");
    afficheTab(D, m.nbSom);
    afficheTab(P, m.nbSom);
    

    int t;
    int compt;
    int compt2=1;
    int m2;
    int min;
    int min2;
    File file; 
    allocListe(&file);
    initFile(&file);
    File filecoor; 
    allocListe(&filecoor);
    initFile(&filecoor);
    while (!estVideListe(M))
    {
        initFile(&filecoor);
        printf("\033[0;32mIter %d:\n\033[0m", compt2);
        t=choisirSuivant(M, m);
        printf("\033[0;30m\tLe choisie est  %d\n\033[0m", t);
        compt = cmpPredecesseurSommetL(m, t, &file);
        m2 = SommetFile(file);
        min = D[m2-1]+ m.mat[m2-1][t-1];
        printf("\033[0;34m\tD[%d]+cout(%d,%d)=%d\n\033[0m", m2-1, m2-1, t-1, min);
        defile(&file);
        while (!estVideListe(file))
        {
            min2 = D[SommetFile(file)-1]+ m.mat[SommetFile(file)-1][t-1];
            printf("\033[0;34m\tD[%d]+cout(%d,%d)=%d\n\033[0m", SommetFile(file)-1, SommetFile(file)-1, t-1, min2);
            if(min2<min){
                min = min2;
                m2 =SommetFile(file);
            }
            defile(&file);
        }
        
        D[t-1] = min;
        P[t-1] = m2-1;
        inserOrdreCroissantSup(&filecoor, (CoordonneMatrice) {t-1, 0});
        printf("\033[0;31m\tModification des Tableau :\n\033[0m");
        afficheTabSup(D, m.nbSom, filecoor);
        afficheTabSup(P, m.nbSom, filecoor);
        printf("\n");
        SuppEltListeTrier(&M, t);
        suppAllListe(&filecoor);
        compt2++;
    }
    printf("\033[0;32mFin de Programme\n\033[0m");
}

int choisirSuivant(Liste liste, MatAdjacence graphe){
    Liste tmp = liste;
    File file;
    int sommet;
    int condition = 1; //Vrai =0 et Faux = 1
    int valide = 0; //Vrai =0 et Faux = 1
    int compt;
    int som;
    allocListe(&file);
    initFile(&file);
    while(!estVideListe(tmp) && condition){
        valide = 1;
        compt = cmpPredecesseurSommetL(graphe, tmp->somSucc, &file);
        while (!estVideListe(file))
        {
            som = SommetFile(file);
            if(!estDansLaListeTrie(liste, som)){
                valide=0;
            }
            defile(&file);
        }
        if(valide){
            condition=0;
            sommet = tmp->somSucc;
        }
        initFile(&file);
        tmp=tmp->suiv;
    }


    return sommet;
}

void exerciceTestBellman(MatAdjacence m){
    int *D;
    int *P;
    allocTab(m.nbSom, &D);
    allocTab(m.nbSom, &P);
    Bellman(1, m,  D, P);

    printf("\033[0;34m\tResultat Bellman :\n\033[0m");
    afficheTab(D, m.nbSom);
    afficheTab(P, m.nbSom);
}

void Floyd(MatAdjacence m, int **D, int **P){
    for(int i = 0; i<m.nbSom; i++){
        for(int j = 0; j<m.nbSom; j++){
            if(m.mat[i][j]!=0){
                D[i][j]=m.mat[i][j];
                P[i][j]=i;
            }else{
                D[i][j]=__INT_MAX__;
                P[i][j]=-1;
            }
        }
        D[i][i]=0;
        P[i][i]=i;
    }
    printf("\033[0;32m\nDebut du programme de Floyd :\n\n\033[0m");
    printf("\033[0;32mInitialisation :\n\033[0m");
    printf("\033[0;31m\tDebut des Matrice :\n\033[0m");
    afficheMatrice(D, m.nbSom, m.nbSom);
    printf("\n");
    afficheMatrice(P, m.nbSom, m.nbSom);
    
    File file;
    allocListe(&file);
    initFile(&file);
    int compt =1;
    int tmp;
    File filecoor;
    allocListe(&filecoor);
    initFile(&filecoor);
    for (int k = 0; k < m.nbSom; k++)
    {
        printf("\033[0;32mIter %d :\n\033[0m", compt);
        for (int i = 0; i < m.nbSom; i++)
        {
            for (int j = 0; j < m.nbSom; j++)
            {
                if (D[i][k]==__INT_MAX__)
                {
                    tmp=__INT_MAX__;
                }else{
                    if(D[k][j]==__INT_MAX__){
                        tmp=__INT_MAX__;
                    }else{
                        tmp =D[i][k] + D[k][j];
                    }
                }
                if(D[i][j] > tmp ){
                    printf("\033[0;34m\t(D[%d][%d]=%d)>(D[%d][%d] + D[%d][%d]= %d + %d=%d)\n\033[0m", i+1, j+1, D[i][j], i+1, k+1, k+1, j+1,D[i][k], D[k][j],tmp );
                    D[i][j] = tmp;
                    P[i][j] = P[k][j] ;
                    inserOrdreCroissantSup(&filecoor,(CoordonneMatrice) {i, j});
                }
            }
            
        }
        printf("\033[0;31m\n\tModification des Matrice :\n\033[0m");
        afficheMatriceSup(D, m.nbSom, m.nbSom, filecoor);
        printf("\n");
        afficheMatriceSup(P, m.nbSom, m.nbSom, filecoor);
        printf("\n");
        suppAllListe(&filecoor);
        initFile(&filecoor);
        
        compt++;
    }
    printf("\033[0;32mFin du programme:\n\033[0m");
}

void exerciceTestFloyd(MatAdjacence m){
    int **D;
    int **P;
    allocMatrice(m.nbSom,m.nbSom, &D);
    allocMatrice(m.nbSom, m.nbSom, &P);
    Floyd(m, D, P);

    printf("\033[0;34m\tResultat Floyd :\n\033[0m");
    afficheMatrice(D, m.nbSom, m.nbSom);
    printf("\n");
    afficheMatrice(P, m.nbSom, m.nbSom);

    printf("\nAmelioration : mettre les couleur dan,s les tableau\n");
}