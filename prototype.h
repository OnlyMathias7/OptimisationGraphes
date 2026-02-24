#ifndef __Prototype__
#define __Prototype__


typedef int TElement;

//Structure

//Cordonne Matrice
typedef struct 
{
    int ligne; 
    int colonne; 
}CoordonneMatrice;

//Matrice d'incidence sommets-Arcs & Matrice d'incidence sommets-Arretes
typedef struct {
  int nbSom;
  int nbArcs;
  TElement **mat;
}MatIncidenteArcs, MatIncidenteArretes;

//File des successeurs d'un graphe
typedef struct {
    int nbSom; 
    int nbArcs;
    int *FSI;
    int *APS;
}FileSucc;

//Matrice d'adjacence 
typedef struct {
    int nbSom;
    TElement **mat;
}MatAdjacence;

//Representation par liste d’adjacences
typedef struct cellule{
    int somSucc;
    TElement cout;
    CoordonneMatrice c;
    struct cellule *suiv;
}*Liste, *File, *Pile;

typedef struct {
    int nbSom;
    Liste *tabAdj;
}ListeAdjacence;



/*-------------------------------------------------------------------*/
//Prototype:

//Allocation&Suppression TabDynamique
void allocTab(int n, TElement **tab);
void initTableau(TElement *tableau, int taille, TElement val );
void suppTab(TElement **tab);

//Allocation&Suppression Matrice 
void allocMatrice(int nbLigne, int nbColonne, TElement ***mat);
void suppMatrice(int nbligne,TElement ***mat);
void initMatrice(TElement **matrice, int ligne, int colonne ,  TElement val );
void afficheMatrice(TElement **matrice, int ligne, int colonne );

//Allocation&Suppression 
void allocListe(Liste *liste);
void suppListe(Liste *liste);
void afficheListe(Liste liste);
void afficheListeSupp(Liste liste);

//Initialisation File, Liste
void initFile(Liste *liste);
int estVideListe(Liste liste);

//Liste
void inserOrdreCroissant(Liste *liste, int donne);
void SuppEltListeTrier(Liste *liste, int elt);
int estDansLaListeTrie(Liste l, int elt);
void inserOrdreCroissantSup(Liste *liste, CoordonneMatrice c);
void suppAllListe(Liste *liste);

//File
void emfile(File *file, int sommet);
void defile(File *file);
int SommetFile(File file);

//Pile
void initPile(Pile *pile);
void empile(Pile *pile, int sommet);
void depile(Pile *pile);
int Sommetpile(Pile pile);

//Cordonne Matrice
void afficheCordonneM(CoordonneMatrice c);
int estEgalCoordonneM(CoordonneMatrice c1, CoordonneMatrice c2);
int estSuppCoordonneM(CoordonneMatrice c1, CoordonneMatrice c2);

//Matrice Adjacente
void AllocSMatAdj(MatAdjacence *adj, int nbSom);
void suppMarAdj(MatAdjacence *adj);

//FileSucc
void AllocFilleSuc(FileSucc *fileSucc, int nbSom, int nbArc);
void afficheFileSucc(FileSucc filesucc);

//Tableau de liste
void AllocTabListe(Liste **tab, int nbSom);

//ListeAdjacence 
void afficheListeAdjacente(ListeAdjacence listeadj);

//Affiche
void afficheTab(TElement *tab, int taille);
void afficheTabSup(TElement *tab, int taille, Liste filecoor);
void afficheMatrice(TElement **matrice, int ligne, int colonne );
void afficheMatriceSup(TElement **matrice, int ligne, int colonne , File listecordonneM);

//Lecture fichier
int readFile(char* filename, MatAdjacence *mat); //Pour lire des matrices simple
int readFile2(char* filename, MatAdjacence *mat); //Pour lire des matrices avec des couts
int writeMAdjacence(char* filename, MatAdjacence m);

//Fonction comptSucceseurMatriceAdj
int cmpTelementLigneMatrice(TElement **m, int ligne, int nbColonne, File *file);
int cmpTelementLigneMatrice2(TElement **m, int ligne, int nbColonne, Pile *pile);
int cmpArret(TElement **m, int nbligne, int nbColonne);

//Fonction cmpFileSucc
int cmpTelementFileSucc(FileSucc filesucc, int sommet, File *file);

//Fonction cmpPredecesseurMatAdj
int cmpPredecesseurSommet(MatAdjacence  m, int sommet);
int cmpPredecesseurSommetL(MatAdjacence  m, int sommet, File *file);

//Conversion de Graphe 
MatIncidenteArcs conAdjtoInci(MatAdjacence *adj);
FileSucc conAdjtoFileS(MatAdjacence *adj);
ListeAdjacence conAdjtoListeAdj(MatAdjacence *adj);
MatIncidenteArcs conFileSucctoIncidence(FileSucc *filesucc);
MatAdjacence orientertoNonorienterMatAdj(MatAdjacence m);

//exercice
void exerice2(MatAdjacence m);
void exerciceParcours(MatAdjacence m);
void exerciceTriTopologique(MatAdjacence m);


//Parcours 

//MatAdj : 
//Profondeur
void parcoursProfondeurMatAdj(int sommet, MatAdjacence m);
void reParcoursProfondeurMatAdj(int sommet, MatAdjacence m, int *visite, int *nbSomVisite);
void itParcoursProfondeurMatAdj(int sommet, MatAdjacence m, int *visite, int *nbSomVisite);
int somSuivant(int s, int taille, int *tabvisite);

//Largueur
void parcoursLargueurMatAdj(int sommet, MatAdjacence m);
void itParcoursLargeurMatAdj(int sommet, MatAdjacence m, int *visite, int *nbSommetVisit);


//TriTopologique
//MatriceAdj
void triTopologiqueMatAdj(MatAdjacence m, File *file, int *circuit);


//FermetureTransitive
void fermetureTransitiveMatAdj(MatAdjacence m, int **matrice);

//ComposanteConnexe
void ComposanteFortementConnexe(MatAdjacence m, int *CFC, int nbCFC);
void parcoursProfondeurSuffixe(int sommet, int *visite, MatAdjacence m, Liste *l, int *nbSomVisite);
void parcoursProfondeurTransposeG(int sommet, int *visite, MatAdjacence m,int *CFC, int nunCFC, int *nbSomVisite);
MatAdjacence transposerMatAdj(MatAdjacence m);

//Fonction Td7.c
void exerciceTestFord(MatAdjacence m);
void fordMatAdj(int sommet, MatAdjacence m, int *D, int *P);
void execiceFordFulkhensen(MatAdjacence m);
void Dijkstra(int sommet, MatAdjacence m, int *D, int *P);
int RechercheM(Liste M, int *D);
void exerciceTestDijkstra(MatAdjacence m);
void Bellman(int sommet, MatAdjacence m, int *D, int *P);
int choisirSuivant(Liste liste, MatAdjacence graphe);
void exerciceTestBellman(MatAdjacence m);
void Floyd(MatAdjacence m, int **D, int **P);
void exerciceTestFloyd(MatAdjacence m);

//Ford&Fulkersen (Td8.c)
int fordFulkersen(int somdepart, int somarrive, MatAdjacence m);
void copieMatAdj(MatAdjacence m, MatAdjacence *mI);
int chemin(int source, int destination, MatAdjacence m, int *visite, int *parent, int compt);
int capaciteResiduelle(int source, int destination, int *parent,  MatAdjacence m);



#endif