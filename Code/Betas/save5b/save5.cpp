#include <iostream>
#include <stdio.h>
#include <fstream>
#include <conio.h>
#include <cstdlib>
#include <string>

using namespace std;

struct hasta{
	char citizen_id[19];	//Bazi Ulkelerde kimlik numarasi 18 kadar olabiliyor
	char ad[80];
	char yas[4];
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
int hastaListele();
void hastaGuncelle();
void hastaSil();
void disciEkle();
void disciAra();
int disciListele();
void disciSil();
void digerSecenekler1();
disci d;
hasta h;
//--------------------------------------
bool shutdown = 0;

int main(){
	int hastalist, discilist;
	while (shutdown == 0){
		
	int islem = 0;
	cout << "|--------DIS KLINIGI HASTA TAKIP SISTEMI--------|" << endl;
	cout << "|                                               |" << endl;
	cout << "|                 1-HASTA EKLE*                 |" << endl;
	cout << "|                 2-HASTA ARA                   |" << endl;
	cout << "|                 3-HASTALARI LISTELE*          |" << endl;
	cout << "|                 4-HASTA GUNCELLE              |" << endl;
	cout << "|                 5-HASTA SIL                   |" << endl;
	cout << "|                                               |" << endl;
	cout << "|--------------PERSONNEL  SISTEMI---------------|" << endl;
	cout << "|                                               |" << endl;
	cout << "|                 6-DISCI EKLE*                 |" << endl;
	cout << "|                 7-DISCI ARA                   |" << endl;
	cout << "|                 8-DISCI LISTELE*              |" << endl;
	cout << "|                 9-DISCI SIL                   |" << endl;
	cout << "|                                               |" << endl;	
	cout << "|-----------------------------------------------|" << endl;
	cout << "|                 0-DIGER SECENEKLER            |" << endl;
	cout << "|-----------------------------------------------|" << endl;
	cin.clear();
	cout << "                  Islem:  ";
	
	if (!(cin >> islem)){
		if (cin.eof())
		exit(0);
		cin.clear();
		cout << "Hatali Giris.." << endl;
		}
	
	switch (islem) {
		case 1:
			cout << "Testing 1 \n" << endl;
			hastaEkle();
	break;
		case 2:
			cout << "Testing 2 \n" << endl;
	break;
		case 3:
			cout << "Testing 3 \n" << endl;
			hastaListele();
	break;
		case 4:
			cout << "Testing 4 \n" << endl;
	break;
		case 5:
			cout << "Testing 5 \n" << endl;
	break;
		case 6:
			cout << "Testing 6 \n" << endl;
			disciEkle();
	break;
		case 7:
			cout << "Testing 7 \n" << endl;
	break;
		case 8:
			cout << "Testing 8 \n" << endl;
			disciListele();
	break;
		case 9:
			cout << "Testing 9 \n" << endl;
	break;
		case 0:
			digerSecenekler1();
	break;
		default: {
			cout << "Hata Olustu" << endl;
			break;
		}
	}
	
	
	}
	return 0;
}


//---------------Hastafonksiyonlar
void hastaEkle() {
	
	ofstream yaz("hasta.dat",ios::binary | ios::app);
	cin.ignore(10,'\n');
	cout << "Hasta Vatandaslik Numarasi: "; cin.getline(h.citizen_id,sizeof(h.citizen_id));
	cout << "Hasta Adini gir: "; cin.getline(h.ad,sizeof(h.ad));
	cout << "Hasta Yasini gir: "; cin.getline(h.yas,sizeof(h.yas));
	cout << "Hasta Telefon Numarasi gir: "; cin.getline(h.tel_no,sizeof(h.tel_no));
	cout << "Hasta Tedavi Islemini gir: "; cin.getline(h.tedavi,sizeof(h.tedavi));
	cout << "Hasta Randevu Zamani (ss:dd | GG/AA/YYYY) gir: "; cin.getline(h.randevu_zamani,sizeof(h.randevu_zamani));
	
	//------Hastaya Disci Atama
	cout << "Hasta icin secilebilcek Disciler: " << endl;
	bool gate = 1;
	int available = disciListele();
	if (available == 0)
		gate = 0;
		cout << "Hicbir Kayitli Disci Bulunamadi... \n 1: Devam Edin \n 0: Ekleme Islemini Durdur" << endl;
		cin >> gate;
		if (gate == 0)
			return;
	else
	cout << "Disci Adi Gir: "; cin.getline(h.disci,sizeof(h.disci));
	//------
	
	cout << "Tedavi Durumunu(Onaylandi / Onay Bekliyor / Iptal Edildi) Gir: "; cin.getline(h.durum,sizeof(h.durum));
	cout << "Hasta Gecmisi Sirali Sekilde(Hastaliklar/Ameliyatlar/Ilaclar/Alerjiler Girin: "; cin.getline(h.hasta_gecmisi,sizeof(h.hasta_gecmisi));
	cout << "Tedavi Ucreti: "; cin >> h.ucret;
	yaz.write((char*)&h, sizeof(h));
	yaz.close();
	cout << " \nkayit eklendi" << endl;
	
}


void hastaAra(){
	
	
}


int hastaListele(){
	ifstream oku("hasta.dat" , ios::binary | ios::app);
		if (!oku){
		cout << "\n Kayitli Hasta Bulunamadý. \n" << endl;
		return 0;
	}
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
	return kayits;
}
void hastaGuncelle(){
	
	
}
void hastaSil(){
	
	
}
//------------------------

//---------------Discifonsiyonlar
void disciEkle(){
	cin.ignore(10,'\n');
	ofstream yaz("disci.da", ios::binary | ios::app);
	cout << "Disci Vatandaslik Numarasi: "; cin.getline(d.citizen_id,sizeof(d.citizen_id));
	cout << "Disci Adi: "; cin.getline(d.ad,sizeof(d.ad));
	cout << "Disci Yasi: "; cin.getline(d.yas,sizeof(d.yas));
	cout << "Disci Telefon Numarasi: "; cin.getline(d.tel_no,sizeof(d.tel_no));
	cout << "Disci Unvanýný: "; cin.getline(d.unvan,sizeof(d.unvan));
	yaz.write((char*)&d, sizeof(d));
	yaz.close();
	cout << " \nkayit eklendi " << endl;
	return;
}
void disciAra(){
	
	
}
int disciListele(){
	ifstream oku("disci.dat" , ios::binary|ios::app);
	if (!oku){
		cout << "\n Kayitli Disci Bulunamadý. \n" << endl;
		return 0;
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
	return kayits;
}
void disciSil(){
	
	
}

void digerSecenekler1(){
		int islem = 0;	
		cout << "\n\n|----------------DATA BASE ISLEMLERI------------|" << endl;
		cout << "|                                               |" << endl;
		cout << "|           1-HASTA DOSYALARINI KONTROL ET      |" << endl;
		cout << "|           2-DISCI DOSYALARINI KONTORL ET      |" << endl;
		cout << "|                                               |" << endl;
		cout << "|              3-HASTA DOSYALARINI SIL          |" << endl;
		cout << "|              4-DISCI DOSYALARINI SIL          |" << endl;
		cout << "|                                               |" << endl;
		cout << "|----------------DIGER SECEKENKLER--------------|" << endl;
		cout << "|                                               |" << endl;
		cout << "|                 5-SISTEMI KAPAT               |" << endl;
		cout << "|                  6-GERI DON                   |" << endl;
		cout << "|                                               |" << endl;
		cout << "|-----------------------------------------------|" << endl;

	
	cout << "                  Islem:  ";
	
		if (!(cin >> islem)){
		if (cin.eof())
		exit(0);
		cin.clear();
		cout << "Hatali Giris.." << endl;
		}
	cin.ignore(10, '\n');
	switch(islem){
		case 1: {
			ifstream oku("hasta.dat", ios::binary | ios::app);
			if (!oku) {
			cout << "Hasta Dosyalarý Bulunamadý" << endl;
			return;
			}
			oku.seekg(0, ios::end);
			long boyut = oku.tellg();
			oku.close();
			cout << "hasta.dat :" << boyut << " byte" << endl;
	break;
	}
		case 2: {
			ifstream oku("disci.dat", ios::binary | ios::app);
			if (!oku) {
			cout << "Disci Dosyalarý Bulunamadý" << endl;
			return;
			}
			oku.seekg(0, ios::end);
			long boyut = oku.tellg();
			oku.close();
			cout << "disci.dat :" << boyut << " byte" << endl;
	break;
	}
		case 3: {
			char cevap;
			cout << "Bu Islem Butun !Hasta! Dosyalarýný Silecek. Emin misiniz? (E/H): ";
			cin >> cevap;
			if (cevap != 'E' && cevap != 'e'){
				cout << "Iptal Ediliyor" << endl;
				return;
			}
			if(remove("hasta.dat")==0)
				cout << "hasta.dat silindi." << endl;
			else 
				cout << "hasta.dat silinemedi (hata olustu)" << endl;
			break;
		}
		case 4: {
			char cevap;
			cout << "Bu Islem Butun !Disci! Dosyalarýný Silecek. Emin misiniz? (E/H): ";
			cin >> cevap;
			if (cevap != 'E' && cevap != 'e'){
				cout << "Iptal Ediliyor" << endl;
				return;
			}
			if(remove("disci.dat")==0)
				cout << "disci.dat silindi." << endl;
			else 
				cout << "disci.dat silinemedi (hata olustu)" << endl;
			break;
		}
		case 5:{
			shutdown = 1;
			break;
		}
		case 6: {
			break;
		}
		default: {
			break;
		}
	return;
	}
}
//------------------------
