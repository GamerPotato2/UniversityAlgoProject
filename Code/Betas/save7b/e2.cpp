#include <iostream>
#include <stdio.h>
#include <fstream>
#include <conio.h>
#include <cstdlib>
#include <string>
#include <cstring>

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

//------Fonksiyon ve Struct Tanimlamalari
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
	
	//-----Bu kisim isleme sayi disinda baska birsey giriminde programin bozulmasini engeller (eger olmazsa menu sonsuza kadar kendisini acmaya baslar)
	if (!(cin >> islem)){
		if (cin.eof())
		exit(0);
		cin.clear();
		islem = -1;
		cout << "Hatali Giris.." << endl;
		}
	cin.ignore(10000, '\n');
	//---------
	
	switch (islem) {
		case 1:
			cout << "Testing 1 \n" << endl;
			hastaEkle();
	break;
		case 2:
			hastaAra();
	break;
		case 3:
			cout << "Testing 3 \n" << endl;
			hastaListele();
	break;
		case 4:
			hastaGuncelle();
	break;
		case 5:
			cout << "Testing 5 \n" << endl;
	break;
		case 6:
			cout << "Testing 6 \n" << endl;
			disciEkle();
	break;
		case 7:
			disciAra();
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
	if (available == 0){
		cout << "Hicbir Kayitli Disci Bulunamadi... \n 1: Devam Edin \n 0: Ekleme Islemini Durdur" << endl;
		cin >> gate;
		cin.ignore(10000, '\n');
		if (gate == 0)
			return;
		h.disci[0] = '\0';	// disci atanmadi
	}
	else {
		cout << "Disci Adi Gir: "; cin.getline(h.disci,sizeof(h.disci));
	}
	//------
	
	cout << "Tedavi Durumunu(Onaylandi / Onay Bekliyor / Iptal Edildi) Gir: "; cin.getline(h.durum,sizeof(h.durum));
	cout << "Hasta Gecmisi Sirali Sekilde(Hastaliklar/Ameliyatlar/Ilaclar/Alerjiler Girin: "; cin.getline(h.hasta_gecmisi,sizeof(h.hasta_gecmisi));
	cout << "Tedavi Ucreti: ";
	while (!(cin >> h.ucret)){
		if (cin.eof()) exit(0);
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Lutfen sayi girin: ";
	}
	yaz.write((char*)&h, sizeof(h));
	yaz.close();
	cout << " \nkayit eklendi" << endl;
	
}


void hastaAra(){
	ifstream oku("hasta.dat", ios::binary);
	if (!oku){
		cout << "Kayitli Hasta Bulunamadi." << endl;
		return;
	}
	char aranan[80];
	cout << "Aranacak Kimlik Numarasi veya Ad: "; cin.getline(aranan, sizeof(aranan));

	hasta kayit;
	int bulunan = 0;
	while (oku.read((char*)&kayit, sizeof(kayit))){
		if (strcmp(kayit.citizen_id, aranan) == 0 || strcmp(kayit.ad, aranan) == 0){
			bulunan++;
			cout << "\nHasta Vatandaslik Numarasi: " << kayit.citizen_id << endl;
			cout << "Hasta Adi: " << kayit.ad << endl;
			cout << "Hasta Yasi: " << kayit.yas << endl;
			cout << "Hasta Telefon Numarasi: " << kayit.tel_no << endl;
			cout << "Hasta Tedavi Islemi: " << kayit.tedavi << endl;
			cout << "Hasta Randevu Zamani: " << kayit.randevu_zamani << endl;
			cout << "Sorumlu Disci: " << kayit.disci << endl;
			cout << "Tedavi Durumu: " << kayit.durum << endl;
			cout << "Hasta Gecmisi: " << kayit.hasta_gecmisi << endl;
			cout << "Tedavi Ucreti: " << kayit.ucret << endl;
		}
	}
	if (bulunan == 0)
		cout << "Eslesen hasta bulunamadi." << endl;
}


