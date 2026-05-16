/*@proje1
 *@bir kitapevindeki kategorileri ve bu kategorilere ait kitapları yönetmek
 *@proje ödevi
 *@09.12.25 - 21.12.25
 *@nagihan imamoğlu */

#include "proje1.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Kategori kategoriOlustur(char *ad, unsigned short kod){

    //verilen parametreler üzerinden kategori oluşturulur
    Kategori k1;
    k1.kategoriAdi = (char*)malloc(30 * sizeof(char));
    if(k1.kategoriAdi == NULL){//kontroller
        printf("Bellek ayrilamadi!");
        exit(1);
    }else{
        strcpy(k1.kategoriAdi, ad);
    }
    k1.kategoriKodu = kod;

    k1.kitapSayisi = 0;
    k1.kapasite = 2;
    k1.kategoriKitaplar = (Kitap*)malloc(k1.kapasite * sizeof(Kitap));
    if(k1.kategoriKitaplar == NULL){//kontroller
        printf("Bellek ayrilamadi!");
        exit(1);
    }

    return k1;
}

Kitap kitapOlustur(char *ad, char *yazar, unsigned short kod, float fiyat, int yil){

    //verilen parametreler üzerinden kitap oluşturulur
    Kitap k2;
    k2.kitapAdi = (char*)malloc(50 * sizeof(char));
    if(k2.kitapAdi == NULL){//kontroller
        printf("Bellek ayrilamadi!");
        exit(1);
    }else{
        strcpy(k2.kitapAdi, ad);
    }
    k2.yazar = (char*)malloc(40 * sizeof(char));
    if(k2.yazar == NULL){//kontroller
        printf("Bellek ayrilamadi!");
        exit(1);
    }else{
        strcpy(k2.yazar, yazar);
    }
    k2.kategoriKodu = kod;
    k2.fiyat = fiyat;
    k2.basimYili = yil;

    return k2;
}

void kitapEkle(Kategori *kategoriDizi, int *kategoriSayisi, Kitap yeniKitap){

   for(size_t i = 0; i < *kategoriSayisi; i++){

    //parametre olarak gelen kitabın kodununun hangi kategoriyle eşleştiğine bakılır
    if(yeniKitap.kategoriKodu == kategoriDizi[i].kategoriKodu){

        if(kategoriDizi[i].kitapSayisi < kategoriDizi[i].kapasite){
            int index = kategoriDizi[i].kitapSayisi;
            kategoriDizi[i].kategoriKitaplar[index] = yeniKitap;
        }else if(kategoriDizi[i].kitapSayisi >= kategoriDizi[i].kapasite){//eğer kapasite doluysa 2 katına çıkarılır
            int yeni_kapasite = 2 * kategoriDizi[i].kapasite;
            kategoriDizi[i].kategoriKitaplar = (Kitap*)realloc(kategoriDizi[i].kategoriKitaplar,yeni_kapasite * sizeof(Kitap));
              if(kategoriDizi[i].kategoriKitaplar == NULL){
              printf("Bellek ayrilamadi!");
              exit(1);
              }else{
                kategoriDizi[i].kapasite = yeni_kapasite;
                int index = kategoriDizi[i].kitapSayisi;
                kategoriDizi[i].kategoriKitaplar[index] = yeniKitap;//yeni kitabı eklemiş olduk
              }
        }
        kategoriDizi[i].kitapSayisi++;
        return;   
    }     
  }
}

void KitapBilgileriniYazdir(Kitap *kitap){

    //verilen parametrenin bilgilerini yazar

    printf("Kitap Adi: %s\n",kitap[0].kitapAdi);
    printf("Kitabin Yazari: %s\n", kitap[0].yazar);
    printf("Kitabin Kodu: %hu\n", kitap[0].kategoriKodu);
    printf("Kitabin Fiyati: %.2f TL\n", kitap[0].fiyat);
    printf("Kitabin Basim Yili: %d\n", kitap[0].basimYili);
    printf("\n");
}

void KategoriBilgileriniYazdir(Kategori *kategori){

    //verilen parametrenin bilgilerini yazar

    printf("Kategorinin Adi: %s\n", kategori[0].kategoriAdi);
    printf("Kategorinin Kodu: %hu\n", kategori[0].kategoriKodu);
    printf("Kategorinin Kitap Sayisi: %d\n", kategori[0].kitapSayisi);
    printf("\n");
}

