#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <thread>
#include <mutex>
#include <numeric>
#include <algorithm>
#include <chrono>

std::mutex mtx;
std::vector<int> asal_sayilar;

bool asal_mi(int sayi) {
    if (sayi <= 1) return false;
    int sinir = static_cast<int>(std::sqrt(sayi));
    for (int i = 2; i <= sinir; ++i)
        if (sayi % i == 0)
            return false;
    return true;
}

void parcayi_isle(const std::vector<int>& veriler, size_t baslangic, size_t bitis) {
    std::vector<int> yerel_asallar;
    for (size_t i = baslangic; i < bitis; ++i) {
        if (asal_mi(veriler[i]))
            yerel_asallar.push_back(veriler[i]);
    }
    std::lock_guard<std::mutex> kilit(mtx);
    asal_sayilar.insert(asal_sayilar.end(), yerel_asallar.begin(), yerel_asallar.end());
}

int main() {
    std::ifstream giris("matrix.txt");
    if (!giris) {
        std::cerr << "matrix.txt dosyası açılamadı.\n";
        return 1;
    }

    std::vector<int> sayilar;
    int sayi;
    while (giris >> sayi)
        sayilar.push_back(sayi);
    giris.close();

    // Sınırlandırma burada olmalı
    if (sayilar.size() > 50000)
        sayilar.resize(50000);

    const int thread_sayisi = 8;
    std::vector<std::thread> threadler;
    size_t parca_boyutu = sayilar.size() / thread_sayisi;

    auto baslangic = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < thread_sayisi; ++i) {
        size_t bas = i * parca_boyutu;
        size_t bit = (i == thread_sayisi - 1) ? sayilar.size() : (i + 1) * parca_boyutu;
        threadler.emplace_back(parcayi_isle, std::cref(sayilar), bas, bit);
    }

    for (auto& t : threadler) t.join();

    auto bitis = std::chrono::high_resolution_clock::now();
    double sure = std::chrono::duration<double>(bitis - baslangic).count();

    if (!asal_sayilar.empty()) {
        int min = *std::min_element(asal_sayilar.begin(), asal_sayilar.end());
        int max = *std::max_element(asal_sayilar.begin(), asal_sayilar.end());
        double ort = std::accumulate(asal_sayilar.begin(), asal_sayilar.end(), 0.0) / asal_sayilar.size();

        double kare_fark = 0.0;
        for (int a : asal_sayilar)
            kare_fark += (a - ort) * (a - ort);
        double sapma = std::sqrt(kare_fark / asal_sayilar.size());

        std::cout << "Asal Sayı Adedi: " << asal_sayilar.size() << "\n";
        std::cout << "Ortalama: " << ort << "\n";
        std::cout << "Min: " << min << "\n";
        std::cout << "Max: " << max << "\n";
        std::cout << "Standart Sapma: " << sapma << "\n";

        std::ofstream cikis("asal_sayilar.txt");
        for (int a : asal_sayilar)
            cikis << a << "\n";
    } else {
        std::cout << "Asal sayı bulunamadı.\n";
    }

    std::cout << "İşlem Süresi (sn): " << sure << "\n";
    return 0;
}

