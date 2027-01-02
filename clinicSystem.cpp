#include <iostream>
#include <stdio.h>
#include <fstream>
#include <conio.h>
#include <cstdlib>
#include <string>
#include <cstring>

using namespace std;

//----------------------------------------------------------Struct'lar

struct hasta{
	char citizen_id[19];	//Bazi Ulkelerde kimlik numarasi 18 kadar olabiliyor
	char ad[80];
	char yas[4];
	char tel_no[22]; //+905XxXXxXxXx | Baska ulke telefonlari ve Ozel hatlar icin 21 e cikardim
	char tedavi[300];
	char randevu_zamani[25]; // Saat, GG/AA/YYYY
	char disci[80];
	char durum[30];
	char hasta_gecmisi[300];
	double ucret;
};
//--------------------------------------------------------------------

struct disci{
	char citizen_id[19]; //Bazi Ulkelerde kimlik numarasi 18 kadar olabiliyor
	char ad[80];
	char yas[4];
	char tel_no[22]; //+905XxXXxXxXx | Baska ulke telefonlari ve Ozel hatlar icin 21 e cikardim
	char unvan[65];
};
//--------------------------------------------------------------------


//----------------------Fonksiyon ve Struct Tanýmlamalarý
void hastaEkle();
void hastaAra();
int hastaListele();
void hastaGuncelle();
void hastaSil();
void disciEkle();
void disciAra();
int disciListele();
int disciIsimListele();
void disciSil();
void digerSecenekler1();
disci d;
hasta h;
//----------------------------------------------------Public variables
bool shutdown = 0; //2. menudan kapatabilmek icin atanmis anahtar

//--------------------------------------------------------------------