void TumKategorileriYazdir(Kategori *kategoriDizi, int KategoriSayisi){

    printf("--------TUM KATEGORILER---------\n");

    for(size_t i = 0; i < KategoriSayisi; i++){
         
        //tüm kategorilerin bilgilerini for döngüsü sayesinde yazar
        printf("----------KATEGORI %zu----------\n", i + 1);
        KategoriBilgileriniYazdir(&kategoriDizi[i]);
        printf("\n");

        if(kategoriDizi[i].kitapSayisi == 0){
            printf("Bu kategoride kitap yok!\n");
        }else{
            for(size_t j = 0; j < kategoriDizi[i].kitapSayisi; j++){
                printf("- %s\n", kategoriDizi[i].kategoriKitaplar[j].kitapAdi);
                //burada kategorinin mevcut kitaplarının adlarını yazdırıyoruz
            }
        }
        printf("\n");
    }
}

float FiyatOrtalamasiHesapla(Kategori *kategori){

    float toplam = 0.0;

    //ortalama yazmamızın koşulu içerisinde kitap bulunması eğer yoksa zaten 0.0
    if(kategori[0].kitapSayisi == 0){
        printf("Ortalama hesaplanamaz. Kategoride kitap yok!");
        return 0.0;
    }
    
        for(size_t i = 0; i < kategori[0].kitapSayisi; i++){
            toplam += kategori[0].kategoriKitaplar[i].fiyat;            
        }

        return toplam/kategori[0].kitapSayisi; //gelen parametredeki kategorinin ortalamasını döndürür      
}

void OrtalamaUstuKitaplariListele(Kategori *kategori){

    float toplam = 0.0;

    if(kategori[0].kitapSayisi == 0){
        printf("Ortalama hesaplanamaz. Kategoride kitap yok!");
        return;
    }
       
        for(size_t i = 0; i < kategori[0].kitapSayisi; i++){        
            toplam += kategori[0].kategoriKitaplar[i].fiyat;                        
        }

        float ortalama;
        ortalama = toplam/kategori[0].kitapSayisi; 
        
        //ortalama üstünde kitap varsa yazdıracağız yoksa belirteceğiz
        int ort_ust_k_bulundu = 0;
        for(size_t i = 0; i < kategori[0].kitapSayisi; i++){
            if(kategori[0].kategoriKitaplar[i].fiyat > ortalama){
                printf("-%s\n", kategori[0].kategoriKitaplar[i].kitapAdi);
                ort_ust_k_bulundu = 1;
            }
        }
        if(ort_ust_k_bulundu == 0){
            printf("-Ortalama ustu kitap yok!\n");
        }
}

void EnPahaliKitaplariYazdir(Kategori *kategoriDizi, int kategoriSayisi){

    printf("----------EN PAHALI KITAPLAR----------\n\n");

    for(size_t i = 0; i < kategoriSayisi; i++){

        printf("Kategori: %s\n", kategoriDizi[i].kategoriAdi);

        if(kategoriDizi[i].kitapSayisi == 0){
        printf("Kategoride kitap yok!");
        continue;
        }

        //henüz en pahalı kitabı bilmediğimiz için tek tek kontrol yapıyoruz 
        //ilk olarak dizinin ilk elemanının değerini alıyoruz
        int en_pahali_kitap_indeks = 0;
        float en_pahali_kitap = kategoriDizi[i].kategoriKitaplar[0].fiyat;

        for(size_t j = 0; j < kategoriDizi[i].kitapSayisi; j++){
            
            if(kategoriDizi[i].kategoriKitaplar[j].fiyat > en_pahali_kitap){
                en_pahali_kitap = kategoriDizi[i].kategoriKitaplar[j].fiyat;
                en_pahali_kitap_indeks = j;
            }            
        }

        printf("En pahali kitap: %s %.2fTL", kategoriDizi[i].kategoriKitaplar[en_pahali_kitap_indeks].kitapAdi, en_pahali_kitap);
        printf("\n");
    }
    printf("\n");
}

void EskiKitapFiyatGuncelle(Kategori *kategoriDizi, int kategoriSayisi, int yil, float yeniFiyat){

    printf("------KITAPLARIN YENI FIYATLARI------\n\n");

    for(size_t i = 0; i < kategoriSayisi; i++){

        if(kategoriDizi[i].kitapSayisi == 0){        
        continue;
        }

        for(size_t j = 0; j < kategoriDizi[i].kitapSayisi; j++){
            
            //basım yılı verdiğimiz yıldan daha küçükse fiyatı güncelliyourz 
            if(kategoriDizi[i].kategoriKitaplar[j].basimYili < yil){

                kategoriDizi[i].kategoriKitaplar[j].fiyat = yeniFiyat;   
                printf("- %s %.2fTL\n", kategoriDizi[i].kategoriKitaplar[j].kitapAdi, yeniFiyat);             
            }               
        }       
    }   
}

