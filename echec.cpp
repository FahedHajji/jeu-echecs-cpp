#include<iostream>
#include<string>
#include <windows.h>//FORMES DES PIECES 
bool roiBlancBouge = false;
bool tourBlancheGBouge = false;
bool tourBlancheDBouge = false;
bool roiNoirBouge = false;
bool tourNoireGBouge = false;
bool tourNoireDBouge = false;
std::string symbole(char piece){
	if(piece == 'p' || piece == 'P'){ return "♟";}
	else if(piece == 't' || piece == 'T'){ return "♜";}
	else if(piece == 'c' || piece == 'C'){ return "♞";}
	else if(piece == 'f' || piece == 'F'){ return "♝";}
	else if(piece == 'd' || piece == 'D'){ return "♛";}
	else if(piece == 'r' || piece == 'R'){ return "♚";}
	else return " ";
}
void afficher(char tab[8][8]){
	std::cout<< "\033[1;38;2;255;255;255m"<<" a  b  c  d  e  f  g  h"<< "\033[0m"<<std::endl;
	for(int i=0; i<8; i++){
		for(int j=0; j<8; j++){
			std::string couleur = "\033[1;38;2;0;0;0m";//noir
			if(tab[i][j] >= 'A' && tab[i][j] <= 'Z'){
				couleur = "\033[1;38;2;255;255;255m";//blanc
			}
			if((i+j)%2==0){
				std::cout << "\033[48;5;180m" << couleur << " "<<symbole(tab[i][j])<<" "<< "\033[0m";
			}
			else{
				std::cout << "\033[48;5;18m" << couleur << " "<<symbole(tab[i][j])<<" "<< "\033[0m";
			}
		}
		std::cout<<" "<< "\033[1;38;2;255;255;255m"<<8-i<< "\033[0m"<<std::endl;
	}
}
void start(char tab[8][8],int n, int m){
	for(int i=0; i<n; i++){
		for(int j=0; j<m; j++){
			tab[i][j]=' ';
		}
	}
}
void places(char tab[8][8]){
	for (int j = 0; j < 8; j++) {
		tab[1][j] = 'p';//NoirMin
		tab[6][j] = 'P';//BlancMaj
	}
	std::string noir = "tcfdrfct";
	std::string blanc = "TCFDRFCT";
	for (int j = 0; j < 8; j++) {
		tab[0][j] = noir[j];
		tab[7][j] = blanc[j];
	}
}
bool cavalierValide(int ligD, int colD, int ligA, int colA){
	int dl = ligA - ligD;
	int dc = colA - colD;
	if(dl < 0){
		dl = -dl;
	}
	if(dc < 0){
		dc = -dc;
	}
	return (dl == 1 && dc == 2) || (dl == 2 && dc == 1);
}
bool roiValide(int ligD, int colD, int ligA, int colA){
	int dl = ligA - ligD;
	int dc = colA - colD;
	if(dl < 0){
		dl = -dl;
	}
	if(dc < 0){
		dc = -dc;
	}
	return (dl <= 1 && dc <= 1) && (dl + dc > 0);
}
bool tourValide(char tab[8][8], int ligD, int colD, int ligA, int colA){
	if(colD == colA){
		int debut = ligD;
		int fin = ligA;
		if(ligA < ligD){
			debut = ligA;
			fin = ligD;
		}
		for(int i = debut + 1; i < fin; i++){
			if(tab[i][colD] != ' '){
				return false;
			}
		}
		return true;
	}
	if(ligD == ligA){
		int debut = colD;
		int fin = colA;
		if(colA < colD){
			debut = colA;
			fin = colD;
		}
		for(int i = debut + 1; i < fin; i++){
			if(tab[ligD][i] != ' '){
				return false;
			}
		}
		return true;
	}
	return false;
}
bool fouValide(char tab[8][8], int ligD, int colD, int ligA, int colA){
	int dl = ligA - ligD;
	int dc = colA - colD;
	if(dl < 0){
		dl = -dl;
	}
	if(dc < 0){
		dc = -dc;
	}
	if(dl != dc || dl == 0){
		return false;
	}
	int l = ligD;
	int c = colD;
	for(int i = 1; i < dl; i++){
		if(l < ligA){
			l++;
		}
		else{
			l--;
		}
		if(c < colA){
			c++;
		}
		else{
			c--;
		}
		if(tab[l][c] != ' '){
			return false;
		}
	}
	return true;
}
bool dameValide(char tab[8][8], int ligD, int colD, int ligA, int colA){
	return tourValide(tab, ligD, colD, ligA, colA) || fouValide(tab, ligD, colD, ligA, colA);
}
bool pionValide(char tab[8][8], int ligD, int colD, int ligA, int colA){
	char piece = tab[ligD][colD];
	int sens = 1;
	int ligDepart = 1;
	if(piece == 'P'){
		sens = -1;
		ligDepart = 6;
	}
	int dl = ligA - ligD;
	int dc = colA - colD;
	if(dc == 0){
		if(dl == sens && tab[ligA][colA] == ' '){
			return true;
		}
		if(ligD == ligDepart && dl == 2 * sens && tab[ligD + sens][colD] == ' ' && tab[ligA][colA] == ' '){
			return true;
		}
		return false;
	}
	if((dc == 1 || dc == -1) && dl == sens && tab[ligA][colA] != ' '){
		return true;
	}
	return false;
}
void trouverRoi(char tab[8][8], bool blanc, int& lig, int& col){
	char roi = 'r';
	if(blanc){
		roi = 'R';
	}
	for(int i = 0; i < 8; i++){
		for(int j = 0; j < 8; j++){
			if(tab[i][j] == roi){
				lig = i;
				col = j;
			}
		}
	}
}
bool pieceValide(char tab[8][8], int ligD, int colD, int ligA, int colA){
	char p = tab[ligD][colD];
	if(p == 'c' || p == 'C'){
		return cavalierValide(ligD, colD, ligA, colA);
	}
	if(p == 'r' || p == 'R'){
		return roiValide(ligD, colD, ligA, colA);
	}
	if(p == 't' || p == 'T'){
		return tourValide(tab, ligD, colD, ligA, colA);
	}
	if(p == 'f' || p == 'F'){
		return fouValide(tab, ligD, colD, ligA, colA);
	}
	if(p == 'd' || p == 'D'){
		return dameValide(tab, ligD, colD, ligA, colA);
	}
	if(p == 'p' || p == 'P'){
		return pionValide(tab, ligD, colD, ligA, colA);
	}
	return false;
}
bool roiEnEchec(char tab[8][8], bool blanc){
	int lr, cr;
	trouverRoi(tab, blanc, lr, cr);
	for(int i = 0; i < 8; i++){
		for(int j = 0; j < 8; j++){
			char p = tab[i][j];
			if(p != ' '){
				bool pieceBlanche = (p >= 'A' && p <= 'Z');
				if(pieceBlanche != blanc){
					if(pieceValide(tab, i, j, lr, cr)){
						return true;
					}
				}
			}
		}
	}
	return false;
}
bool petitRoque(char tab[8][8], bool blanc){
	int lig = 0;
	char roi = 'r';
	char tour = 't';
	bool bouge = roiNoirBouge || tourNoireDBouge;
	if(blanc){
		lig = 7;
		roi = 'R';
		tour = 'T';
		bouge = roiBlancBouge || tourBlancheDBouge;
	}
	if(bouge || tab[lig][4] != roi || tab[lig][7] != tour){
		return false;
	}
	if(tab[lig][5] != ' ' || tab[lig][6] != ' '){
		return false;
	}
	if(roiEnEchec(tab, blanc)){
		return false;
	}
	tab[lig][4] = ' ';
	tab[lig][5] = roi;
	bool echec1 = roiEnEchec(tab, blanc);
	tab[lig][5] = ' ';
	tab[lig][6] = roi;
	bool echec2 = roiEnEchec(tab, blanc);
	tab[lig][6] = ' ';
	tab[lig][4] = roi;
	if(echec1 || echec2){
		return false;
	}
	tab[lig][4] = ' ';
	tab[lig][6] = roi;
	tab[lig][7] = ' ';
	tab[lig][5] = tour;
	return true;
}
bool grandRoque(char tab[8][8], bool blanc){
	int lig = 0;
	char roi = 'r';
	char tour = 't';
	bool bouge = roiNoirBouge || tourNoireGBouge;
	if(blanc){
		lig = 7;
		roi = 'R';
		tour = 'T';
		bouge = roiBlancBouge || tourBlancheGBouge;
	}
	if(bouge || tab[lig][4] != roi || tab[lig][0] != tour){
		return false;
	}
	if(tab[lig][1] != ' ' || tab[lig][2] != ' ' || tab[lig][3] != ' '){
		return false;
	}
	if(roiEnEchec(tab, blanc)){
		return false;
	}
	tab[lig][4] = ' ';
	tab[lig][3] = roi;
	bool echec1 = roiEnEchec(tab, blanc);
	tab[lig][3] = ' ';
	tab[lig][2] = roi;
	bool echec2 = roiEnEchec(tab, blanc);
	tab[lig][2] = ' ';
	tab[lig][4] = roi;
	if(echec1 || echec2){
		return false;
	}
	tab[lig][4] = ' ';
	tab[lig][2] = roi;
	tab[lig][0] = ' ';
	tab[lig][3] = tour;
	return true;
}
bool deplacer(char tab[8][8], std::string depart, std::string arrivee,bool tourBlanc){
	int colD = depart[0] - 'a';//a=97
	int ligD = 8 - (depart[1] - '0');//0=48
	int colA = arrivee[0] - 'a';
	int ligA = 8 - (arrivee[1] - '0');
	if(tab[ligD][colD]!=' '){
		char piece = tab[ligD][colD];
		char cible = tab[ligA][colA];
		bool pieceBlanche = (piece >= 'A' && piece <= 'Z');
		bool cibleBlanche = (cible >= 'A' && cible <= 'Z');
		bool pieceNoire = (piece >= 'a' && piece <= 'z');
		bool cibleNoire = (cible >= 'a' && cible <= 'z');
		if(pieceBlanche != tourBlanc){
			std::cout << "ce n'est pas votre piece" << std::endl;
			return false;
		}
		if(cible != ' ' && ((pieceBlanche == cibleBlanche)||(pieceNoire == cibleNoire))){
			std::cout<<"vous ne pouvez pas prendre votre propre piece"<<std::endl;
			return false;
		}
		if((piece == 'r' || piece == 'R') && ligD == ligA && colD == 4 && colA == 6){
			if(petitRoque(tab, tourBlanc)){
				if(tourBlanc){
					roiBlancBouge = true;
				}
				else{
					roiNoirBouge = true;
				}
				return true;
			}
			std::cout << "roque impossible" << std::endl;
			return false;
		}
		if((piece == 'r' || piece == 'R') && ligD == ligA && colD == 4 && colA == 2){
			if(grandRoque(tab, tourBlanc)){
				if(tourBlanc){
					roiBlancBouge = true;
				}
				else{
					roiNoirBouge = true;
				}
				return true;
			}
			std::cout << "roque impossible" << std::endl;
			return false;
		}
		if((piece == 'c' || piece == 'C') && !cavalierValide(ligD, colD, ligA, colA)){
			std::cout << "mouvement impossible pour un cavalier" << std::endl;
			return false;
		}
		if((piece == 'r' || piece == 'R') && !roiValide(ligD, colD, ligA, colA)){
			std::cout << "mouvement impossible pour un roi" << std::endl;
			return false;
		}
		if((piece == 't' || piece == 'T') && !tourValide(tab, ligD, colD, ligA, colA)){
			std::cout << "mouvement impossible pour une tour" << std::endl;
			return false;
		}
		if((piece == 'f' || piece == 'F') && !fouValide(tab, ligD, colD, ligA, colA)){
			std::cout << "mouvement impossible pour un fou" << std::endl;
			return false;
		}
		if((piece == 'd' || piece == 'D') && !dameValide(tab, ligD, colD, ligA, colA)){
			std::cout << "mouvement impossible pour une dame" << std::endl;
			return false;
		}
		if((piece == 'p' || piece == 'P') && !pionValide(tab, ligD, colD, ligA, colA)){
			std::cout << "mouvement impossible pour un pion" << std::endl;
			return false;
		}
		tab[ligA][colA] = piece;
		tab[ligD][colD] = ' ';
		if(roiEnEchec(tab, tourBlanc)){
			tab[ligD][colD] = piece;
			tab[ligA][colA] = cible;
			std::cout << "votre roi serait en echec" << std::endl;
			return false;
		}
		if((piece == 'P' && ligA == 0) || (piece == 'p' && ligA == 7)){//PromotionPion
			std::string choix = "";
			while(choix != "d" && choix != "t" && choix != "f" && choix != "c"){
				std::cout << "Promotion ! d (dame), t (tour), f (fou) ou c (cheval): ";
				std::cin >> choix;
			}
			char nouvelle = choix[0];
			if(piece == 'P'){
				nouvelle = nouvelle - 'a' + 'A';
			}
			tab[ligA][colA] = nouvelle;
		}
		if(ligD == 7 && colD == 4){ roiBlancBouge = true; }
		if(ligD == 0 && colD == 4){ roiNoirBouge = true; }
		if((ligD == 7 && colD == 0) || (ligA == 7 && colA == 0)){ tourBlancheGBouge = true; }
		if((ligD == 7 && colD == 7) || (ligA == 7 && colA == 7)){ tourBlancheDBouge = true; }
		if((ligD == 0 && colD == 0) || (ligA == 0 && colA == 0)){ tourNoireGBouge = true; }
		if((ligD == 0 && colD == 7) || (ligA == 0 && colA == 7)){ tourNoireDBouge = true; }
		return true;
	}
	else{
		std::cout<<"case vide"<<std::endl;
		return false;
		}
	
}
bool mouvementPossible(char tab[8][8], bool blanc){//echecEtMat
	for(int i = 0; i < 8; i++){
		for(int j = 0; j < 8; j++){
			char piece = tab[i][j];
			if(piece != ' '){
				bool pieceBlanche = (piece >= 'A' && piece <= 'Z');
				if(pieceBlanche == blanc){
					for(int a = 0; a < 8; a++){
						for(int b = 0; b < 8; b++){
							char cible = tab[a][b];
							bool cibleBlanche = (cible >= 'A' && cible <= 'Z');
							if(cible == ' ' || cibleBlanche != blanc){
								if(pieceValide(tab, i, j, a, b)){
									tab[a][b] = piece;
									tab[i][j] = ' ';
									bool echec = roiEnEchec(tab, blanc);
									tab[i][j] = piece;
									tab[a][b] = cible;
									if(!echec){
										return true;
									}
								}
							}
						}
					}
				}
			}
		}
	}
	return false;
}
bool materielInsuffisant(char tab[8][8]){
	int x = 0;
	for(int i = 0; i < 8; i++){
		for(int j = 0; j < 8; j++){
			char p = tab[i][j];
			if(p == 'p' || p == 'P' || p == 't' || p == 'T' || p == 'd' || p == 'D'){
				return false;
			}
			if(p == 'c' || p == 'C' || p == 'f' || p == 'F'){
				x++;
			}
		}
	}
	return x <= 1;
}
bool validite(std::string s){
	if(s.length() != 2){
		return false;
	}
	if(s[0] < 'a' || s[0] > 'h'){
		return false;
	}
	if(s[1] < '1' || s[1] > '8'){
		return false;
	}
	return true;
}