int main(){
	int hastalist, discilist;
	while (shutdown == 0){
		
	int islem = 0;
	cout << "|--------DIS KLINIGI HASTA TAKIP SISTEMI--------|" << endl;
	cout << "|                                               |" << endl;
	cout << "|                 1-HASTA EKLE*                 |" << endl;
	cout << "|                 2-HASTA ARA*                  |" << endl;
	cout << "|                 3-HASTALARI LISTELE*          |" << endl;
	cout << "|                 4-HASTA GUNCELLE*             |" << endl;
	cout << "|                 5-HASTA SIL*                  |" << endl;
	cout << "|                                               |" << endl;
	cout << "|--------------PERSONNEL  SISTEMI---------------|" << endl;
	cout << "|                                               |" << endl;
	cout << "|                 6-DISCI EKLE*                 |" << endl;
	cout << "|                 7-DISCI ARA*                  |" << endl;
	cout << "|                 8-DISCI LISTELE*              |" << endl;
	cout << "|                 9-DISCI SIL*                  |" << endl;
	cout << "|                                               |" << endl;	
	cout << "|-----------------------------------------------|" << endl;
	cout << "|                 0-DIGER SECENEKLER*           |" << endl;
	cout << "|-----------------------------------------------|" << endl;
	cin.clear();
	cout << "                  Islem:  ";
	
	//-----Bu kýsým isleme sayý dýsýnda baska birsey giriminde programýn bozulmasýný engeller (eger olmazsa menu sonsuza kadar kendisini acmaya baslar)
	if (!(cin >> islem)){
		if (cin.eof())
		exit(0);
		cin.clear();
		cin.ignore(10,'\n');
		cout << "Hatali Giris.." << endl;
		continue;
		}
	//---------
	
	switch (islem) {
		case 1:
			cout << "Testing 1 \n" << endl;
			hastaEkle();
	break;
		case 2:
			cout << "Testing 2 \n" << endl;
			hastaAra();
	break;
		case 3:
			cout << "Testing 3 \n" << endl;
			hastaListele();
	break;
		case 4:
			cout << "Testing 4 \n" << endl;
			hastaGuncelle();
	break;
		case 5:
			cout << "Testing 5 \n" << endl;
			hastaSil();
	break;
		case 6:
			cout << "Testing 6 \n" << endl;
			disciEkle();
	break;
		case 7:
			cout << "Testing 7 \n" << endl;
			disciAra();
	break;
		case 8:
			cout << "Testing 8 \n" << endl;
			disciListele();
	break;
		case 9:
			cout << "Testing 9 \n" << endl;
			disciSil();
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
	cout << "Sistem Kapatiliyor... X_X";
	return 0;
}
//--------------------------------------------------------------------


//---------------Hastafonksiyonlar
void hastaEkle() {
	
	ofstream yaz("hasta.dat",ios::binary | ios::app);
	cin.ignore(10,'\n');
	cout << "Hasta Vatandaslik Numarasi: "; cin.getline(h.citizen_id,sizeof(h.citizen_id));
	cout << "Hasta Adini gir: "; cin.getline(h.ad,sizeof(h.ad));
	cout << "Hasta Yasini gir: "; cin.getline(h.yas,sizeof(h.yas));
	cout << "Hasta Telefon Numarasi gir(Ornek: +905xxXxxXxXx): "; cin.getline(h.tel_no,sizeof(h.tel_no));
	cout << "Hasta Tedavi Islemini gir: "; cin.getline(h.tedavi,sizeof(h.tedavi));
	cout << "Hasta Randevu Zamani (ss:dd | GG/AA/YYYY) gir: "; cin.getline(h.randevu_zamani,sizeof(h.randevu_zamani));
	
	//------Hastaya Disci Atama
	cout << "Hasta icin secilebilcek Disciler: " << endl;
	bool gate = 1;
	int available = disciIsimListele();
	if (available == 0){
		gate = 0;
		cout << "!!Hicbir Kayitli Disci Bulunamadi!! \n 1: Devam Edin \n 0: Ekleme Islemini Durdur" << endl;
		cin >> gate;
		if (gate == 0)
			return;
		}
	else
	cout << "Disci Adi Gir (Unvansiz): "; cin.getline(h.disci,sizeof(h.disci));
	//------
	
	cout << "Tedavi Durumunu(Onaylandi / Onay Bekliyor / Iptal Edildi) Gir: "; cin.getline(h.durum,sizeof(h.durum));
	cout << "Hasta Gecmisi Sirali Sekilde(Hastaliklar/Ameliyatlar/Ilaclar/Alerjiler sýrasýyla) Girin: "; cin.getline(h.hasta_gecmisi,sizeof(h.hasta_gecmisi));
	cout << "Tedavi Ucreti(Sayý sonuna Doviz turunu girin): "; cin >> h.ucret;
	yaz.write((char*)&h, sizeof(h));
	yaz.close();
	cout << " \nkayit eklendi" << endl;
	
}
//--------------------------------------------------------------------

void hastaAra(){
	cin.ignore(10, '\n');
	ifstream oku("hasta.dat",ios::binary);
	if (!oku){
		cout << "Kayitli Hasta Bulunamadi." << endl;
		return;
	}
	char ara[80];
	cout << "Aranacak Hastanin Kimlik Numarasi Ya da Ismi: "; cin.getline(ara,sizeof(ara));
	
	int found = 0;
	while (oku.read((char*)&h,sizeof(h))){
		if (strcmp(h.citizen_id, ara) == 0 || strcmp(h.ad, ara) == 0){
			found++;
			cout << "\nHasta vatandaslik Numarasi: " << h.citizen_id << endl;
			cout << "Hasta Adi: "  << h.ad << endl;
			cout << "Hasta Yasi: " << h.yas << endl;
			cout << "Hasta Tlefon Numarasi: " << h.tel_no << endl;
			cout << "Hasta Tedvi Islemi : " << h.tedavi << endl;
			cout << "Hasta Randevu Zamani: " << h.randevu_zamani << endl;
			cout << "Sorumlu Disci: " << h.disci << endl;
			cout << "Tedavi Durumu: " << h.durum << endl;
			cout << "Hasta Gecmisi: " << h.hasta_gecmisi << endl;
			cout << "Tedavi Ucreti: " << h.ucret << endl;
		}
		if (found == 0)
		cout << "Eslesen herhangi bir hasta yok" << endl;
	}
	return;
}
//--------------------------------------------------------------------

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
//--------------------------------------------------------------------


void hastaGuncelle() {

    cin.ignore(1000, '\n');

    fstream dosya("hasta.dat", ios::binary | ios::in | ios::out);

    if (!dosya) {
        cout << "Hasta dosyasi bulunamadi!" << endl;
        return;
    }

    char ara[19];

    cout << "Guncellenecek Olan Hastanin Kimlik Numarasini Giriniz: ";
    cin.getline(ara, sizeof(ara));

    bool found = false;

    streampos konum;

    while (true) {

        konum = dosya.tellg();

        if (!dosya.read((char*)&h, sizeof(h)))
            break;

        if (strcmp(h.citizen_id, ara) == 0) {

            found = true;

            cout << "\n-------------HASTA BULUNDU-------------" << endl;

            int initiate = 1;
            bool iptal = false;

            while (initiate == 1) {

                cout << "\n----DEGISTIRILECEK BILGI KOLONUNU SECIN----"
                     << endl;

                cout << "1 | Vatandaslik Numarasi: " << h.citizen_id << endl;
                cout << "2 | Hasta Adi: " << h.ad << endl;
                cout << "3 | Hasta Yasi: " << h.yas << endl;
                cout << "4 | Telefon Numarasi: " << h.tel_no << endl;
                cout << "5 | Tedavi Islemi: " << h.tedavi << endl;
                cout << "6 | Randevu Zamani: " << h.randevu_zamani << endl;
                cout << "7 | Sorumlu Disci: " << h.disci << endl;
                cout << "8 | Tedavi Durumu: " << h.durum << endl;
                cout << "9 | Hasta Gecmisi: " << h.hasta_gecmisi << endl;
                cout << "0 | Tedavi Ucreti: " << h.ucret << endl;

                cout << "S | Degisiklikleri Kaydet ve Cik" << endl;
                cout << "X | IPTAL" << endl;

                char secenek;

                cout << "\nSeciminiz: ";
                cin >> secenek;
                cin.ignore(1000, '\n');

                switch (secenek) {

                    case '1': {
                        cout << "Yeni Hasta Kimlik Numarasi: ";
                        cin.getline(h.citizen_id, sizeof(h.citizen_id));
                        break;
                    }

                    case '2': {
                        cout << "Yeni Hasta Adi: ";
                        cin.getline(h.ad, sizeof(h.ad));
                        break;
                    }

                    case '3': {
                        cout << "Yeni Hasta Yasi: ";
                        cin.getline(h.yas, sizeof(h.yas));
                        break;
                    }

                    case '4': {
                        cout << "Yeni Hasta Telefon Numarasi (Ornek: +905xxXxxXxXx): ";
                        cin.getline(h.tel_no, sizeof(h.tel_no));
                        break;
                    }

                    case '5': {
                        cout << "Yeni Hasta Tedavi Islemi: ";
                        cin.getline(h.tedavi, sizeof(h.tedavi));
                        break;
                    }

                    case '6': {
                        cout << "Yeni Hasta Randevu Zamani(ss:dd | GG/AA/YYYY): ";
                        cin.getline(h.randevu_zamani, sizeof(h.randevu_zamani));
                        break;
                    }

                    case '7': {
						bool gate = 1;
						int available = disciIsimListele();
						if (available == 0){
							gate = 0;
							cout << "!!Hicbir Kayitli Disci Bulunamadi!! \n 1: Devam Edin \n 0: Ekleme Islemini Durdur" << endl;
							cin >> gate;
							if (gate == 0)
								return;
							}
						else
						cout << "Disci Adi Gir (Unvan Girmeyin): "; cin.getline(h.disci,sizeof(h.disci));
                        break;
                    }

                    case '8': {
                        cout << "Yeni Tedavi Durumu: ";
                        cin.getline(h.durum, sizeof(h.durum));
                        break;
                    }

                    case '9': {
                        cout << "Yeni Hasta Gecmisi (Hastaliklar/Ameliyatlar/Ilaclar/Alerjiler sýrasýyla): ";
                        cin.getline(h.hasta_gecmisi, sizeof(h.hasta_gecmisi));
                        break;
                    }

                    case '0': {
                        cout << "Yeni Hasta Tedavi Ucreti: ";
                        cin >> h.ucret;
                        cin.ignore(1000, '\n');
                        break;
                    }

                    case 'S':
                    case 's': {
                        initiate = 0;
                        break;
                    }

                    case 'X':
                    case 'x': {
                        initiate = 0;
                        iptal = true;
                        break;
                    }

                    default: {
                        cout << "Hatali Giris.." << endl;
                        break;
                    }
                }
            }

            if (!iptal) {

                dosya.seekp(konum);

                dosya.write((char*)&h, sizeof(h));

                cout << "\nHasta Basariyla Guncellendi!" << endl;
            }
            else {
                cout << "\nGuncelleme Iptal Edildi." << endl;
            }

            break;
        }
    }

    if (!found)
        cout << "\nHasta Bulunamadi..." << endl;

    dosya.close();
}

//--------------------------------------------------------------------

void hastaSil(){
	cin.ignore(10, '\n');

    ifstream oku("hasta.dat", ios::binary);
    if (!oku) {
        cout << "Hasta dosyasi bulunamadi!" << endl;
        return;
    }

    char ara[19];
    cout << "Silinecek Hastanin Kimlik Numarasini Giriniz: ";
    cin.getline(ara, sizeof(ara));

    ofstream yaz("temp.dat", ios::binary);
    if (!yaz) {
        cout << "Gecici dosya olusturulamadi!" << endl;
        oku.close();
        return;
    }

    int found = 0;
    while (oku.read((char*)&h, sizeof(h))) {
        if (strcmp(h.citizen_id, ara) == 0) {
            found++;
        }
        else {
            yaz.write((char*)&h, sizeof(h));
        }
    }
    oku.close();
    yaz.close();

    if (found == 0) {
        cout << "Eslesen herhangi bir hasta bulunamadi." << endl;
        remove("temp.dat");
        return;
    }
    cout << "\n" << found << " adet hasta kaydi bulundu." << endl;

    char cevap;
    cout << "Bu hastalari silmek istediginize emin misiniz? (E/H): ";
    cin >> cevap;

    if (cevap != 'E' && cevap != 'e') {
        cout << "Silme islemi iptal edildi." << endl;
        remove("temp.dat");
        return;
    }

    if (remove("hasta.dat") == 0) {

        if (rename("temp.dat", "hasta.dat") == 0) {
            cout << "Hasta kaydi basariyla silindi!" << endl;
        }
        else {
            cout << "Gecici dosya yeniden adlandirilamadi!" << endl;
            cout << "Verilerinizi temp.dat dosyasinda bulabilirsiniz." << endl;
        }
    }
    else {
        cout << "Hasta dosyasi silinemedi!" << endl;
        remove("temp.dat");
    }

	
}
//--------------------------------------------------------------------


//---------------Discifonsiyonlar
void disciEkle(){
	cin.ignore(10,'\n');
	ofstream yaz("disci.dat", ios::binary | ios::app);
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
//--------------------------------------------------------------------

void disciAra(){
	cin.ignore(100, '\n');
		ifstream oku("disci.dat",ios::binary);
	if (!oku){
		cout << "Kayitli Disci Bulunamadi." << endl;
		return;
	}
	char ara[80];
	cout << "Aranacak Discinin Kimlik Numarasi Ya da Ismi: "; cin.getline(ara,sizeof(ara));
	
	int found = 0;
	while (oku.read((char*)&d,sizeof(d))){
		if (strcmp(d.citizen_id,ara) == 0 || strcmp(d.ad, ara) == 0){
			found++;
			cout << "\nDisci vatandaslik Numarasi: " << d.citizen_id << endl;
			cout << "Disci Unvani ve Adi: " << d.unvan << " | " << d.ad << endl;
			cout << "Disci Yasý: " << d.yas << endl;
			cout << "Disci Telefon Numarasi: " << d.tel_no << endl;
		}
		if (found == 0)
		cout << "Eslesen herhangi bir Disci yok" << endl;
	}
	return;
	
}
//---------------------------------------------------------------------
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
		cout << d.unvan << " | " << d.ad << endl;
		cout << "Kimlik No: " << d.citizen_id << " Yas: " << d.yas << endl;
		cout << "Telefon Numarasý: " << d.tel_no << endl;
	}
	return kayits;
}

int disciIsimListele(){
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
		cout << d.unvan << " | " << d.ad << '\n' << endl;
	}
	return kayits;
}
//--------------------------------------------------------------------

