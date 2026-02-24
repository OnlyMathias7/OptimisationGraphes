#include <stdio.h>
#include <stdlib.h>
#include "prototype.h"


//Fonction :

//Allocation&Suppression TabDynamique
void allocTab(int n, TElement **tab){
    (*tab)=(TElement*)malloc(n*sizeof(TElement*));
    if((*tab)==NULL){
        printf("Erreur Allocation memoire !!!");
        return;
    }
}

void suppTab(TElement **tab){
    free(*tab);
    *tab=NULL;
}

//Allocation&Suppression Matrice 
void allocMatrice(int nbLigne, int nbColonne, TElement ***mat){
    (*mat)=(TElement **)malloc(nbLigne*sizeof(TElement *));
    if((*mat)==NULL){
        printf("Erreur Allocation memoire !!!");
        return;
    }
    for (int i = 0; i < nbLigne; i++){
        allocTab(nbColonne, &((*mat)[i]) );
    }
    
}

//Suppression Matrice
void suppMatrice(int nbligne,TElement ***mat){
    for(int i=0; i<nbligne-1;i++){
        printf("here\n");
        printf("%d\n", i);
        suppTab(&(*mat[i]));
    }
    free((*mat));
    (*mat)=NULL;
}

//Initialisation Matrice 
void initMatrice(TElement **matrice, int ligne, int colonne, TElement val ){
    for(int i=0; i<ligne; i++){
        for(int j=0; j<colonne; j++){
            matrice[i][j]=val;
        }
    }
}

//Initialisation Tableau int 
void initTableau(TElement *tableau, int taille, TElement val ){
    for(int i=0; i<taille; i++){
            tableau[i]=val;
    }
}


//Affiche la matrice 
void afficheMatrice(TElement **matrice, int ligne, int colonne ){
    for(int i=0; i<ligne; i++){
        for(int j=0; j<colonne; j++){
            if(matrice[i][j]==__INT_MAX__){
                printf("\t +");
            }else{
                printf("\t %d", matrice[i][j]);
            }
        }
        printf("\n");
    }
}

void afficheMatriceSup(TElement **matrice, int ligne, int colonne , File listecordonneM){
    Liste tmp = listecordonneM;
    for(int i=0; i<ligne; i++){
        for(int j=0; j<colonne; j++){
            if(matrice[i][j]==__INT_MAX__ || (!estVideListe(tmp) && i==tmp->c.ligne && j==tmp->c.colonne)){
                if(matrice[i][j]==__INT_MAX__){
                    printf("\t +");
                }else{
                    printf("\033[0;34m\t %d\033[0m", matrice[i][j]);
                    tmp = tmp->suiv;
                }
            }else{
                printf("\t %d", matrice[i][j]);
            }
        }
        printf("\n");
    }
}

//Affiche tab
void afficheTab(TElement *tab, int taille){
    for (int i = 0; i < taille ; i++){
        if(tab[i]==__INT_MAX__){
            printf("\t +");
        }else{
            printf("\t %d", tab[i]);
        }
    } 
    printf("\n");
}

void afficheTabSup(TElement *tab, int taille, Liste filecoor){
    Liste tmp = filecoor;
    for (int i = 0; i < taille ; i++){
        if(tab[i]==__INT_MAX__ || (!estVideListe(tmp) && i==tmp->c.ligne && 0==tmp->c.colonne)){
            if(tab[i]==__INT_MAX__ ){
                printf("\t +");
            }else{
                printf("\033[0;34m\t %d\033[0m", tab[i]);
                tmp = tmp->suiv;
            }
        }else{
            printf("\t %d", tab[i]);
        }
    } 
    printf("\n");
}

//Affiche FileSucc
void afficheFileSucc(FileSucc filesucc){
    printf("\n\t Tableau APS \n\n");
    afficheTab(filesucc.APS, filesucc.nbSom+1);
    printf("\n");
    printf("\n\t Tableau FSI \n\n");
    afficheTab(filesucc.FSI, filesucc.nbArcs+1);
    printf("\n");
}

