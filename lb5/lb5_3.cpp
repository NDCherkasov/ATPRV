// g++ -fopenmp -o lb5_3.out lb5_3.cpp
// ./lb5_3.out
#include <iostream>
#include <omp.h>

int main() {
    int N = 10;
    int k = 3;
    int sum = 0;
    int step = N / k;
    omp_set_num_threads(k);
    #pragma omp parallel reduction(+:sum)
    {
        #pragma omp for
        for (int i = 1; i <= N; ++i)
        {
            sum += i;
        }
        #pragma omp critical
        {
            std::cout << "[" << omp_get_thread_num() << "]" << " Sum = " << sum << std::endl;
        }
    }

    std::cout << "Sum from 1 to " << N << " = " << sum << std::endl;
    return 0;
}