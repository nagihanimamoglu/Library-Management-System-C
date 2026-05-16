/*@proje1
 *@bir kitapevindeki kategorileri ve bu kategorilere ait kitapları yönetmek
 *@proje ödevi
 *@09.12.25 - 21.12.25
 *@nagihan imamoğlu */

#include "proje1.h"
#include <stdio.h>
#include <stdlib.h>

//başlangıç verilerini oluşturma 
//fonksiyonları test etme

int main(){

    Kategori *kategoriDizisi = NULL;
    int kategoriSayisi = 0;

    DosyadanDiziyeAktar(&kategoriDizisi, &kategoriSayisi);

    if(kategoriSayisi == 0){//eğer dosya içeriği boşsa veriler diziye eklenecek koşulu

        Kategori k1 = kategoriOlustur("roman", 123);
        Kategori k2 = kategoriOlustur("hikaye", 234);
        Kategori k3 = kategoriOlustur("bilim_kurgu", 345);

        kategoriDizisi = (Kategori*)malloc(3 * sizeof(Kategori));

        kategoriDizisi[0] = k1;
        kategoriDizisi[1] = k2;
        kategoriDizisi[2] = k3;

        kategoriSayisi = 3;

        Kitap ki1 = kitapOlustur("iki_sehrin_hikayesi", "charles_dickens", 123, 118.40, 1859);
        Kitap ki2 = kitapOlustur("anna_karenina", "tolstoy", 123, 228.22, 1878);
        Kitap ki3 = kitapOlustur("nisanli", "anton_cehov", 234, 68.00, 1903);
        Kitap ki4 = kitapOlustur("cesur_yeni_dunya", "aldous_huxley", 345, 132.03, 1932);
        Kitap ki5 = kitapOlustur("memleket_hikayeleri", "refik_halit_karay", 234, 135.00, 1919);
        Kitap ki6 = kitapOlustur("fahrenheit", "ray_bradbury", 345, 284.49, 1953);

        kitapEkle(kategoriDizisi, &kategoriSayisi, ki1);
        kitapEkle(kategoriDizisi, &kategoriSayisi, ki2);
        kitapEkle(kategoriDizisi, &kategoriSayisi, ki3);
        kitapEkle(kategoriDizisi, &kategoriSayisi, ki4);
        kitapEkle(kategoriDizisi, &kategoriSayisi, ki5);
        kitapEkle(kategoriDizisi, &kategoriSayisi, ki6);
    }

    printf("\n--------KITAP BILGILERI--------\n");

    //bir kitabın özelliklerini yazdırıyorduk fonksiyonda 
    //burada for döngüsüyle hepsini yazdırıyoruz
    for(size_t i = 0; i < kategoriSayisi; i++){
        for(size_t j = 0; j < kategoriDizisi[i].kitapSayisi; j++){
            KitapBilgileriniYazdir(&kategoriDizisi[i].kategoriKitaplar[j]);
        }
    }

    printf("\n-------KATEGORI BILGILERI-------\n");

    //kategorilerin adı, kodu ve sahip olduğu kitap bilgileri yazdırılır
    for(size_t i = 0; i < kategoriSayisi; i++){
        KategoriBilgileriniYazdir(&kategoriDizisi[i]);
    }
    
    //tüm bilgileri yazdırır
    TumKategorileriYazdir(kategoriDizisi, kategoriSayisi);

    printf("\n------------FIYAT ORTALAMALARI------------\n");

    //ortalamaları fonksiyon içeriğinde hesaplıyoruz burada da sırasıyla yazdırıyoruz
    for(size_t i = 0; i < kategoriSayisi; i++){
        float ort = FiyatOrtalamasiHesapla(&kategoriDizisi[i]);
        printf("Kategori: %s\n Ortalama fiyat: %.2f TL\n", kategoriDizisi[i].kategoriAdi, ort);
    }

    printf("\n-----ORTALAMA FIYAT USTUNDEKI KITAPLAR-----\n");

    //tüm kategorilerin ortalama üstü fiyata sahip kitapları yazdırılır
    for(size_t i = 0; i < kategoriSayisi; i++){
        printf("Kategori: %s\n", kategoriDizisi[i].kategoriAdi);      
        OrtalamaUstuKitaplariListele(&kategoriDizisi[i]);
        printf("\n");
    }

    //her kategorinin en pahalı kitaplarını yazdırır
    EnPahaliKitaplariYazdir(kategoriDizisi, kategoriSayisi);

    //basım yılı verilen yıldan küçük olan kitapların fiyatı güncellenir
    EskiKitapFiyatGuncelle(kategoriDizisi, kategoriSayisi, 1900, 300.00);

    //dizi içerisindeki veriler dosyaya yazılır
    DiziyiDosyayaYaz(kategoriDizisi, kategoriSayisi);
      
    //oluşturulan bellekleri free etmek için çağırılır
    BellekIadesi(kategoriDizisi, kategoriSayisi);
    
    return 0;
}
