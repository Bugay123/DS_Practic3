#include <iostream>
#include <mpi.h>
#include <vector>
using namespace std;

// ===== Завдання 1: Підвектори та колективна сума =====
void task1() {
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int N = 16; // довжина вектора
    vector<int> fullVector;
    vector<int> localPart(N / size);
    int localSum = 0, totalSum = 0;

    if (rank == 0) {
        fullVector.resize(N);
        for (int i = 0; i < N; i++)
            fullVector[i] = i + 1;
        cout << "Full vector: ";
        for (int v : fullVector) cout << v << " ";
        cout << endl;
    }

    MPI_Scatter(fullVector.data(), N / size, MPI_INT,
                localPart.data(), N / size, MPI_INT,
                0, MPI_COMM_WORLD);

    for (int val : localPart)
        localSum += val;

    MPI_Reduce(&localSum, &totalSum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0)
        cout << "Total sum = " << totalSum << endl;
}

// ===== Завдання 2: Префіксна сума (MPI_Scan) =====
void task2() {
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int x = rank + 1;
    int prefixSum = 0;

    MPI_Scan(&x, &prefixSum, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);

    cout << "Process " << rank << " — value: " << x
         << ", prefix sum: " << prefixSum << endl;
}

// ===== Основна програма =====
int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (rank == 0) {
        cout << "Лабораторна робота №3 — MPI колективні операції\n";
        cout << "1 — Обчислення суми підвекторів (Scatter + Reduce)\n";
        cout << "2 — Префіксна сума (Scan)\n";
        cout << "Введіть номер завдання: ";
    }

    int choice = 0;
    if (rank == 0) cin >> choice;

    // Розсилка вибору всім процесам
    MPI_Bcast(&choice, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (choice == 1) task1();
    else if (choice == 2) task2();
    else if (rank == 0) cout << "Невірний вибір!" << endl;

    MPI_Finalize();
    return 0;
}
