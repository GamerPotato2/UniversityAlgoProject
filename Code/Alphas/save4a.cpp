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
	char tedavi[300];
	char randevu_zamani[25]; // Saat, GG/AA/YYYY
	char disci[80];
	char durum[30];
	char hasta_gecmisi[300];
	double ucret;
};

struct disci{
	char citizen_id[18]; //Bazi Ulkelerde kimlik numarasi 18 kadar olabiliyor
	char ad[80];
	char yas[3];
	char tel_no[20]; //+905XxXXxXxXx | Baska ulke telefonlari ve Ozel hatlar icin 21 e cikardim
	char unvan[35];
};

//------Fonksiyon ve Struct Tanýmlamalarý
void hastaEkle();
void hastaAra();
void hastaListele();
void hastaGuncelle();
void hastaSil();
void disciEkle();
void disciAra();
void disciListele();
void disciSil();
disci d;
hasta h;
//--------------------------------------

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
	ofstream yaz("hasta.dat",ios::binary | ios::app);
	cout << "Hasta Vatandaslik Numarasi: "; cin >> h.citizen_id;
	cout << "Hasta Adini gir: "; cin >> h.ad;
	cout << "Hasta Yasini gir: "; cin >> h.yas;
	cout << "Hasta Telefon Numarasi gir: "; cin >> h.tel_no;
	cout << "Hasta Tedavi Islemini gir: "; cin >> h.tedavi;
	cout << "Hasta Randevu Zamani (ss:dd | GG/AA/YYYY) gir: "; cin >> h.randevu_zamani;
	
	//------Hastaya Disci Atama
	cout << "Hasta icin secilebilcek Disciler: " << endl; 
	disciListele();
	cout << "Disci Adi Gir: "; cin >> h.disci;
	//------
	
	cout << "Tedavi Durumunu(Onaylandi / Onay Bekliyor / Iptal Edildi) Gir: "; cin >> h.durum;
	cout << "Hasta Gecmisi Sirali Sekilde(Hastaliklar/Ameliyatlar/Ilaclar/Alerjiler Girin: "; cin >> h.hasta_gecmisi;
	cout << "Tedavi Ucreti: "; cin >> h.ucret;
	yaz.write((char*)&h, sizeof(h));
	yaz.close();
	cout << " \nkayit eklendi" << endl;
	
}


void hastaAra(){
	
	
}


void hastaListele(){
	ifstream oku("hasta.dat" , ios::binary | ios::app);
	oku.seekg(0,ios::end);
	int kayits = oku.tellg()/sizeof(hasta);
	cout << "Toplam Hasta Kayit Sayisi:" << kayits << endl;
	
	for (int i = 0; i < kayits; i++){
		oku.seekg(i*sizeof(hasta));
		oku.read((char*)&h, sizeof(h));
		
		cout << i+1 << ". Hastanin Bilgileri " << endl;
		 cout << "Hasta Vatandaslik Numarasi: " << h.citizen_id;
		 cout << "Hasta Adi: " << h.ad << endl;
		 cout << "Hasta Yasi: " << h.yas << endl;
		 cout << "Hasta Telefon Numarasi: " << h.tel_no << endl;
		 cout << "Hasta Tedavi Islemi: " << h.tedavi << endl;
		 cout << "Hasta Randevu Zamani: " << h.randevu_zamani << endl;
		 cout << "Sorumlu Disci: " << h.disci << endl;
		 cout << "Tedavi Durumu: " << h.durum << endl;
		 cout << "Tedavi Ucreti: " << h.ucret << endl;
	}
	
}
void hastaGuncelle(){
	
	
}
void hastaSil(){
	
	
}
//------------------------

//---------------Discifonsiyonlar
void disciEkle(){
	ofstream yaz("disci.da", ios::binary | ios::app);
	cout << "Disci Vatandaslik Numarasi: "; cin >> d.citizen_id;
	cout << "Disci Adi: "; cin >> d.ad;
	cout << "Disci Yasi: "; cin >> d.yas;
	cout << "Disci Telefon Numarasi: "; cin >> d.tel_no;
	cout << "Disci Unvanýný: "; cin >> d.unvan;
	yaz.write((char*)&d, sizeof(d));
	yaz.close();
	cout << " \nkayit eklendi " << endl;
	return;
}
void disciAra(){
	
	
}
void disciListele(){
	ifstream oku("disci.dat" , ios::binary|ios::app);
	if (!oku){
		cout << "\n Kayitli Disci Bulunamadý." << endl;
		return;
	}
	oku.seekg(0,ios::end);
	int kayits = oku.tellg()/sizeof(disci);
	cout << "Toplam Disci Kayit Sayisi: " << kayits << endl;
	for(int i = 0; i < kayits; i++){
		oku.seekg(i*sizeof(d));
		oku.read((char*)&d, sizeof(d));
		
		cout << i+1 << ". Kayitli Disci: "<< endl;
		cout << d.unvan << " " << d.ad << endl;
		cout << "Kimlik No: " << d.citizen_id << " Yas: " << d.yas << endl;
		cout << "Telefon Numarasý: " << d.tel_no << endl;
	}
	return;
}
void disciSil(){
	
	
}
//------------------------
