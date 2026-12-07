
#include<string>
#include<iostream>
#include <sstream>
#include<cassert>
#include "bmp.h"

using namespace std;

using namespace Bmp;

class bmp
{

public :
    bool valideNomChemin(string& p_cheminFichier) const ;
    void openPictur(string p_cheminFichier) ; 
    
    void savePictur(string p_cheminFichier) ;
    void callMethod() const;



protected :
    string  m_cheminFichier;
   // int ;
    //int ;
    //int ;


};