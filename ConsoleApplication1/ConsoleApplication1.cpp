#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <cstdint>

using namespace std;

struct Ogrenci
{
    int32_t id;
    char ad[30];
    char soyad[30];
    float vize;
    float final;
};

const char DOSYA_ADI[] = "veriler.ogr";

void menuGoster();
void ogrenciEkle();
void ogrenciListele();
void ogrenciAra();
void ogrenciSil();
void ogrenciGuncelle();
void metinAl(const char* mesaj, char* hedef, int boyut);

bool headerKontrolEt(ifstream& dosya);
void headerYaz(ofstream& dosya);
bool ogrenciOku(ifstream& dosya, Ogrenci& ogr);
void ogrenciYaz(ofstream& dosya, const Ogrenci& ogr);
void ogrenciYazdir(const Ogrenci& ogr);

int main()
{
    int secim = 0;

    do
    {
        menuGoster();
        cout << "Seciminiz: ";
        cin >> secim;

        while (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Gecersiz giris. Tekrar deneyin: ";
            cin >> secim;
        }

        cin.ignore(1000, '\n');

        switch (secim)
        {
        case 1:
            ogrenciEkle();
            break;
        case 2:
            ogrenciListele();
            break;
        case 3:
            ogrenciAra();
            break;
        case 4:
            ogrenciSil();
            break;
        case 5:
            ogrenciGuncelle();
            break;
        case 6:
            cout << "Programdan cikiliyor...\n";
            break;
        default:
            cout << "Gecersiz secim yaptiniz.\n";
        }

        cout << "\n";
    } while (secim != 6);

    return 0;
}

void menuGoster()
{
    cout << "==============================\n";
    cout << "   OGRENCI DOSYA SISTEMI\n";
    cout << "==============================\n";
    cout << "1- Ogrenci Ekle\n";
    cout << "2- Ogrencileri Listele\n";
    cout << "3- Ogrenci Ara\n";
    cout << "4- Ogrenci Sil\n";
    cout << "5- Ogrenci Guncelle\n";
    cout << "6- Cikis\n";
    cout << "==============================\n";
}

void metinAl(const char* mesaj, char* hedef, int boyut)
{
    cout << mesaj;
    cin.getline(hedef, boyut);

    while (strlen(hedef) == 0)
    {
        cout << "Bos birakilamaz. Tekrar giriniz: ";
        cin.getline(hedef, boyut);
    }
}

void ogrenciEkle()
{
    Ogrenci ogr;

    cout << "\n--- Ogrenci Ekle ---\n";

    cout << "ID: ";
    cin >> ogr.id;
    while (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Gecersiz ID. Tekrar girin: ";
        cin >> ogr.id;
    }
    cin.ignore(1000, '\n');

    metinAl("Ad: ", ogr.ad, 30);
    metinAl("Soyad: ", ogr.soyad, 30);

    cout << "Vize Notu: ";
    cin >> ogr.vize;
    while (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Gecersiz vize notu. Tekrar girin: ";
        cin >> ogr.vize;
    }

    cout << "Final Notu: ";
    cin >> ogr.final;
    while (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Gecersiz final notu. Tekrar girin: ";
        cin >> ogr.final;
    }

    ifstream kontrol(DOSYA_ADI, ios::binary);

    bool yeniDosya = !kontrol.good();
    kontrol.close();

    ofstream dosya(DOSYA_ADI, ios::binary | ios::app);

    if (!dosya)
    {
        cout << "Dosya acilamadi.\n";
        return;
    }

    if (yeniDosya)
    {
        headerYaz(dosya);
    }

    ogrenciYaz(dosya, ogr);

    if (!dosya)
    {
        cout << "Dosyaya yazma hatasi olustu.\n";
        dosya.close();
        return;
    }

    dosya.close();
    cout << "Ogrenci basariyla kaydedildi.\n";
}

void ogrenciListele()
{
    ifstream dosya(DOSYA_ADI, ios::binary);

    if (!dosya)
    {
        cout << "\nKayit dosyasi bulunamadi veya henuz olusturulmadi.\n";
        return;
    }

    char header[4];
    dosya.read(header, 4);

    if (strncmp(header, "OGR1", 4) != 0)
    {
        cout << "Gecersiz dosya formati!\n";
        dosya.close();
        return;
    }

    Ogrenci ogr;
    bool kayitVar = false;

    cout << "\n--- Kayitli Ogrenciler ---\n";
    cout << left
        << setw(8) << "ID"
        << setw(20) << "Ad"
        << setw(20) << "Soyad"
        << setw(12) << "Vize"
        << setw(12) << "Final" << "\n";

    cout << "------------------------------------------------------------\n";

    while (true)
    {
        if (!dosya.read(reinterpret_cast<char*>(&ogr.id), sizeof(ogr.id)))
            break;

        dosya.read(ogr.ad, 30);
        dosya.read(ogr.soyad, 30);
        dosya.read(reinterpret_cast<char*>(&ogr.vize), sizeof(ogr.vize));
        dosya.read(reinterpret_cast<char*>(&ogr.final), sizeof(ogr.final));

        ogrenciYazdir(ogr);

        kayitVar = true;
    }

    dosya.close();

    if (!kayitVar)
    {
        cout << "Kayit bulunamadi.\n";
    }
}

