#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <chrono> // Süre ölçümü için

// Rekürsif asal sayı kontrolü
__attribute__((noinline)) // zorla inline olmasın
bool asal_mi_rekursif(int sayi, int bolen = 2) {
    if (sayi <= 1) return false;
    if (bolen > std::sqrt(sayi)) return true;
    if (sayi % bolen == 0) return false;
    return asal_mi_rekursif(sayi, bolen + 1);
}


int main() {
    std::ifstream dosya("matrix.txt");
    std::vector<int> sayilar;
    int sayi;
    int sayac = 0;

    // Sadece ilk sayıyı oku
    while (dosya >> sayi && sayac < 900000) {
        sayilar.push_back(sayi);
        sayac++;
    }

    std::vector<int> asal_sayilar;

    // Süre ölçümünü başlat
    auto baslangic = std::chrono::high_resolution_clock::now();

    // Asalları kontrol et
    for (int s : sayilar) {
        if (asal_mi_rekursif(s))
            asal_sayilar.push_back(s);
    }

    // Süre ölçümünü bitir
    auto bitis = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> sure = bitis - baslangic;

    // Sonuçları yazdır
    std::cout << "Asal Sayı Adedi: " << asal_sayilar.size() << "\n";
    std::cout << "İşlem Süresi (sn): " << sure.count() << "\n";

    return 0;
}

