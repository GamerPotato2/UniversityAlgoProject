#include <iostream>
#include <stdio.h>
#include <fstream>
#include <conio.h>
#include <cstdlib>
#include <string>

using namespace std;

struct {
	int tc;	
	string ad;
	int yas;
	string phone;
	string tedavi;
	string disci;
	string durum;
	double ucret;
};




int main(){
	cout << "|--------DIS KLINIGI HASTA TAKIP SISTEMI--------|" << endl;
	cout << "|                                               |" << endl;
	cout << "|                  1-HASTA EKLE                 |" << endl;
	cout << "|                  2-HASTA ARA                  |" << endl;
	cout << "|                  3-HASTALARI LISTELE          |" << endl;
	cout << "|                  4-HASTA GUNCELLE             |" << endl;
	cout << "|                  5-HASTA SIL                  |" << endl;
	cout << "|                                               |" << endl;
	cout << "|--------------PERSONNEL  SISTEMI---------------|" << endl;
	cout << "|                                               |" << endl;
	cout << "|                  6-DISCI EKLE                 |" << endl;
	cout << "|                  7-DISCI ARA                  |" << endl;
	cout << "|                  8-DISCI LISTELE              |" << endl;
	cout << "|                  9-DISCI SIL                  |" << endl;
	cout << "|                                               |" << endl;	
	cout << "|-----------------------------------------------|" << endl;
	return 0;
}