void disciSil(){
	cin.ignore(10, '\n');

    ifstream oku("disci.dat", ios::binary);
    if (!oku) {
        cout << "Disci dosyasi bulunamadi!" << endl;
        return;
    }

    char ara[19];
    cout << "Silinecek Discinin Kimlik Numarasini Giriniz: ";
    cin.getline(ara, sizeof(ara));

    ofstream yaz("temp.dat", ios::binary);
    if (!yaz) {
        cout << "Gecici dosya olusturulamadi!" << endl;
        oku.close();
        return;
    }

    int found = 0;
    while (oku.read((char*)&d, sizeof(d))) {

        if (strcmp(d.citizen_id, ara) == 0) {
            found++;
        }
        else {
            yaz.write((char*)&d, sizeof(d));
        }
    }
    oku.close();
    yaz.close();

    if (found == 0) {
        cout << "Eslesen herhangi bir disci bulunamadi." << endl;
        remove("temp.dat");
        return;
    }
    cout << "\n" << found << " adet disci kaydi bulundu." << endl;

    char cevap;
    cout << "Bu discileri silmek istediginize emin misiniz? (E/H): ";
    cin >> cevap;

    if (cevap != 'E' && cevap != 'e') {
        cout << "Silme islemi iptal edildi." << endl;
        remove("temp.dat");
        return;
    }

    if (remove("disci.dat") == 0) {
        if (rename("temp.dat", "disci.dat") == 0) {
            cout << "Disci kaydi basariyla silindi!" << endl;
        }
        else {
            cout << "Gecici dosya yeniden adlandirilamadi!" << endl;
            cout << "Verilerinizi temp.dat dosyasinda bulabilirsiniz." << endl;
        }
    }
    else {
        cout << "Disci dosyasi silinemedi!" << endl;
        remove("temp.dat");
    }

	
}
//--------------------------------------------------------------------


