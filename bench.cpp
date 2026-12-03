#include "include/tmatrix.h"
#include <iostream>
#include <iomanip>
#ifdef _OPENMP
#include <omp.h>
#endif

double get_time() {
#ifdef _OPENMP
    return omp_get_wtime();
#endif
}

void run_hardware_benchmark() {
    const size_t N = 3000; 
    std::cout << "==========================================================\n";
    std::cout << "   BENCHMARK: TDynamicMatrix<double> (" << N << "x" << N << ")\n";
    std::cout << "   CPU: 13th Gen Intel Core i5-1335U (2P + 8E, 12 Threads)\n";
    std::cout << "   OS:  CachyOS Linux x86_64 | L1d Cache: 48KB(P)/32KB(E)\n";
#ifdef _OPENMP
    std::cout << "   OpenMP: ENABLED (Max threads: " << omp_get_max_threads() << ")\n";
#else
    std::cout << "   OpenMP: DISABLED (Single thread)\n";
#endif
    std::cout << "==========================================================\n\n";

    TDynamicMatrix<double> A(N), B(N);
    for (size_t i = 0; i < N; ++i) {
        for (size_t j = 0; j < N; ++j) {
            A[i][j] = (i + j) * 0.01;
            B[i][j] = (i - j) * 0.02;
        }
    }
    
    // 1. Наивное умножение (i-j-k)
   /* std::cout << "[1/3] Running badMult (i-j-k, cache-hostile)... " << std::flush;
    double t1 = get_time();
    auto C1 = A.badMult(B);
    double time_bad = get_time() - t1;
    std::cout << std::fixed << std::setprecision(4) << time_bad << " sec\n";

    // 2. Перестановка циклов (i-k-j)
    std::cout << "[2/3] Running operator* (i-k-j, row-friendly)... " << std::flush;
    double t2 = get_time();
    auto C2 = A * B;
    double time_ikj = get_time() - t2;
    std::cout << time_ikj << " sec (Speedup: x" << std::setprecision(2) << (time_bad / time_ikj) << ")\n";
    */
    // 3. Блочное умножение + OpenMP + SIMD
    std::cout << "[3/3] Running blockMult (Tiling 64x64 + OpenMP + SIMD)... " << std::flush;
    double t3 = get_time();
    auto C3 = A.blockMult(B);
    double time_block = get_time() - t3;
    
    std::cout << std::setprecision(4) << time_block << '\n';
    
}

int main(){
    run_hardware_benchmark();
    return 0;
}