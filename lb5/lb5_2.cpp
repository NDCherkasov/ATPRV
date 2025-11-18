// g++ -fopenmp -o lb5_2.out lb5_2.cpp
// ./lb5_2.out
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
        if (omp_get_thread_num() < k-1)
        {
            for (int i = omp_get_thread_num() * step + 1; i <= (omp_get_thread_num() + 1) * step; ++i) 
            {   
                sum += i;
            }
        }
        else
        {
            for (int i = omp_get_thread_num() * step + 1; i <= N; ++i) 
            {   
                sum += i;
            }
        }
        #pragma omp critical
        {
            std::cout << "[" << omp_get_thread_num() << "]" << " Sum = " << sum << std::endl;
        }
    }

    std::cout << "Sum from 1 to " << N << " = " << sum << std::endl;
    return 0;
}