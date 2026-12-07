#include<string>
#include<iostream>
#include <sstream>
#include<cassert>
#include <limits>

#include "bmp.h"
#include "image.h"

using namespace std;
using namespace Bmp;


string inverserNom (string& name)
{
    int T = name.length();
    char A;
    int i = 0;
    int j = T-1;
    while (i<j)
    {
        A = name [i];
        name[i] = name [j];
        name[j] = A;
        i++;
        j--;
    }
    return name;
}

int 
main()
{   
    
    int choix;  
    string cheminFichier;
    char Ch ;
    string nom ;
    int numbre;
    
    

    cout << "image actuelle : aucune"<< endl;
    cout << "1.ouvrir une image BMP."<< endl;
    cout << "0.Quitter."<< endl;
    cout << "Votre choix : "<< endl;
    cin >> choix;

    while (choix !=1 and choix !=0)
    {
        cout << " Entre un numéro 1 ou 0, merci";
        cin >> choix; 
    }
    
    // choix = 1
    if (choix == 1)
    {
        cout << " entre un lien vers votre image"<< endl;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        bmp maBMP;
        getline(cin, cheminFichier);

        while(!lireFichierBinaire(cheminFichier) or !valideNomChemin(cheminFichier) )
            {
                cout << " entre un lien vers une image valide !"<< endl;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
                getline(cin, cheminFichier); 
            }
        maBMP.openPictur(cheminFichier);

        int i = cheminFichier.length();
        nom.clear();
        while (i > 0 and cheminFichier[i-1] != '/' and cheminFichier[i-1] != '\\')
        {
            nom += cheminFichier[i-1];
            i--;
        }
        cout << "Image actuelle : "<<inverserNom(nom) << endl;
        

        cout << " 1.Ouvrir une autre image ?"<< endl;
        cout << " 2.Appliquer un filtre"<< endl;
        cout << " 3.Rotation de l'image "<< endl;
        cout << " 4.Symétrie horizontale"<< endl;
        cout << " 5.Enregistrer sous ..."<< endl;
        cout << "0.Quitter."<< endl;
        cout << "votre choix ici :"<< endl;
        cin >> numbre;

        while (numbre < 0 or numbre >5 )
        {
            cout << " Entre un numéro 0 et 5, merci";
            cin >> numbre; 
        }

        if (numbre == 1)
        {
            while (numbre == 1)
            {
                
                cout << " entre un lien vers votre image"<< endl;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
                getline(cin, cheminFichier);

                while(!lireFichierBinaire(cheminFichier) or !valideNomChemin(cheminFichier) )
                {
                    cout << " entre un lien vers une image valide !"<< endl;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
                    getline(cin, cheminFichier); 
                }
                maBMP.openPictur(cheminFichier);



                int i = cheminFichier.length();
                nom.clear();
                while (i > 0 and cheminFichier[i-1] != '/' and cheminFichier[i-1] != '\\')
                {
                    nom += cheminFichier[i-1];
                    i--;
                }
                cout << " Image actuelle : "<<inverserNom(nom) << endl;
                
                cout << " 1.Ouvrir une autre image ?"<< endl;
                cout << " 2.Appliquer un filtre"<< endl;
                cout << " 3.Rotation de l'image "<< endl;
                cout << " 4.Symétrie horizontale"<< endl;
                cout << " 5.Enregistrer sous ..."<< endl;
                cout << "0.Quitter."<< endl;
                cout << "votre choix ici :"<< endl;
                cin >> numbre;

                while (numbre < 0 or numbre >5 )
                {
                    cout << " Entre un numéro 0 et 5, merci";
                    cin >> numbre; 
                }
                if (numbre !=1 )
                {
                    break;
                }
            }
        }
        
        if (numbre == 2)
        {
            cout << "a.Niveaux de gris."<< endl;
            cout << "b.Négatif."<< endl;
            cout << "c.Luminosité."<< endl;
            cin >> Ch;
            while (Ch!= 'a' and Ch!= 'b' and Ch!= 'c')
            {
                cout << "Entrez une lettre entre 'a , b , c '"<< endl;
                cin >> Ch;
            }
            if (Ch == 'a')
            {
                /* code Niveaux de gris*/
            }
            else if (Ch == 'b')
            {
                /* code Négatif */
            }
            else 
            {
                /* code Luminosité*/
            }
        }

        if (numbre == 3)
        {
            /* code Relation de l'image */
        }
        if (numbre == 4)
        {
            /* code  Symétrie horizontale*/
        }
        if (numbre == 5)
        {
            /* code Enregistrer sous*/
        }
    }

    // choix = 0
    else 
    {
        /*Quitte le programe*/
        return 0;
     }
}   