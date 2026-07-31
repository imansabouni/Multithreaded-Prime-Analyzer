#include <iostream>
#include <fstream>
#include <random>

int main() {
    std::ofstream outfile("matrix.txt");
    if (!outfile) {
        std::cerr << "Dosya oluşturulamadı!\n";
        return 1;
    }

    // 🎯 Ayarlanabilir matris boyutu
    const int ROWS = 5000;     // Satır sayısı
    const int COLS = 5000;    // Sütun sayısı (her satırda kaç sayı olacak)

    const int MIN = 10000000;      // Minimum sayı değeri
    const int MAX = 999999999;     // Maksimum sayı değeri

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(MIN, MAX);

    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            outfile << dis(gen);
            if (j != COLS - 1) outfile << " ";
        }
        outfile << "\n";  // Satır bitti
    }

    std::cout << ROWS * COLS << " sayıdan oluşan matris oluşturuldu.\n";
    return 0;
}

