#include <iostream>
#include <iomanip>      // Для setw, setprecision, fixed
#include <cstdlib>      // Для rand(), srand()
#include <ctime>        // Для time()
#include <cmath>        // Для abs() (працює з double)
#include <algorithm>    // Для std::min, std::max, std::sort
#include <vector>       // Для зручності сортування
#include <functional>   // Для std::greater (сортування за спаданням)

using namespace std;

// === Допоміжні функції ===

/**
 * @brief Генерує випадкове дійсне число у діапазоні [min, max].
 */
double getRandomDouble(double min, double max) {
    double r = (double)rand() / (double)RAND_MAX; // 0.0 ... 1.0
    return min + r * (max - min);
}

/**
 * @brief Перевіряє, чи є ціла частина числа непарною.
 */
bool isOdd(double val) {
    // (int)-3.7 -> -3. -3 % 2 -> -1 (не 0), отже непарне.
    return static_cast<int>(val) % 2 != 0;
}

// === Основні функції (Ітераційні) ===

/**
 * @brief Заповнює динамічний масив випадковими числами.
 */
void fillArrayIterative(double* arr, int n, double min, double max) {
    for (int i = 0; i < n; ++i) {
        arr[i] = getRandomDouble(min, max);
    }
}

/**
 * @brief Виводить масив на екран.
 */
void printArrayIterative(const double* arr, int n) {
    for (int i = 0; i < n; ++i) {
        cout << fixed << setprecision(2) << setw(8) << arr[i];
    }
    cout << endl;
}

/**
 * @brief 1.1. Обчислює суму додатних елементів.
 */
double sumPositiveIterative(const double* arr, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; ++i) {
        if (arr[i] > 0) {
            sum += arr[i];
        }
    }
    return sum;
}

/**
 * @brief 1.2. Знаходить індекс максимального за модулем елемента.
 */
int findIdxMaxModIterative(const double* arr, int n) {
    if (n <= 0) return -1; // Порожній масив

    double maxMod = abs(arr[0]);
    int maxIdx = 0;
    for (int i = 1; i < n; ++i) {
        if (abs(arr[i]) > maxMod) {
            maxMod = abs(arr[i]);
            maxIdx = i;
        }
    }
    return maxIdx;
}

/**
 * @brief 1.2. Знаходить індекс мінімального за модулем елемента.
 */
int findIdxMinModIterative(const double* arr, int n) {
    if (n <= 0) return -1; // Порожній масив

    double minMod = abs(arr[0]);
    int minIdx = 0;
    for (int i = 1; i < n; ++i) {
        if (abs(arr[i]) < minMod) {
            minMod = abs(arr[i]);
            minIdx = i;
        }
    }
    return minIdx;
}

/**
 * @brief 1.2. Обчислює добуток елементів між idx1 та idx2.
 */
double productBetweenIterative(const double* arr, int n, int idx1, int idx2) {
    // Визначаємо межі. +1, щоб не включати сам індекс
    int start = min(idx1, idx2) + 1;
    int end = max(idx1, idx2);

    double product = 1.0;

    // Якщо елементи поруч, "між" ними нічого немає, цикл не виконається
    for (int i = start; i < end; ++i) {
        product *= arr[i];
    }
    return product;
}

/**
 * @brief 2. Впорядковує непарні елементи за спаданням на їх місцях.
 */
void sortOddDescendingIterative(double* arr, int n) {
    vector<double> oddValues;
    vector<int> oddIndices;

    // 1. Збираємо непарні елементи та їх індекси
    for (int i = 0; i < n; ++i) {
        if (isOdd(arr[i])) {
            oddValues.push_back(arr[i]);
            oddIndices.push_back(i);
        }
    }

    // Якщо непарних немає, виходимо
    if (oddValues.empty()) {
        return;
    }

    // 2. Сортуємо зібрані значення за спаданням
    sort(oddValues.begin(), oddValues.end(), std::greater<double>());

    // 3. Повертаємо посортовані значення на їхні старі місця
    for (size_t i = 0; i < oddValues.size(); ++i) {
        int originalIndex = oddIndices[i];
        arr[originalIndex] = oddValues[i];
    }
}

// === Головна функція ===

int main() {
    setlocale(LC_ALL, "Ukrainian");
    srand(static_cast<unsigned int>(time(NULL)));

    int n;
    cout << "Введіть кількість елементів (n): ";
    cin >> n;

    if (n <= 0) {
        cout << "Розмір має бути додатним." << endl;
        return 1;
    }

    // Створюємо динамічний масив
    double* arr = new double[n];

    cout << "--- Спосіб 1: Ітераційний ---" << endl;

    // 1. Сформувати масив
    fillArrayIterative(arr, n, -20.0, 20.0);

    // 2. Вивести його на екран
    cout << "Початковий масив:" << endl;
    printArrayIterative(arr, n);

    // 3. Виконати обчислення (Завдання 1)

    // 1.1. Сума додатних
    double sumPos = sumPositiveIterative(arr, n);

    // 1.2. Добуток між...
    int idxMaxMod = findIdxMaxModIterative(arr, n);
    int idxMinMod = findIdxMinModIterative(arr, n);
    double product = productBetweenIterative(arr, n, idxMaxMod, idxMinMod);

    // 4. Вивести результати (Завдання 1)
    cout << "\n--- Результати обчислень ---" << endl;
    cout << "1.1. Сума додатних елементів: " << fixed << setprecision(2) << sumPos << endl;
    cout << "1.2. Індекс max за модулем: " << idxMaxMod << " (значення " << arr[idxMaxMod] << ")" << endl;
    cout << "1.2. Індекс min за модулем: " << idxMinMod << " (значення " << arr[idxMinMod] << ")" << endl;
    cout << "1.2. Добуток елементів між ними: " << fixed << setprecision(2) << product << endl;

    // 5. Виконати сортування (Завдання 2)
    sortOddDescendingIterative(arr, n);

    // 6. Вивести модифікований масив
    cout << "\n--- Модифікований масив (Завдання 2) ---" << endl;
    cout << "Непарні елементи відсортовані за спаданням:" << endl;
    printArrayIterative(arr, n);

    // Очищуємо динамічну пам'ять
    delete[] arr;

    return 0;
}