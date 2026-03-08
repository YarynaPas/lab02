#include <iostream>
#include <vector>
#include <omp.h>
#include <limits>
#include <ctime>

using namespace std;

int main() {
    setlocale(LC_ALL, "Ukrainian");
    int rows = 20; 
    int cols = 10;
    int num_threads = 4;

    vector<vector<int>> matrix(rows, vector<int>(cols));
    srand(time(0));
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 10000;
        }
    }

    omp_set_num_threads(num_threads);
    int max_val = numeric_limits<int>::min();

    cout << " Початок паралельної області " << endl;
    double start_time = omp_get_wtime();

    // Використання schedule
#pragma omp parallel for reduction(max:max_val) schedule(static, 2)
    for (int i = 0; i < rows; i++) {
        printf("[%d]: calculation of the iteration number %d.\n", omp_get_thread_num(), i);

        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] > max_val) {
                max_val = matrix[i][j];
            }
        }
    }

    double end_time = omp_get_wtime();
    cout << " Кінець паралельної області \n" << endl;

    cout << "Результат: Максимальний елемент = " << max_val << endl;
    cout << "Кількість потоків: " << num_threads << endl;
    printf("Час роботи програми: %f секунд\n", end_time - start_time);

    return 0;
}