int main(){
	SetConsoleOutputCP(CP_UTF8);//FORME DES PIECES
	char tab[8][8];
	start(tab,8,8);
	places(tab);
	afficher(tab);
	std::string depart, arrivee;
	bool tourBlanc = true;
	while(true){
		if(tourBlanc){
			std::cout << "Tour des blancs" << std::endl;
		}
		else{
			std::cout << "Tour des noirs" << std::endl;
		}
		std::cout<<"depart de: ";
		std::cin >> depart; 
		std::cout<<std::endl;
		std::cout<<"arrivee a: ";
		std::cin >> arrivee;
		std::cout<<std::endl;
		std::cout << depart << " --> " << arrivee << std::endl;
		if(validite(depart) && validite(arrivee)){
			if(deplacer(tab, depart, arrivee,tourBlanc)){
			tourBlanc = !tourBlanc;
			}
		}
		else{
			std::cout << "case invalide" << std::endl;
		}
		afficher(tab);
		if(materielInsuffisant(tab)){
			std::cout << "Match nul : materiel insuffisant" << std::endl;
			break;
		}
		if(roiEnEchec(tab, tourBlanc)){
			if(!mouvementPossible(tab, tourBlanc)){
				std::cout << "Echec et mat !" << std::endl;
				if(tourBlanc){
					std::cout << "Les noirs gagnent" << std::endl;
				}
				else{
					std::cout << "Les blancs gagnent" << std::endl;
				}
				break;
			}
			else{
				std::cout << "Echec !" << std::endl;
			}
		}
		else if(!mouvementPossible(tab, tourBlanc)){
			std::cout << "Pat ! Match nul" << std::endl;
			break;
		}
	}
	return 0;
}