#include <iostream>

using namespace std;

// Освобождает память, занятую данными матрицы, и сбрасывает её размеры.
void freeMatrix(Matrix& m) {
    delete[] m.data;
    m.data = nullptr;
    m.rows = 0;
    m.cols = 0;
}

// Складывает две матрицы поэлементно и возвращает результат в новой матрице.
Matrix addMatrices(const Matrix& a, const Matrix& b) {
    if (!checkSame(a, b)) {
        throw invalid_argument("addMatrices: матрицы разного размера");
    }
    Matrix result = CreateMatrix(a.rows, a.cols);
    for (size_t i = 0; i < a.rows * a.cols; ++i) {
        result.data[i] = a.data[i] + b.data[i];
    }
    return result;
}

Matrix inverseMatrix(const Matrix& m) {
    if (m.rows != m.cols) {
        throw invalid_argument("inverseMatrix: матрица не квадратная");
    }
    const size_t n = m.rows;
    Matrix inv = CreateMatrix(n, n);

    // Расширенная матрица [A | E] в виде вектора строк.
    vector<vector<double>> a(n, vector<double>(2 * n, 0.0));
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < n; ++j) a[i][j] = m.data[i * n + j];
        a[i][n + i] = 1.0;
    }

    for (size_t col = 0; col < n; ++col) {
        // Выбор главного элемента: строка с максимальным модулем в столбце.
        size_t pivot = col;
        for (size_t r = col + 1; r < n; ++r)
            if (fabs(a[r][col]) > fabs(a[pivot][col])) pivot = r;

        if (fabs(a[pivot][col]) < 1e-12) {
            freeMatrix(inv);
            throw runtime_error("inverseMatrix: матрица вырожденная");
        }
        swap(a[pivot], a[col]);

        // Нормируем строку и обнуляем остальные элементы столбца.
        const double diag = a[col][col];
        for (double& x : a[col]) x /= diag;
        for (size_t r = 0; r < n; ++r) {
            if (r == col) continue;
            const double factor = a[r][col];
            for (size_t k = 0; k < 2 * n; ++k)
                a[r][k] -= factor * a[col][k];
        }
    }

    // Правая половина расширенной матрицы — это обратная матрица.
    for (size_t i = 0; i < n; ++i)
        for (size_t j = 0; j < n; ++j)
            inv.data[i * n + j] = a[i][n + j];

    return inv;
}


int main() {
    cout << "Hellow world";
    return 0;
}
// Отсутствие комментариев -0,5