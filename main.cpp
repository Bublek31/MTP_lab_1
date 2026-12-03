#include <iostream>

using namespace std;

struct TriMatrix {
    string name;      // название в программе ( к примеру - Матрица 1)
    int kind;         // (0,1,2,3,4):нижняя, верхняя, левая, правая,
    bool isInt;       // true - целые числа, false - действительные
    long long n;      // размер матрицы
    long long size;   // сколько элементов хранится всегда N*(N+1)/2, но чтобы не пересчитывать каждый раз добавил
    double* data;     // упакованная матрица прим [1,2,3] 
};

const int MAX_N = 100000

int main() {

    TriMatrix* lst[100];   // список матриц программы
    int cnt = 0;

    cout << "Hellow world";
    return 0;
}