
#include<string>
#include<sstream>
#include<cctype>
#include<fstream>
#include<iostream>
#include <cstdint>
#include<vector>
#include <windows.h>
#include <shellapi.h>
#include "bmp.h"
using namespace std;

namespace Bmp
{
bool bmp::valideNomChemin ( string p_cheminFichier) 
{
    if (p_cheminFichier.empty())
    {
        cout << " le lien est vide entré un lien valide !."<< endl;
        return false;
    }

    if (p_cheminFichier.length() < 5)
    {
       cout << " votre lien pour le fichier est incorrect. "<< endl;
       return false;
    }

    int T = p_cheminFichier.length(); 
    if (p_cheminFichier[0] == ' ' or p_cheminFichier[T-1] == ' ' or
        p_cheminFichier[0] == '"' or p_cheminFichier[T-1] =='"' )
            {
                cout <<"chemin ne doit pas commencer ou finir par un espace ou un guillemet.!. " << endl; 
                return false;
            }
    
    for (char& c :p_cheminFichier ) // pour convirtire tous les majuscules en minuscules
            {
                c = static_cast<char>(tolower(static_cast<unsigned char>(c))) ; 
            }
            
    if(p_cheminFichier[T-1] != 'p' or p_cheminFichier[T-2] != 'm' or
        p_cheminFichier[T-3] != 'b'
        or p_cheminFichier[T-4] != '.')
            {
                cout <<" sélectionnez un fichier de type '.bmp'." << endl;
                return false;
            } 

    return true ;
}



void bmp::openPictur(string p_cheminFichier)  
{
    while (!valideNomChemin(p_cheminFichier))
    {
        cout << " entre un nom valide "<< endl;
        getline(cin, p_cheminFichier); // cin.ignore c'est pour de utiliser un nombre qui etait entre avant 
    }
// API ShellExecute pour ouvrire l'image dans un navigateur par défaut

    HINSTANCE result = ShellExecuteA(
        nullptr,    // Fenêtre parente (HWND)
        "open",    // Action ("open", "edit", "print", etc.)
        p_cheminFichier.c_str(), // Fichier, dossier ou URL à ouvrir
        nullptr,    // Arguments (si c'est un exécutable)
        nullptr,    // Répertoire de travail (nullptr = courant)
        SW_SHOWNORMAL   // nShowCmd : affichage normal de la fenêtre
        );
    if (reinterpret_cast<INT_PTR>(result) <= 32)
     {
        cout << "Impossible d'ouvrir l'image api "<< endl;
        return ; 
     }
    
}

bool bmp::lireFichierBinaire (const string& p_cheminFichier)
{
    ifstream fichier(p_cheminFichier, ios::binary);
    if(!fichier.is_open())
    {
        cout << "Début de licture"<<endl;
        cerr << "Erreur : Fichier introuvable !" << endl;
        return false;  
    }

    char entete[14];
    if (!fichier.read(entete,14))
    {
        cerr << "Fichier trop court : ce n'est pas un BMP valide"<< endl;
        return false;
    }
    if (entete[0] != 'B' or entete[1] != 'M')
    {
        cerr << "Ce n'est pas un fichier BMP"<<endl;
        return false;
    }

    //1. Décalage des données de pixels (octets 10 à 13 de l'en-tête de fichier)
    uint32_t decalagePixels = *reinterpret_cast<uint32_t*>(&entete[10]);

    // 2. Lecture des 40 octets suivants (BITMAPINFOHEADER)
    char infoEntete[40];
    if (!fichier.read(infoEntete, 40))
    {
        cerr <<"EN-tete d'information BMP incomplet"<<endl;
            return false;
    }
    // largeur octets 4 a 7
    int32_t largeur = *reinterpret_cast<int32_t*>(&infoEntete[4]);

    // Hauteur octet 8 a 11
    int32_t hauteur = *reinterpret_cast<int32_t*>(&infoEntete[8]);

    // Profondeur octet 14 a 15
    int16_t profondeur = *reinterpret_cast<int16_t*>(&infoEntete[14]);

    //compression octet 16 a 19
    int32_t compression = *reinterpret_cast<int32_t*>(&infoEntete[16]);
     /*affichage de résultat*/
    cout << "Largeur : "<< largeur<<" px"<<endl;
    cout << "Hauteur : "<< hauteur <<" px"<<endl;
    cout << "Profondeur : "<< profondeur <<" bits"<<endl;
    cout << "compression :"<< compression <<endl;

    // Positionnement au début des données de pixels avant la boucle de lecture
    fichier.seekg(decalagePixels, ios::beg);
    if(!fichier)
    {
        cerr<< "Erreur lors du positionnement dans le fichier !" << endl;
        return false;
    }
    /*Contrôler le format*/

    if (hauteur <= 0)
    {
        /*hauteur doit être strictement supérieure à 0. 
        Une hauteur négative signifie que les lignes sont stockées de haut en bas*/
        cerr <<"Forme d'hauteur invalide,La hauteur doit être positive !"<<endl;
        return false;
    }
    /*doit être égale à 24. Sinon, l'image n'est pas en 24 bits.*/
    if (profondeur != 24)
    {
        cerr << "L'image n'est en 24 bits !"<<endl;
        return false; 
    }
    /*doit être égale à 0. Une valeur différente indique une image compressée*/
    if (compression != 0)
    {
        cerr << "L'image est compressée !"<<endl;
        return false;
    }
    
    // calcule de nombre d'octets qui contiennent réellement les couleurs d'une ligne
    int tailleUtile = largeur*3;

    // calcule de taille ligne 
    int tailleLigne = ((tailleUtile + 3) / 4) * 4;


    /*afichege des valeur */
    cout << "taille utile : "<< tailleUtile << "octets"<< endl;
    cout << "taille ligne : "<<tailleLigne << "octets"<< endl;
    /*Le remplissage, ce sont des octets inutiles ajoutés à la fin de chaque ligne*/
    cout << "Remplissage : "<< tailleLigne - tailleUtile << "octets"<<endl;


    /* un tableau pour metrre toutes les lignes*/
    vector<char> tableau(tailleLigne * abs(hauteur)); /*abs : la valeur absolue*/
    for (int i = 0 ; i < hauteur ; i ++ )
    {
        if (!fichier.read(&tableau[i * tailleLigne ] , tailleUtile))
        {
            cerr << "Fin de fichier"<< endl;
            return false;
        }
        fichier.seekg(tailleLigne - tailleUtile, ios::cur); /*seekg(n, ios::cur) avance de n octets à partir de la position actuelle*/
    }
    cout << "Lecture est bien terminée :"<< tableau.size()<< "octets lus " << endl;

    return true;
}

 /*void  bmp::savePictur() 
    {
        cout << " entre le chemin de sauvegarde du fichier avec le nom du fichier et l'extension .bmp : " << endl; 
    }
 bmp bmp::printPictur() 
 {
    return ;
 }*/





}