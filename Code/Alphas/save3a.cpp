#include <iostream>
#include <stdio.h>
#include <fstream>
#include <conio.h>
#include <cstdlib>
#include <string>

using namespace std;

struct hasta{
	char citizen_id[18];	//Bazi Ulkelerde kimlik numarasi 18 kadar olabiliyor
	char ad[80];
	char yas[3];
	char tel_no[21]; //+905XxXXxXxXx | Baska ulke telefonlari ve Ozel hatlar icin 21 e cikardim
	string tedavi;
	string randevu_zamani; // Saat, GG/AA/YYYY
	char disci[80];
	string durum;
	string hasta_gecmisi;
	double ucret;
};

struct disci{
	char citizen_id[18]; //Bazi Ulkelerde kimlik numarasi 18 kadar olabiliyor
	char ad[80];
	char yas[3];
	char tel_no[20]; //+905XxXXxXxXx | Baska ulke telefonlari ve Ozel hatlar icin 21 e cikardim
	char unvan[35];
};

void hastaEkle();
void hastaAra();
void hastaListele();
void hastaGuncelle();
void hastaSil();
void disciEkle();
void disciAra();
void disciListele();
void disciSil();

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


//---------------Hastafonksiyonlar
void hastaEkle() {
	//ofstream yaz("hasta.dat",ios::binary | ios::app);
	cout << "Hasta Vatandaslik Numarasi: "; cin >> hasta.citizen_id;
	cout << "Hasta Adini gir: "; cin >> hasta.ad;
	cout << "Hasta Yasini gir: "; cin >> hasta.yas;
	cout << "Hasta Telefon Numarasi gir: "; cin >> hasta.tel_no;
	cout << "Hasta Tedavi Islemini gir: "; cin >> hasta.tedavi;
	cout << "Hasta Randevu Zamani (ss:dd | GG/AA/YYYY) gir: "; cin >> hasta.randevu_zamani;
	
	cout << "Hasta icin secilebilcek Disciler: " endl; 
	ifstream oku ("disci.dat" , ios::binary | ios:: app);
	oku.seekg(0,ios::end);
	int kayits = oku.tellg()/sizeof(disci);
	cout << "Disci Adi Gir: "; cin >> hasta.disci;
	
	cout << "Hasta Durumunu(Onaylandi / Onay Bekliyor/ Iptal Edildi) Gir: "; cin >> hasta.durum;
	cout << "Hasta Gecmisi Sirali Sekilde(Hastaliklar/Ameliyatlar/Ilaclar/Alerjiler Girin: "; cin >> hasta.hasta_gecmisi;
	cout << "Tedavi Ucreti: "; cin >> hasta.ucret; 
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
//------------------------

//---------------Discifonsiyonlar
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
//------------------------
