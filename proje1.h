/*@proje1
 *@bir kitapevindeki kategorileri ve bu kategorilere ait kitapları yönetmek
 *@proje ödevi
 *@09.12.25
 *@nagihan imamoğlu */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//fonksiyonların prototipleri bu alanda bulunur

typedef struct {

    char *kitapAdi;
    char *yazar;
    unsigned short int kategoriKodu;
    float fiyat;
    int basimYili;
}Kitap;

typedef struct {

    char *kategoriAdi;
    unsigned short int kategoriKodu;
    Kitap *kategoriKitaplar;
    int kitapSayisi;
    int kapasite;
}Kategori;

Kategori kategoriOlustur(char *ad, unsigned short kod);

Kitap kitapOlustur(char *ad, char *yazar, unsigned short kod, float fiyat, int yil);

void kitapEkle(Kategori *kategoriDizi, int *kategoriSayisi, Kitap yeniKitap);

void KitapBilgileriniYazdir(Kitap *kitap);

void KategoriBilgileriniYazdir(Kategori *kategori);

void TumKategorileriYazdir(Kategori *kategoriDizi, int KategoriSayisi);

float FiyatOrtalamasiHesapla(Kategori *kategori);

void OrtalamaUstuKitaplariListele(Kategori *kategori);

void EnPahaliKitaplariYazdir(Kategori *kategoriDizi, int kategoriSayisi);

void EskiKitapFiyatGuncelle(Kategori *kategoriDizi, int kategoriSayisi, int yil, float yeniFiyat);

void DiziyiDosyayaYaz(Kategori *kategoriDizi, int kategoriSayisi);

void DosyadanDiziyeAktar(Kategori **kategoriDiziPtr, int *kategoriSayisiPtr);

void BellekIadesi(Kategori *, int kategoriSayisi);

