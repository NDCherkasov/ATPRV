// g++ -fopenmp -o lb5_1.out lb5_1.cpp
// ./lb5_1.out
#include <iostream>
#include <omp.h>

int main() {
    int N = 10;
    int sum = 0;
    omp_set_num_threads(2);
    
    #pragma omp parallel reduction(+:sum)
    {
        if (omp_get_thread_num() % 2 == 0)
        {
            for (int i = 1; i < N / 2; ++i) 
            {   
                sum += i;
            }
        }
        else
        {
            for (int i = N / 2; i <= N; ++i) 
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