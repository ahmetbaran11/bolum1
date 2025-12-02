#include <iostream>
#include <vector>
#include <random>
#include <chrono>

using namespace std;

vector<long long> kareselKismiToplam(const vector<int>& A) {
    int n = A.size();
    vector<long long> S(n, 0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= i; ++j) {
            S[i] += A[j];
        }
    }
    return S;
}


vector<long long> dogrusalKismiToplam(const vector<int>& A) {
    int n = A.size();
    vector<long long> S(n, 0);
    if (n > 0) {
        S[0] = A[0];
    }
    for (int i = 1; i < n; ++i) {
        S[i] = S[i-1] + A[i];
    }
    return S;
}

vector<int> rastgeleDiziOlustur(int n) {
    vector<int> A(n);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 100); // 1 ile 100 arası rastgele sayılar

    for (int i = 0; i < n; ++i) {
        A[i] = dis(gen);
    }
    return A;
}

int main() {
    vector<int> boyutlar = {1000, 5000, 10000, 50000, 100000};

    cout << "---------------------------------------------------------" << endl;
    cout << "Bolum 1: Kismi Toplamlar Performans Testi" << endl;
    cout << "---------------------------------------------------------" << endl;
    cout << "n Boyutu\t| O(n^2) Cozum (mikrosaniye)\t| O(n) Cozum (mikrosaniye)" << endl;
    cout << "---------------------------------------------------------" << endl;

    for (int n : boyutlar) {

        vector<int> A = rastgeleDiziOlustur(n);

        auto start_karesel = chrono::high_resolution_clock::now();
        vector<long long> S_karesel = kareselKismiToplam(A);
        auto stop_karesel = chrono::high_resolution_clock::now();

        auto duration_karesel = chrono::duration_cast<chrono::microseconds>(stop_karesel - start_karesel);

        auto start_dogrusal = chrono::high_resolution_clock::now();
        vector<long long> S_dogrusal = dogrusalKismiToplam(A);
        auto stop_dogrusal = chrono::high_resolution_clock::now();

        auto duration_dogrusal = chrono::duration_cast<chrono::microseconds>(stop_dogrusal - start_dogrusal);

        cout << n << "\t\t| "
                  << duration_karesel.count() << " \t\t\t\t| "
                  << duration_dogrusal.count() << endl;
    }
    cout << "---------------------------------------------------------" << endl;
    cout << "Not: n=50000 ve 100000 icin O(n^2) cozumun calismasi" << endl;
    cout << "cok uzun surecektir. Bu, odevin amacidir[cite: 30]." << endl;


    return 0;
}