//Allocation&Suppression 
void allocListe(Liste *liste){
    (*liste)=(struct cellule*)malloc(sizeof(Liste));
    if((*liste)==NULL){
        printf("Erreur Allocation memoire !!!\n");
        return;
    }

    (*liste)->suiv=NULL;

}

void suppListe(Liste *liste){
    free((*liste));
    (*liste)=NULL;
}

void suppAllListe(Liste *liste){
    while (!estVideListe(*liste))
    {
        depile(liste);
    }
    
}

//Fonction init des structure 
//Matrice Adj
void AllocSMatAdj(MatAdjacence *adj, int nbSom){
    allocMatrice(nbSom, nbSom, &(adj->mat));
    adj->nbSom= nbSom;

}

void suppMarAdj(MatAdjacence *adj){
    suppMatrice(adj->nbSom, &(adj->mat));
}

//Matrice Incidence 
void AllocSMatInci(MatIncidenteArcs *inci, int nbSom, int nbArret){
    allocMatrice(nbSom, nbArret, &(inci->mat));
    inci->nbSom=nbSom;
    inci->nbArcs=nbArret;
}

//Allocation FileSucc
void AllocFilleSuc(FileSucc *fileSucc, int nbSom, int nbArc){
    allocTab(nbSom, &(fileSucc->FSI));
    allocTab(nbArc, &(fileSucc->APS));
    fileSucc->nbArcs=nbArc-1;
    fileSucc->nbSom=nbSom;
}

//AllocTabListe
void AllocTabListe(Liste **tab, int nbSom){
    (*tab)=(Liste*)malloc(sizeof(Liste*)*nbSom);
    if((*tab)==NULL){
        printf("Erreur Allocation dynamique !!\n");
        exit(0);
    }

}

//Allocation ListeAdjacente
void AllocListeAdjacente(int nbSom, ListeAdjacence *listeadj){
    Liste *tab;
    AllocTabListe(&tab, nbSom);
    listeadj->tabAdj=tab;
    listeadj->nbSom=nbSom;
    
}

void initListeAdjacente(ListeAdjacence *listeadj){
    for(int i=0;i<listeadj->nbSom;i++){
        initFile(&(listeadj->tabAdj[i]));
    }
}

//Affiche TabListe
void afficheTabListe(int nbSom, Liste *tab){
    for(int i=0; i<nbSom; i++){
        printf("\tn%d", i+1);
        afficheListe(tab[i]);
        printf("\n");
    }
}

//Affiche ListeAdjacente
void afficheListeAdjacente(ListeAdjacence listeadj){
    afficheTabListe(listeadj.nbSom, listeadj.tabAdj);
}


//Initialisation File 
void initFile(Liste *liste){
    (*liste)=NULL;
}

int estVideListe(Liste liste){
    return liste==NULL;
}


void inserOrdreCroissant(Liste *liste, int donne){
    Liste new;
    initFile(&new);
    allocListe(&new);
    new->somSucc = donne;
    
    if(estVideListe(*liste)){
        (*liste)=new;
        (*liste)->suiv=NULL;
        return;
    }

    Liste tmp = *liste;
    Liste predeceseur;
    initFile(&predeceseur);
    int condition = 1; //Faux =1 Vrai =0
    while (!estVideListe(tmp) && condition!=0)
    { 
        if(tmp->somSucc < new->somSucc){
            predeceseur=tmp;
            tmp=tmp->suiv;
        }else{
            if(tmp->somSucc>new->somSucc){
                if(estVideListe(predeceseur)){
                    new->suiv=tmp;
                    *liste = new;
                    condition=0;
                }else{
                    new->suiv=tmp;
                    predeceseur->suiv=new;
                    condition=0;
                }
            }else{
                if(tmp->somSucc==new->somSucc){
                    suppListe(&new);
                    condition = 0;
                }
            }
        }

    }
    if(condition!=0){
        predeceseur->suiv=new;
        new->suiv=NULL;
    } 
}