void ogrenciAra()
{
    int arananID;
    cout << "Aranacak ogrenci ID: ";
    cin >> arananID;

    ifstream dosya(DOSYA_ADI, ios::binary);

    if (!dosya)
    {
        cout << "Dosya bulunamadı.\n";
        return;
    }

    if (!headerKontrolEt(dosya))
    {
        cout << "Gecersiz dosya formatı.\n";
        dosya.close();
        return;
    }

    Ogrenci ogr;
    bool bulundu = false;

    while (ogrenciOku(dosya, ogr))
    {
        if (ogr.id == arananID)
        {
            cout << "\nOgrenci bulundu:\n";
            cout << left
                << setw(8) << "ID"
                << setw(20) << "Ad"
                << setw(20) << "Soyad"
                << setw(12) << "Vize"
                << setw(12) << "Final" << "\n";

            cout << "------------------------------------------------------------\n";
            ogrenciYazdir(ogr);

            bulundu = true;
            break;
        }
    }

    dosya.close();

    if (!bulundu)
    {
        cout << "Bu ID ye sahip bir ogrenci bulunamadı.\n";
    }
}

void ogrenciSil()
{
    int silinecekID;
    cout << "Silinecek öğrenci ID ";
    cin >> silinecekID;

    ifstream eskiDosya(DOSYA_ADI, ios::binary);

    if (!eskiDosya)
    {
        cout << "Dosya bulunamadı.\n";
        return;
    }

    if (!headerKontrolEt(eskiDosya))
    {
        cout << "Gecersiz dosya formatı.\n";
        eskiDosya.close();
        return;
    }

    ofstream yeniDosya("geçici.ogr", ios::binary);

    if (!yeniDosya)
    {
        cout << "Gecici dosya oluşturulamadı.\n";
        eskiDosya.close();
        return;
    }

    headerYaz(yeniDosya);

    Ogrenci ogr;
    bool silindi = false;

    while (ogrenciOku(eskiDosya, ogr))
    {
        if (ogr.id == silinecekID)
        {
            silindi = true;
            continue;
        }

        ogrenciYaz(yeniDosya, ogr);
    }

    eskiDosya.close();
    yeniDosya.close();

    remove(DOSYA_ADI);
    rename("geçici.ogr", DOSYA_ADI);

    if (silindi)
    {
        cout << "Ogrenci başarıyla silindi.\n";
    }
    else
    {
        cout << "Bu ID ye sahip bir ogrenci bulunamadı.\n";
    }
}

void ogrenciGuncelle()
{
    int guncellenecekID;
    cout << "Guncellencek ogrenci ID: ";
    cin >> guncellenecekID;
    cin.ignore(1000, '\n');

    ifstream eskiDosya(DOSYA_ADI, ios::binary);

    if (!eskiDosya)
    {
        cout << "Dosya bulunamadı";
        return;
    }

    if (!headerKontrolEt(eskiDosya))
    {
        cout << "Gecersiz dosya formatı.\n";
        eskiDosya.close();
        return;
    }
    ofstream yeniDosya("geçici.ogr", ios::binary);

    if (!yeniDosya)
    {
        cout << "Gecici dosya olusturulamadı.\n";
        eskiDosya.close();
        return;
    }

    headerYaz(yeniDosya);

    Ogrenci ogr;
    bool guncellendi = false;

    while (ogrenciOku(eskiDosya, ogr))
    {
        if (ogr.id == guncellenecekID)
        {
            cout << "\nMevcut ogrenci bilgisi:\n";
            ogrenciYazdir(ogr);

            cout << "\nYeni bilgileri giriniz.\n";

            cout << "Yeni ID: ";
            cin >> ogr.id;
            cin.ignore(1000, '\n');

            metinAl("Yeni Ad: ", ogr.ad, 30);
            metinAl("Yeni Soyad: ", ogr.soyad, 30);

            cout << "Yeni Vize Notu: ";
            cin >> ogr.vize;

            cout << "Yeni Final Notu: ";
            cin >> ogr.final;

            guncellendi = true;
        }

        ogrenciYaz(yeniDosya, ogr);
    }

    eskiDosya.close();
    yeniDosya.close();

    remove(DOSYA_ADI);
    rename("geçici.ogr", DOSYA_ADI);

    if (guncellendi)
    {
        cout << "Ogrenci başarıyla güncellendi.\n";
    }
    else
    {
        cout << "Bu ID ye ait ogrenci bulunamadı.\n";
    }
}

void headerYaz(ofstream& dosya) 
{
    char header[4] = { 'O','G','R','1' };
    dosya.write(header, 4);
}

bool headerKontrolEt(ifstream& dosya)
{
    char header[4];

    if (!dosya.read(header, 4))
        return false;

    return strncmp(header, "OGR1", 4) == 0;
}

bool ogrenciOku(ifstream& dosya, Ogrenci& ogr)
{
    if (!dosya.read(reinterpret_cast<char*>(&ogr.id), sizeof(ogr.id)))
        return false;

    dosya.read(ogr.ad, 30);
    dosya.read(ogr.soyad, 30);
    dosya.read(reinterpret_cast<char*>(&ogr.vize), sizeof(ogr.vize));
    dosya.read(reinterpret_cast<char*>(&ogr.final), sizeof(ogr.final));

    return true;
}

void ogrenciYaz(ofstream& dosya, const Ogrenci& ogr)
{
    dosya.write(reinterpret_cast<const char*>(&ogr.id), sizeof(ogr.id));
    dosya.write(ogr.ad, 30);
    dosya.write(ogr.soyad, 30);
    dosya.write(reinterpret_cast<const char*>(&ogr.vize), sizeof(ogr.vize));
    dosya.write(reinterpret_cast<const char*>(&ogr.final), sizeof(ogr.final));
}

void ogrenciYazdir(const Ogrenci& ogr)
{
    cout << left
        << setw(8) << ogr.id
        << setw(20) << ogr.ad
        << setw(20) << ogr.soyad
        << setw(12) << ogr.vize
        << setw(12) << ogr.final << "\n";
}