#include <iostream>
#include <stdio.h>
#include <fstream>
#include <conio.h>
#include <cstdlib>
#include <string>

using namespace std;

struct Hasta{
	char[11] tc;	
	char[80] ad;
	char[3] yas;
	char[13] phone; //+905XxXXxXxXx
	string tedavi;
	char[80] disci;
	string durum;
	double ucret;
};

void hastaEkle(){
	
	return 0;
}
void hastaAra(){
	
	return 0;
}
void hastaListele(){
	
	return 0;
}
void hastaGuncelle(){
	
	return 0;
}
void hastaSil(){
	
	return 0;
}
void disciEkle(){
	
	return 0;
}
void disciAra(){
	
	return 0;
}
void disciListele(){
	
	return 0;
}
void disciSil(){
	
	return 0;
}



int main(){
	bool shutdown = 0;
	while (shutdown == 0){
		
	int islem;
	cout << "|--------DIS KLINIGI HASTA TAKIP SISTEMI--------|" << endl;
	cout << "|                                               |" << endl;
	cout << "|                 1-HASTA EKLE                  |" << endl;
	cout << "|                 2-HASTA ARA                   |" << endl;
	cout << "|                 3-HASTALARI LISTELE           |" << endl;
	cout << "|                 4-HASTA GUNCELLE              |" << endl;
	cout << "|                 5-HASTA SIL                   |" << endl;
	cout << "|                                               |" << endl;
	cout << "|--------------PERSONNEL  SISTEMI---------------|" << endl;
	cout << "|                                               |" << endl;
	cout << "|                 6-DISCI EKLE                  |" << endl;
	cout << "|                 7-DISCI ARA                   |" << endl;
	cout << "|                 8-DISCI LISTELE               |" << endl;
	cout << "|                 9-DISCI SIL                   |" << endl;
	cout << "|                                               |" << endl;	
	cout << "|-----------------------------------------------|" << endl;
	cout << "|                 0-SISTEMI KAPAT               |" << endl;
	cout << "|-----------------------------------------------|" << endl;

	cout << "                  Islem:  ";
	cin >> islem;
	
	switch (islem) {
		case 1:
			cout << "Testing 1 \n" << endl;
	break;
		case 2:
			cout << "Testing 2 \n" << endl;
	break;
		case 3:
			cout << "Testing 3 \n" << endl;
	break;
		case 4:
			cout << "Testing 4 \n" << endl;
	break;
		case 5:
			cout << "Testing 5 \n" << endl;
	break;
		case 6:
			cout << "Testing 6 \n" << endl;
	break;
		case 7:
			cout << "Testing 7 \n" << endl;
	break;
		case 8:
			cout << "Testing 8 \n" << endl;
	break;
		case 9:
			cout << "Testing 9 \n" << endl;
	break;
		case 0:
			cout << "Sistem kapatiliyor...";
			shutdown = 1;
	break;
		default:
			cout << "Hata Olustu" << endl;
	break;
	}
	
	
}
	return 0;
}
