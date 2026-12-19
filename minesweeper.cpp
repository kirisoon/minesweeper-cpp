#include <iostream>
#include <array>
#include <string>
#include <fstream>

const int taille =8;
const int dl[8]={1,0,1,1,-1,0,-1,-1};
const int dc[8]={0,1,1,-1,0,-1,-1,1};


using ligne = std::array <char,taille>;
using Grille = std::array <ligne,taille>;

void initialiseGrille (Grille &Jeu, char symbole)
{
    for(int l=0;l<taille;++l)
    {
        for(int c=0;c<taille;++c)
        {
            Jeu[l][c] = symbole;
        }
    }
}


void afficheBordure()
{
    std::cout << "  +";
    for(int i =0;i<taille;++i)
    {
        std::cout << "-+";   
    }
    std::cout << std::endl;
}
void afficheGrille(const Grille &Jeu)
{
    std::cout << "   ";
    for(int i=0;i<taille;++i)
    {
        std::cout << i+1 << " ";
    }
    std::cout << std::endl;

    afficheBordure();

    for(int l=0;l<taille;++l)
    {
        std::cout << l+1 << " |";
        for(int c=0;c<taille;++c)
        {
            std::cout << Jeu[l][c] << "|";
        }
        std::cout << std::endl;
    }

    afficheBordure();
}

bool dansGrille(const Grille &Jeu,int ligne,int colonne)
{
    return ligne<taille and ligne>=0 and colonne<taille and colonne >=0;
}


int lireMines(std::string NomFichier, Grille & Mines)
{
    int compteurmine =0;
    std::ifstream fichier(NomFichier);
    if(fichier.is_open())
    {
        int ligne;
        int colonne;
        char mine = '*';
        while((fichier >> ligne >> colonne))
        {
            if(dansGrille(Mines,ligne-1,colonne-1) and  Mines[ligne-1][colonne-1] != '*')
            {
                Mines[ligne-1][colonne-1] = mine;
                compteurmine = compteurmine +1;
            }
            else
            {
                std::cout <<ligne << " " << colonne << " est ignoree";
                std::cout << std::endl;
            }
            
        }
    }
    else
    {   
        compteurmine =-1;
    }
    return compteurmine;
}

int compteVoisines(const Grille &Mines,int ligne,int colonne)
{
    
    int compteur =0;
    for(int d=0;d<8;++d)
    {
        if(dansGrille(Mines,ligne,colonne) and dansGrille(Mines,ligne+dl[d],colonne+dc[d]))
        {
            if(Mines[ligne + dl[d]][colonne +dc[d]] =='*')
            {
                compteur = compteur +1;
            }

        }
        
    }
    return compteur ;
}

bool decouvre(const Grille &Mines,Grille &Jeu,int ligne,int colonne)
{
    if(Mines[ligne][colonne] =='*')
    {
        return true;
    }
    else
    {
        int compteur =compteVoisines(Mines,ligne,colonne);
        Jeu[ligne][colonne] = '0' + compteur;
        if (Jeu[ligne][colonne] == '0')
        { 
            for(int d =0;d<8;++d)
            {
                if(dansGrille(Jeu,ligne+dl[d],colonne +dc[d]))
                {
                    if(Jeu[ligne + dl[d]][colonne + dc[d]] == '#')
                    {
                        decouvre(Mines,Jeu,ligne + dl[d],colonne + dc[d]);
                    }
                }
            }
        }
        return false;
    }
}

int nbCachees(const Grille &Jeu,char symbole)
{
    int compteur=0;
    for(int l=0;l<taille;++l)
    {
        for(int c=0;c<taille;++c)
        {
            if(Jeu[l][c]== symbole)
            {
                compteur = compteur +1;
            }
        }
    }
    return compteur;
}

bool victoire(const Grille &Jeu,int nbMines)
{
    int compteur1 = nbCachees(Jeu,'#');
    
    {
    if(compteur1 == nbMines)
    {
        return true;
    }
    else
    {
        return false;
    }
    }
    
}

void releverMines(Grille &Jeu,const Grille &Mines)
{
    
    for(int l =0;l<taille;++l)
    {
        for(int c=0;c<taille;++c)
        {
            if(Mines[l][c] == '*')
            {
                Jeu[l][c] = Mines[l][c];
            }
        } 
    }
    afficheGrille(Jeu);
    
}

int main()
{
    Grille Demineur;
    Grille Mines;
    char symbole1='#';
    char symbole2=' ';
    initialiseGrille(Demineur,symbole1);
    initialiseGrille(Mines,symbole2);
    int ligne;
    int colonne;
    bool perdu =false;
    std::string NomFichier;
    std::cout << "donner le nom du fichier : ";
    std::cin >> NomFichier;
    int compteurmines =lireMines(NomFichier,Mines);
    if(compteurmines !=-1)
    {

    do
    {
        afficheGrille(Demineur);
        std::cout << "donner une ligne puis une colonne de 1 a 8 : ";
        do
        {
        std::cin >> ligne;
        std::cin >> colonne;
        }while(!dansGrille(Demineur,ligne-1,colonne-1));
         perdu = decouvre(Mines,Demineur,ligne-1,colonne-1);

    }while(!victoire(Demineur,compteurmines) and !perdu);
    if(perdu)
    {
        releverMines(Demineur,Mines);
        std::cout << "Boum ! Perdu" << std::endl;
        
    }
    else
    {
       releverMines(Demineur,Mines);
        std::cout << "Bravo!" << std::endl;
    }
}
else
{
    std::cout << "Erreur le fichier ne s'ouvre pas";
    std::cout << std::endl;
}
    return 0;
}