//Fonction utilisé pour insertion de Liste avec Coordonner
void inserOrdreCroissantSup(Liste *liste, CoordonneMatrice c){
    Liste new;
    initFile(&new);
    allocListe(&new);
    new->c = c;
    
    if(estVideListe(*liste)){
        (*liste)=new;
        (*liste)->suiv=NULL;
        return;
    }

    Liste tmp = *liste;
    Liste predeceseur;
    initFile(&predeceseur);
    int condition = 1; //Faux =1 Vrai =0
    while (!estVideListe(tmp) && condition!=0)
    { 
        if(estSuppCoordonneM(new->c, tmp->c)){
            predeceseur=tmp;
            tmp=tmp->suiv;
        }else{
            if(estSuppCoordonneM( tmp->c, new->c)){
                if(estVideListe(predeceseur)){
                    new->suiv=tmp;
                    *liste = new;
                    condition=0;
                }else{
                    new->suiv=tmp;
                    predeceseur->suiv=new;
                    condition=0;
                }
            }else{
                if(tmp->somSucc==new->somSucc || estEgalCoordonneM(tmp->c, new->c)){
                    suppListe(&new);
                    condition = 0;
                }
            }
        }

    }
    if(condition!=0){
        predeceseur->suiv=new;
        new->suiv=NULL;
    } 
}


//File
void emfile(File *file, int sommet){
    File new;
    initFile(&new);
    allocListe(&new);
    new->somSucc=sommet;
    if(estVideListe(*file)){
        (*file)=new;
        (*file)->suiv=NULL;
        return;
    }

    File tmp=(*file);
    while (!estVideListe(tmp->suiv))
    {
        tmp=tmp->suiv;
    }
    tmp->suiv=new;
    
}


void defile(File *file){
    if(estVideListe(*file)){
        printf("La file est vide encule\n");
        return;
    }

    File tmp=(*file);
    (*file)=(*file)->suiv;
    suppListe(&tmp);
}

//précondition la file n'est pas vide 
int SommetFile(File file){
    return file->somSucc;
}

void afficheListe(Liste liste){
    if(estVideListe(liste)){
        printf("\t La liste est vide !!\n");
        return;
    }
    Liste tmp=liste;
    while (!estVideListe(tmp)){
        printf("\t[%d]", tmp->somSucc);
        tmp=tmp->suiv;
    }
    printf("\n");
}

void afficheListeSupp(Liste liste){
    if(estVideListe(liste)){
        printf("\t La liste est vide !!\n");
        return;
    }
    Liste tmp=liste;
    while (!estVideListe(tmp)){
        printf("\t[%d]", tmp->somSucc);
        printf("Ligne  = %d,  Colonne = %d\n", tmp->c.ligne , tmp->c.colonne);
        tmp=tmp->suiv;
    }
    printf("\n");
}

//Fonction Pile
void initPile(Pile *pile){
    initFile(pile);
}

void empile(Pile *pile, int sommet){
    Pile new;
    initPile(&new);
    allocListe(&new);
    new->somSucc=sommet;

    if(estVideListe(*pile)){
        (*pile)=new;
        (*pile)->suiv=NULL;
        return;
    }
    
    Pile tmp = *pile;
    new->suiv= tmp;
    *pile = new;

}

void depile(Pile *pile){
    if(estVideListe(*pile)){
        printf("La file est vide\n");
        return;
    }

    Pile tmp=(*pile);
    (*pile)=(*pile)->suiv;
    suppListe(&tmp);
}

int Sommetpile(Pile pile){
    return SommetFile(pile);
}

void SuppEltListeTrier(Liste *liste, int elt){
    if(estVideListe(*liste)){
        return;
    }
    if(elt<(*liste)->somSucc){
        return;
    }
    Liste tmp = *liste;
    Liste pre;
    initFile(&pre);
    int condition = 1; //Vrai ==0 et Faux ==1
    while (!estVideListe(tmp) && condition)
    {
        if(tmp->somSucc==elt){
            if(estVideListe(pre)){
                (*liste) = (*liste)->suiv;
                suppListe(&tmp);
            }else{
                pre->suiv = tmp->suiv;
                suppListe(&tmp);
            }
            condition = 0;
        }else{
            if(elt<tmp->somSucc){
                condition = 0;
            }else{
                pre = tmp;
                tmp = tmp->suiv;
            }
        }
        
    }
    
}