int hastaListele(){
	ifstream oku("hasta.dat" , ios::binary | ios::app);
		if (!oku){
		cout << "\n Kayitli Hasta Bulunamadi. \n" << endl;
		return 0;
	}
	oku.seekg(0,ios::end);
	int kayits = oku.tellg()/sizeof(hasta);
	cout << "Toplam Hasta Kayit Sayisi:" << kayits << endl;
	
	for (int i = 0; i < kayits; i++){
		oku.seekg(i*sizeof(hasta));
		oku.read((char*)&h, sizeof(h));
		
		cout << i+1 << ". Hastanin Bilgileri " << endl;
		 cout << "Hasta Vatandaslik Numarasi: " << h.citizen_id << endl;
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
// Bos Enter basilirsa eski bilgi kalir
void degistir(const char* soru, char* hedef, int boyut){
	char yeni[300];
	cout << soru << " [" << hedef << "]: ";
	cin.getline(yeni, boyut);
	if (cin.fail() && !cin.eof()){	// sigmayan kismi at
		cin.clear();
		cin.ignore(10000, '\n');
	}
	if (yeni[0] != '\0')
		strcpy(hedef, yeni);
}

void hastaGuncelle(){
	fstream dosya("hasta.dat", ios::in | ios::out | ios::binary);
	if (!dosya){
		cout << "Kayitli Hasta Bulunamadi." << endl;
		return;
	}
	char aranan[19];
	cout << "Guncellenecek Hastanin Kimlik Numarasi: "; cin.getline(aranan, sizeof(aranan));

	hasta kayit;
	int sira = 0;
	while (dosya.read((char*)&kayit, sizeof(kayit))){
		if (strcmp(kayit.citizen_id, aranan) == 0){
			cout << "Degistirmek istemedigin bilgide sadece Enter'a bas." << endl;
			degistir("Ad", kayit.ad, sizeof(kayit.ad));
			degistir("Yas", kayit.yas, sizeof(kayit.yas));
			degistir("Telefon Numarasi", kayit.tel_no, sizeof(kayit.tel_no));
			degistir("Tedavi Islemi", kayit.tedavi, sizeof(kayit.tedavi));
			degistir("Randevu Zamani", kayit.randevu_zamani, sizeof(kayit.randevu_zamani));
			degistir("Sorumlu Disci", kayit.disci, sizeof(kayit.disci));
			degistir("Tedavi Durumu", kayit.durum, sizeof(kayit.durum));
			degistir("Hasta Gecmisi", kayit.hasta_gecmisi, sizeof(kayit.hasta_gecmisi));

			char ucret[30] = "";
			cout << "Tedavi Ucreti [" << kayit.ucret << "]: ";
			cin.getline(ucret, sizeof(ucret));
			if (ucret[0] != '\0'){
				char* son;
				double yeniUcret = strtod(ucret, &son);
				if (*son == '\0')
					kayit.ucret = yeniUcret;
				else
					cout << "Gecersiz sayi, ucret degismedi." << endl;
			}

			dosya.seekp(sira * sizeof(kayit));	// ayni kaydin basina don
			dosya.write((char*)&kayit, sizeof(kayit));
			cout << "Kayit guncellendi." << endl;
			return;
		}
		sira++;
	}
	cout << "Eslesen hasta bulunamadi." << endl;
}
void hastaSil(){
	
	
}
//------------------------

//---------------Discifonsiyonlar
void disciEkle(){
	ofstream yaz("disci.dat", ios::binary | ios::app);
	cout << "Disci Vatandaslik Numarasi: "; cin.getline(d.citizen_id,sizeof(d.citizen_id));
	cout << "Disci Adi: "; cin.getline(d.ad,sizeof(d.ad));
	cout << "Disci Yasi: "; cin.getline(d.yas,sizeof(d.yas));
	cout << "Disci Telefon Numarasi: "; cin.getline(d.tel_no,sizeof(d.tel_no));
	cout << "Disci Unvanini: "; cin.getline(d.unvan,sizeof(d.unvan));
	yaz.write((char*)&d, sizeof(d));
	yaz.close();
	cout << " \nkayit eklendi " << endl;
	return;
}
void disciAra(){
	ifstream oku("disci.dat", ios::binary);
	if (!oku){
		cout << "Kayitli Disci Bulunamadi." << endl;
		return;
	}
	char aranan[80];
	cout << "Aranacak Kimlik Numarasi veya Ad: "; cin.getline(aranan, sizeof(aranan));

	disci kayit;
	int bulunan = 0;
	while (oku.read((char*)&kayit, sizeof(kayit))){
		if (strcmp(kayit.citizen_id, aranan) == 0 || strcmp(kayit.ad, aranan) == 0){
			bulunan++;
			cout << "\n" << kayit.unvan << " " << kayit.ad << endl;
			cout << "Kimlik No: " << kayit.citizen_id << " Yas: " << kayit.yas << endl;
			cout << "Telefon Numarasi: " << kayit.tel_no << endl;
		}
	}
	if (bulunan == 0)
		cout << "Eslesen disci bulunamadi." << endl;
}
int disciListele(){
	ifstream oku("disci.dat" , ios::binary|ios::app);
	if (!oku){
		cout << "\n Kayitli Disci Bulunamadi. \n" << endl;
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
		cout << "Telefon Numarasi: " << d.tel_no << endl;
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
	
	//-----Bu kisim isleme sayi disinda baska birsey giriminde programin bozulmasini engeller (eger olmazsa menu sonsuza kadar kendisini acmaya baslar)
	if (!(cin >> islem)){
	if (cin.eof())
	exit(0);
	cin.clear();
	cout << "Hatali Giris.." << endl;
	}
	//------
	cin.ignore(10, '\n');
	switch(islem){
		case 1: {
			ifstream oku("hasta.dat", ios::binary | ios::app);
			if (!oku) {
			cout << "Hasta Dosyalari Bulunamadi" << endl;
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
			cout << "Disci Dosyalari Bulunamadi" << endl;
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
			cout << "Bu Islem Butun !Hasta! Dosyalarini Silecek. Emin misiniz? (E/H): ";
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
			cout << "Bu Islem Butun !Disci! Dosyalarini Silecek. Emin misiniz? (E/H): ";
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