//---------------------------------- 2. Menu Fonksiyonu
void digerSecenekler1(){
		int islem = 0;	
		cout << "\n\n" <<
		        "|--------------DATA BASE ISLEMLERI--------------|" << endl;
		cout << "|                                               |" << endl;
		cout << "|         1-HASTA DOSYALARINI KONTROL ET*       |" << endl;
		cout << "|         2-DISCI DOSYALARINI KONTORL ET*       |" << endl;
		cout << "|                                               |" << endl;
		cout << "|             3-HASTA DOSYALARINI SIL*          |" << endl;
		cout << "|             4-DISCI DOSYALARINI SIL*          |" << endl;
		cout << "|                                               |" << endl;
		cout << "|----------------DIGER SECEKENKLER--------------|" << endl;
		cout << "|                                               |" << endl;
		cout << "|                5-SISTEMI KAPAT*               |" << endl;
		cout << "|                   6-GERI DON*                 |" << endl;
		cout << "|                                               |" << endl;
		cout << "|-----------------------------------------------|" << endl;

	
	cout << "                  Islem:  ";
	
	//-----Bu kýsým isleme sayý dýsýnda baska birsey giriminde programýn bozulmasýný engeller (eger olmazsa menu sonsuza kadar kendisini acmaya baslar)
	if (!(cin >> islem)){
	if (cin.eof())
	exit(0);
	cin.clear();
	cin.ignore(10,'\n');
	cout << "Hatali Giris.." << endl;
	}
	//------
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
