#include<iostream>
#include<string>
#include<sstream>
#include<cctype>
#include<fstream>
#include <windows.h>
#include <shellapi.h>
#include "bmp.h"
using namespace std;
using namespace util;

namespace Bmp
{
bool bmp::valideNomChemin (string p_cheminFichier) 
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



void bmp::openPictur(string& p_cheminFichier)  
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

 void  bmp::savePictur() 
    {
        cout << " entre le chemin de sauvegarde du fichier avec le nom du fichier et l'extension .bmp : " << endl; 
    }
 bmp bmp::printPictur() 
 {
    return ;
 }





}