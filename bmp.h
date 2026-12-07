
#include<string>
#include<iostream>
#include <sstream>
#include<fstream>
#include<cassert>
#include "bmp.h"

using namespace std;

using namespace Bmp;

class bmp
{

public :
    bool valideNomChemin(string& p_cheminFichier) const ;
    void openPictur(const string& p_cheminFichier) ; 
    
    bool lireFichierBinaire (const string& p_cheminFichier);
    void ecriureBMP ( string& p_cheminFichier);
    void savePictur(string& p_cheminFichier) ;
    



protected :
    string  m_cheminFichier;
   // int ;
    //int ;
    //int ;


};