void DiziyiDosyayaYaz(Kategori *kategoriDizi, int kategoriSayisi){

    FILE * dosya1 = fopen("kategoriler.txt","w");

    if (!dosya1){//kontroller
        printf("Kategoriler dosyasi acilamadi!");
        return;
    }

    for(size_t i = 0; i < kategoriSayisi; i++){

        //kategorinin adı ve kodu bilgilerini dosyaya yazıyoruz
        fprintf(dosya1,"%s %hu\n",kategoriDizi[i].kategoriAdi, kategoriDizi[i].kategoriKodu);
    }
    fclose(dosya1);//ve dosyamızı kapatıyoruz

    FILE * dosya2 = fopen("kitaplar.txt","w");

    if (!dosya2){//kontroller
        printf("Kitaplar dosyasi acilamadi!");
        return;
    }

    for(size_t i = 0; i < kategoriSayisi; i++){

        for(size_t j = 0; j < kategoriDizi[i].kitapSayisi; j++){

            //kitaplarımızın sırasıyla bilgilerini dosyaya yazıyoruz
            fprintf(dosya2,"%s %s %hu %.2f %d\n",
                    kategoriDizi[i].kategoriKitaplar[j].kitapAdi,
                    kategoriDizi[i].kategoriKitaplar[j].yazar,
                    kategoriDizi[i].kategoriKitaplar[j].kategoriKodu,
                    kategoriDizi[i].kategoriKitaplar[j].fiyat,
                    kategoriDizi[i].kategoriKitaplar[j].basimYili);                
        }
    }
    fclose(dosya2);//ve dosyamızı kapatıyoruz
}

void DosyadanDiziyeAktar(Kategori **kategoriDiziPtr, int *kategoriSayisiPtr){

    FILE * dosya1 = fopen("kategoriler.txt","r");

    if (!dosya1){//kontroller
        printf("Kategoriler dosyasi acilamadi!");
        return;
    }else{
        char ad[30];
        unsigned short kod;

    //koşul sağlanmalı, 2 tane verimiz var ve onları okumalı
    while(fscanf(dosya1, "%s %hu", ad, &kod) == 2){

        Kategori yeniKategori = kategoriOlustur(ad, kod);

        //dosyadan okuduğumuz her veride dizinin boyutunu arttırıyoruz
        *kategoriDiziPtr = (Kategori*)realloc(*kategoriDiziPtr, (*kategoriSayisiPtr + 1) * sizeof(Kategori));

        (*kategoriDiziPtr)[*kategoriSayisiPtr] = yeniKategori;

        (*kategoriSayisiPtr)++;

    }   
    }
    
    fclose(dosya1);//ve dosyamızı kapatıyoruz

    FILE * dosya2 = fopen("kitaplar.txt","r");

    if (!dosya2){//kontroller
        printf("Kitaplar dosyasi acilamadi!");
        return;
    }else{
        char ad[50];
        char yazar[40];
        unsigned short kod;
        float fiyat;
        int basimyili;

    //koşul sağlanmalı, 5 tane verimiz var ve onları okumalı
    while(fscanf(dosya2, "%s %s %hu %f %d", ad, yazar, &kod, &fiyat, &basimyili) == 5){

        //dosyadan okunan verilerle kitabımızı oluşturuyoruz
        Kitap yeniKitap = kitapOlustur(ad, yazar, kod, fiyat, basimyili);

        kitapEkle(*kategoriDiziPtr, kategoriSayisiPtr, yeniKitap);
    }       
    }

    fclose(dosya2);    
}

void BellekIadesi(Kategori *kategoriDizisi, int kategoriSayisi){

    //verilen sırayla bellek iadesi yapıyoruz
    for(size_t i = 0; i < kategoriSayisi; i++){
        for(size_t j = 0; j < kategoriDizisi[i].kitapSayisi; j++){
            //her kategorinin içindeki kitap ve yazar alanlarını serbest bırakıyoruz
            free(kategoriDizisi[i].kategoriKitaplar[j].kitapAdi);
            free(kategoriDizisi[i].kategoriKitaplar[j].yazar);
        }
        free(kategoriDizisi[i].kategoriKitaplar);
        free(kategoriDizisi[i].kategoriAdi);
    }
    free(kategoriDizisi);
}