//Précondition la liste n'est pas vide 
int estDansLaListeTrie(Liste l, int elt){
    int resultat = 1; //Vrai = 0 et Faux = 1
    if(l->somSucc>elt){
        return resultat;
    }
    Liste tmp = l->suiv;
    int condition = 1; //Vrai = 0 et Faux = 1
    while (!estVideListe(tmp) && condition)
    {
        if(tmp->somSucc==elt){
            condition=0;
            resultat = 0;
        }else{
            if(elt<tmp->somSucc){
                condition = 0;
            }else{
               tmp = tmp->suiv; 
            }
        } 
    }
    
    return resultat;
}

void afficheCordonneM(CoordonneMatrice c){
    printf("Ligne  = %d,  Colonne = %d\n", c.ligne , c.colonne);
}

int estSuppCoordonneM(CoordonneMatrice c1, CoordonneMatrice c2){
    int resultat;
    if(c1.ligne!=c2.ligne){
        resultat = c1.ligne>c2.ligne;
    }else{
        resultat = c1.colonne>c2.colonne;
    }
    return resultat;
}

int estEgalCoordonneM(CoordonneMatrice c1, CoordonneMatrice c2){
    return (c1.ligne==c2.ligne && c1.colonne==c2.colonne);
}

/*--------------------------------------------------------------------------------*/

//Fonction comptMatrice
int cmpTelementLigneMatrice(TElement **m, int ligne, int nbColonne, File *file){
    int compt=0;
    for(int i=0; i<nbColonne; i++){
        if(m[ligne][i]!=0){
            compt++;
            emfile(file, i+1);
        }
    }
    return compt;
}

int cmpTelementLigneMatrice2(TElement **m, int ligne, int nbColonne, Pile *pile){
    int compt=0;
    for(int i=0; i<nbColonne; i++){
        if(m[ligne][i]!=0){
            compt++;
            empile(pile, i+1);
        }
    }
    return compt;
}

int cmpArret(TElement **m, int nbligne, int nbColonne){
    int compt=0;
    for (int i = 0; i < nbligne; i++)
    {
        for(int j=0; j<nbColonne; j++){
            if(m[i][j]!=0){
                compt++;
            }
        }
    }
    
    
    return compt;
}

int cmpTelementFileSucc(FileSucc filesucc, int sommet, File *file){
    int s = sommet - 1;
    int compt = 0;
    int i = 1;
    int debut;
    if(filesucc.APS[s]!=filesucc.APS[s+1]){
        compt = filesucc.APS[s+i] - filesucc.APS[s];
        debut = filesucc.APS[s];
        i=debut;
        while (i<compt+debut){
            emfile(file, filesucc.FSI[i]);
            i++;
        }
    }
    

    return compt;
}

int cmpPredecesseurSommet(MatAdjacence  m, int sommet){
    int s = sommet-1;
    int compt=0;
    for (int i = 0; i < m.nbSom; i++)
    {
        if(m.mat[i][s]==1){
            compt++;
        }
    }

    return compt;
    
}

int cmpPredecesseurSommetL(MatAdjacence  m, int sommet, File *file){
    int s = sommet-1;
    int compt=0;
    for (int i = 0; i < m.nbSom; i++)
    {
        if(m.mat[i][s]!=0){
            compt++;
            emfile(file, i+1);
        }
    }

    return compt;
    
}


/*-------------------------------------------------------*/

//Conversion de Graphe 
MatIncidenteArcs conAdjtoInci(MatAdjacence *adj){
    MatIncidenteArcs m;
    File file; initFile(&file);
    int nbArret=cmpArret(adj->mat, adj->nbSom, adj->nbSom);
    AllocSMatInci(&m, adj->nbSom, nbArret);
    initMatrice(m.mat, m.nbSom, m.nbArcs, 0);
    int i=0; int comptA= 0;
    while (i<(adj->nbSom) && comptA!=(nbArret)){
        int compt = cmpTelementLigneMatrice(adj->mat, i, adj->nbSom, &file);
    while (!estVideListe(file)){
            if(i==(SommetFile(file)-1)){
                m.mat[i][comptA]=2;
            }else{
                m.mat[i][comptA]=-1;
                m.mat[(SommetFile(file))-1][comptA]=1;
            }
            defile(&file);
            comptA++;
        }
        i++;
    }

    return m;
}

