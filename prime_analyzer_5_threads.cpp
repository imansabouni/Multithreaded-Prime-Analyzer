#include <iostream>       // Konsola çıktı vermek için
#include <fstream>        // Dosya işlemleri için
#include <vector>         // Dinamik dizi kullanımı için
#include <cmath>          // Matematiksel işlemler (sqrt gibi)
#include <thread>         // Çoklu iş parçacığı (thread) için
#include <mutex>          // Eşzamanlı erişim kilitleme için
#include <numeric>        // Toplama, ortalama işlemleri için
#include <algorithm>      // min/max gibi algoritmalar için
#include <chrono>         // Zaman ölçme işlemleri için

std::mutex kilit;                         // Ortak verilere erişimde çakışmayı engellemek için kilit
std::vector<int> asal_sayilar;           // Bulunan asal sayılar burada tutulur

// 🔍 Bir sayının asal olup olmadığını kontrol eden fonksiyon
bool asal_mi(int sayi) {
    if (sayi <= 1) return false;         // 1 ve daha küçük sayılar asal değildir
    for (int i = 2; i <= std::sqrt(sayi); ++i)
        if (sayi % i == 0) return false; // Eğer tam bölünüyorsa asal değildir
    return true;                         // Hiç bölünmüyorsa asal sayıdır
}

// 🎯 Belirli aralıktaki verileri işleyen iş parçacığı fonksiyonu
void parcayi_isle(const std::vector<int>& veriler, size_t basla, size_t bitir) {
    std::vector<int> lokal_asallar;     // Bu thread'e özel geçici asal liste
    for (size_t i = basla; i < bitir; ++i) {
        if (asal_mi(veriler[i]))
            lokal_asallar.push_back(veriler[i]); // Asalsa ekle
    }
    
    std::lock_guard<std::mutex> kilitle(kilit); // Eş zamanlı erişimi kilitle
    asal_sayilar.insert(asal_sayilar.end(), lokal_asallar.begin(), lokal_asallar.end()); // Ortak listeye ekle
}

// 🧠 Programın ana fonksiyonu
int main() {
    std::ifstream girdi_dosyasi("matrix.txt");  // Dosyayı aç
    std::vector<int> sayilar;                   // Tüm sayılar burada tutulacak
    int sayi;
    while (girdi_dosyasi >> sayi)
        sayilar.push_back(sayi);                // Dosyadaki sayıları oku

    int is_parcacigi_sayisi = 5;                // Kaç thread kullanılacak

    auto baslangic_zamani = std::chrono::high_resolution_clock::now();  // İşlem süresini ölçmek için başlangıç zamanı

    std::vector<std::thread> parcaciklar;       // Thread’leri saklayan vektör
    size_t parca_boyutu = sayilar.size() / is_parcacigi_sayisi;  // Her thread’in işleyeceği aralık

    // 🔁 Thread’leri başlat
    for (int i = 0; i < is_parcacigi_sayisi; ++i) {
        size_t basla = i * parca_boyutu;
        size_t bitir = (i == is_parcacigi_sayisi - 1) ? sayilar.size() : basla + parca_boyutu;
        parcaciklar.emplace_back(parcayi_isle, std::ref(sayilar), basla, bitir); // Thread’i başlat
    }

    for (auto& p : parcaciklar) p.join();       // Tüm thread’lerin bitmesini bekle

    auto bitis_zamani = std::chrono::high_resolution_clock::now();  // Bitiş zamanı
    std::chrono::duration<double> sure = bitis_zamani - baslangic_zamani; // Süreyi hesapla

    // 📊 Asal sayı bulunduysa istatistikleri yazdır
    if (!asal_sayilar.empty()) {
        int en_buyuk = *std::max_element(asal_sayilar.begin(), asal_sayilar.end());
        int en_kucuk = *std::min_element(asal_sayilar.begin(), asal_sayilar.end());
        double ortalama = std::accumulate(asal_sayilar.begin(), asal_sayilar.end(), 0.0) / asal_sayilar.size();

        double kare_fark_toplam = 0.0;
        for (int a : asal_sayilar)
            kare_fark_toplam += (a - ortalama) * (a - ortalama); // Varyans için farkların karesi toplanır

        double standart_sapma = std::sqrt(kare_fark_toplam / asal_sayilar.size()); // Standart sapma hesaplanır

        // 📋 Sonuçları ekrana yaz
        std::cout << "Asal Sayı Adedi: " << asal_sayilar.size() << "\n";
        std::cout << "Ortalama: " << ortalama << "\n";
        std::cout << "Min: " << en_kucuk << "\n";
        std::cout << "Max: " << en_buyuk << "\n";
        std::cout << "Standart Sapma: " << standart_sapma << "\n";
    } else {
        std::cout << "Asal sayı bulunamadı.\n";
    }

    std::cout << "İşlem Süresi (sn): " << sure.count() << "\n"; // Toplam işlem süresi

    return 0;
}

