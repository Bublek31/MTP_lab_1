#include <iostream>

using namespace std;

//максимально возможная размерность
const int MAX_N = 100000

//ошибки
const string MSG_MEMORY = "Ошибка: недостаточно оперативной памяти для матрицы такого размера";
const string MSG_OVERFLOW = "Ошибка: переполнение, результат слишком велик для целых чисел";
const string MSG_SINGULAR = "Ошибка: определитель равен нулю, обратная матрица не существует";

// Вид матрицы
const int KIND_LOWER = 0;  // нижнетреугольная: ненулевые при j <= i
const int KIND_UPPER = 1;  // верхнетреугольная: ненулевые при j >= i
const int KIND_LEFT = 2;   // левотреугольная: ненулевые при i + j <= N-1 (нули справа от побочной диагонали)
const int KIND_RIGHT = 3;  // правотреугольная: ненулевые при i + j >= N-1 (нули слева от побочной диагонали)

struct TriMatrix {
    string name;      // название в программе ( к примеру - Матрица 1)
    int kind;         // (0,1,2,3,4):нижняя, верхняя, левая, правая,
    bool isInt;       // true - целые числа, false - действительные
    long long n;      // размер матрицы
    long long size;   // сколько элементов хранится всегда N*(N+1)/2, но чтобы не пересчитывать каждый раз добавил
    double* data;     // упакованная матрица прим [1,2,3] 
};

//проверяет одинаковые ли матрицы а и б
static void checkSame(TriMatrix& a, TriMatrix& b) {
    if (a.n != b.n) throw string("Ошибка: матрицы должны быть одного размера");
    if (a.kind != b.kind) throw string("Ошибка: матрицы должны быть одного вида (треугольности)");
}

//освобождает результат и бросает ошибку
static void fail(TriMatrix& r, const char* msg) {
    freeMatrix(r);
    throw string(msg);
}

//убирает пробелы по краям
string trimStr(const string& s) {
    size_t a = 0, b = s.size();
    while (a < b && isspace((unsigned char)s[a])) a++;
    while (b > a && isspace((unsigned char)s[b - 1])) b--;
    return s.substr(a, b - a);
}

//принимает на вход kind(тип матрицы но в виде числа), возвращает строку с названием типа этой матрицы
string kindName(int kind) {
    if (kind == KIND_LOWER) return "Нижнетреугольная";
    if (kind == KIND_UPPER) return "Верхнетреугольная";
    if (kind == KIND_LEFT) return "Левотреугольная";
    return "Правотреугольная";
}

//Возвращает тип значений в матрицы, принимает параметр ИсИнт
string typeName(bool isInt) {
    if (IsInt) return "целые";
    return "действительные";
}

//проверка является ли путь папкой а не файлом
bool isDirectory(const string& path) { 
    string p = path;
    if (p.size() == 2 && p[1] == ':') p += "/"; //диск "C:" преобразует путь в для винды "C:/" 
    struct stat st;//создаем системную структуру стат для считывания
    if (stat(p.c_str(), &st) != 0) return false; // заполнение структуры st информацией о файле - 0 значит не получилось
    return (st.st_mode & S_IFDIR) != 0; // проверяет бит условия является ли папкой и возвращает результат
}
//указатель на начало строки
double* rowPtr(TriMatrix& m, long long i) { 
    return m.data + rowOffset(m, i);
}
//принимает матрицу и номер строки, возвращает с какого индекса начинается строка i
long long rowOffset(TriMatrix& m, long long i) {
    if (m.kind == KIND_LOWER || m.kind == KIND_RIGHT) return i * (i + 1) / 2;
    return i * m.n - (i > 0 ? i * (i - 1) / 2 : 0); //верхняя и левая
}
//принимает матрицу и номер строки, возвращает количество элементов в строке i
long long rowLen(TriMatrix& m, long long i) {
    if (m.kind == KIND_LOWER || m.kind == KIND_RIGHT) return i + 1;
    return m.n - i;
}
//принимает матрицу и номер строки, возвращает то в каком столбце находится первый хранимый элемент строки i
long long colStart(TriMatrix& m, long long i) {
    if (m.kind == KIND_LOWER) return 0;
    if (m.kind == KIND_UPPER) return i;
    if (m.kind == KIND_LEFT) return 0;
    return m.n - 1 - i; //правая
}

//




long long freeMemoryBytes() { //сколько оперативной памяти свободно (0 - не удалось узнать)
#ifdef _WIN32
    MEMORYSTATUSEX st;
    st.dwLength = sizeof(st);
    if (GlobalMemoryStatusEx(&st)) return (long long)st.ullAvailPhys;
    return 0;
#else
    ifstream f("/proc/meminfo");
    string line;
    while (getline(f, line)) {
        long long kb;
        if (sscanf(line.c_str(), "MemAvailable: %lld kB", &kb) == 1) return kb * 1024;
    }
    return 0;
#endif
}

//функция создающая и возвращающая нулевую матрицу в упакованном виде(элементы нули)
TriMatrix createMatrix(long long n, int kind, bool isInt) {

    if (n <= 0) throw string("Ошибка: размер должен быть больше нуля");
    if (n > MAX_N) throw string("Ошибка: размер превышает максимально допустимый (100000)");

    TriMatrix m; // создаем пустую матрицу
    m.name = "";
    m.kind = kind;
    m.isInt = isInt;
    m.n = n;
    m.size = n * (n + 1) / 2; //размер
    m.data = nullptr;

    long long bytes = m.size * (long long)sizeof(double);
    long long avail = freeMemoryBytes();

    //без файла подкачки система при нехватке памяти убивает процесс, поэтому проверяем заранее (не больше 70% свободной)
    if (avail != 0 && bytes > avail / 10 * 7) throw string("Ошибка: недостаточно оперативной памяти для матрицы такого размера"); // чтобы линукс не убила процесс, мягкая проверка на доступность ОЗУ

    if ((unsigned long long)m.size > size_t(-1)) / sizeof(double)) throw string("Ошибка: недостаточно оперативной памяти для матрицы такого размера"); // проверка на то вле
    try {
        m.data = new double[(size_t)m.size](); //все элементы = 0
    }
    catch (bad_alloc&) {
        throw string(MSG_MEMORY);
    }
    return m;
}

int main() {

    srand((unsigned)time(0)) //инициализация рандома

        TriMatrix* lst[100];   // список матриц программы
    int cnt = 0;

    cout << "Hellow world";
    return 0;
}