FileSucc conAdjtoFileS(MatAdjacence *adj){
    FileSucc fileSucc;
    File file; initFile(&file);
    int nbArret= cmpArret(adj->mat, adj->nbSom, adj->nbSom);
    AllocFilleSuc(&fileSucc, adj->nbSom, nbArret+1);
    int i=0; int comptA=0; int comptplac = 0;
    while (i<adj->nbSom && comptA<nbArret){
        int compt = cmpTelementLigneMatrice(adj->mat, i, adj->nbSom, &file);
        if(compt==0){
            fileSucc.APS[i]=comptplac;
        }else{
            fileSucc.APS[i]=comptplac;
        }
        while (!estVideListe(file)){
            fileSucc.FSI[comptplac]=SommetFile(file);
            defile(&file);
            comptplac++;
        }
        i++;
    }
    fileSucc.APS[adj->nbSom]=nbArret;

    return fileSucc;
    
}

ListeAdjacence conAdjtoListeAdj(MatAdjacence *adj){
    ListeAdjacence m;
    File file;
    initFile(&file);
    AllocListeAdjacente(adj->nbSom, &m);
    initListeAdjacente(&m);
    int i =0; 
    while(i<adj->nbSom){
        int compt = cmpTelementLigneMatrice(adj->mat, i, adj->nbSom, &file);
        while (!estVideListe(file)){
            emfile(&m.tabAdj[i], SommetFile(file));
            defile(&file);
        }
        i++;
    }

    return m;
}

MatIncidenteArcs conFileSucctoIncidence(FileSucc *filesucc){
    MatIncidenteArcs m;
    AllocSMatInci(&m, filesucc->nbSom, filesucc->nbArcs);
    initMatrice(m.mat, m.nbSom, m.nbArcs, 0);
    File file; 
    initFile(&file);
    int i= 0;
    int placement = 0;

    while (i<filesucc->nbSom+1){
        int compt = cmpTelementFileSucc(*filesucc, i, &file);
        while (!estVideListe(file))
        {
            if(i!=SommetFile(file)){
                m.mat[i-1][placement]=-1;
                m.mat[SommetFile(file)-1][placement]=1;
            }else{
                m.mat[i-1][placement]=2;
            }
            defile(&file);
            placement++;

        }
        i++;
    }

    return m;
    

}

//Passe d'une MatAdj Orienté à une MatAdj non orienté
MatAdjacence orientertoNonorienterMatAdj(MatAdjacence m){
    MatAdjacence mI;
    AllocSMatAdj(&mI, m.nbSom);
    initMatrice(mI.mat, mI.nbSom, mI.nbSom, 0);
    for(int i=0; i<m.nbSom; i++){
        for (int j = 0; j < m.nbSom; j++)
        {
            if(m.mat[i][j]==1){
                mI.mat[i][j]=1;
                mI.mat[j][i]=1;
            }
        }
        
    }

    return mI;
}


/*-------------------------------------------------------*/


//Lecture fichier
int readFile(char* filename, MatAdjacence *mat)
{
	FILE *fp;
	int  i;
    int somme=0;
    int placement=0;
    int nbSucc;
    TElement value;
    char debut[30];
    int nbSommet;
    MatAdjacence m;
    int compt=0;
    int succ;

	if ((fp = fopen(filename, "r")) == NULL) return 0;  
    
    fscanf(fp, "nbSommet = %d", &nbSommet);
    fseek(fp, 1, SEEK_CUR);
    AllocSMatAdj(&m, nbSommet);
    initMatrice(m.mat, nbSommet, nbSommet, 0);

    while (somme!=(nbSommet-placement)){
        fscanf(fp, "somme = %d", &somme);

        if(somme==0){
            placement=1;
        }

        fscanf(fp, " nbSucc = %d", &nbSucc);
        while (compt!=nbSucc){

            fscanf(fp," Succ = %d", &succ);
            m.mat[somme-(1-placement)][succ-(1-placement)]=1;
            compt++;
        }
        compt=0;
        
        fseek(fp, 1, SEEK_CUR);
    }
	
	fclose(fp);

    (*mat)=m;


	return 1;
}

int readFile2(char* filename, MatAdjacence *mat){
    FILE *fp;
	int  i;
    int somme=0;
    int placement=0;
    int nbSucc;
    char debut[30];
    int nbSommet;
    MatAdjacence m;
    int compt=0;
    int succ;
    TElement value;

	if ((fp = fopen(filename, "r")) == NULL) return 0;  
    
    fscanf(fp, "nbSommet = %d", &nbSommet);
    fseek(fp, 1, SEEK_CUR);
    AllocSMatAdj(&m, nbSommet);
    initMatrice(m.mat, nbSommet, nbSommet, 0);

    while (somme!=(nbSommet-placement)){
        fscanf(fp, "somme = %d", &somme);TElement value;

        if(somme==0){
            placement=1;
        }

        fscanf(fp, " nbSucc = %d", &nbSucc);
        while (compt!=nbSucc){

            fscanf(fp," Succ = %d", &succ);
            fscanf(fp," value = %d", &value);
            m.mat[somme-(1-placement)][succ-(1-placement)]=value;
            compt++;
        }
        compt=0;
        
        fseek(fp, 1, SEEK_CUR);
    }
	
	fclose(fp);

    (*mat)=m;


	return 1;
}

int writeMAdjacence(char* filename, MatAdjacence m){


    FILE * fichier = fopen(filename, "w+");
    File file; initFile(&file);
    
    fprintf(fichier, "nbSommet = %d\n", m.nbSom);
    for(int i=0; i<m.nbSom; i++){
        fprintf(fichier, "somme = %d", i+1);
        fprintf(fichier, " nbSucc = %d", cmpTelementLigneMatrice(m.mat, i,m.nbSom, &file));   
        while (!estVideListe(file))
        {
            fprintf(fichier, " Succ = %d", SommetFile(file));
            defile(&file);
        }
             
        fprintf(fichier, "\n");
    }
    
    suppListe(&file);
    fclose(fichier);

    return 1;
    
}

void exercice1(){

    char filename[20];
    MatAdjacence m;

    printf("\n Entrer le nom du fichier : ");
	scanf("%s", filename);
	//if (readFile(filename, &m) == 0) return 0;
    afficheMatrice(m.mat, m.nbSom, m.nbSom);


    printf("\n Entrer le nom du fichier : ");
	scanf("%s", filename);
    int i =writeMAdjacence(filename, m);
    //suppMarAdj(&m);   //Problème de segmentation 
}

void exerice2(MatAdjacence m){
    MatIncidenteArcs mI = conAdjtoInci(&m);
    printf("\n\t Conversion Adj->Incidence : \n\n");
    afficheMatrice(mI.mat, mI.nbSom, mI.nbArcs);

    FileSucc filesucc = conAdjtoFileS(&m);
    printf("\n\t Conversion Adj->FileSucc : \n\n");
    afficheFileSucc(filesucc);

	ListeAdjacence listeadj = conAdjtoListeAdj(&m);
    printf("\n\t Conversion Adj->ListeAdj : \n\n");
    afficheListeAdjacente(listeadj);

    MatIncidenteArcs mI2 = conFileSucctoIncidence(&filesucc);
    printf("\n\t Conversion FileSucc->Incidence : \n\n");
    afficheMatrice(mI2.mat, mI2.nbSom, mI2.nbArcs);

    MatAdjacence m1 = orientertoNonorienterMatAdj(m);
    printf("\n\t Oriente to Non Oriente : \n\n");
    afficheMatrice(m1.mat, m1.nbSom, m1.nbSom);
}








