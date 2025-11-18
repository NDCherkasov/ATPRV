#include <iostream>
#include <omp.h>

int N = 10;
int k = 4;

void static_schedule() 
{
    std::cout << "\nSchedule: static" << std::endl;
    int sum = 0;
    #pragma omp parallel num_threads(k)
    {
        #pragma omp for schedule(static) reduction(+:sum)
        for (int i = 1; i <= N; ++i) 
        {
            sum += i;
            #pragma omp critical
            {
                std::cout << "[" << omp_get_thread_num() << "]: calculation of the iteration number " << i << std::endl;
            }
        }
    }
    std::cout << "Sum from 1 to " << N << " = " << sum << std::endl;
}

void static_schedule_1() 
{
    std::cout << "\nSchedule: static, 1" << std::endl;
    int sum = 0;
    #pragma omp parallel num_threads(k)
    {
        #pragma omp for schedule(static, 1) reduction(+:sum)
        for (int i = 1; i <= N; ++i) 
        {
            sum += i;
            #pragma omp critical
            {
                std::cout << "[" << omp_get_thread_num() << "]: calculation of the iteration number " << i << std::endl;
            }
        }
    }
    std::cout << "Sum from 1 to " << N << " = " << sum << std::endl;
}

void static_schedule_2() 
{
    std::cout << "\nSchedule: static, 2" << std::endl;
    int sum = 0;
    #pragma omp parallel num_threads(k)
    {
        #pragma omp for schedule(static, 2) reduction(+:sum)
        for (int i = 1; i <= N; ++i) 
        {
            sum += i;
            #pragma omp critical
            {
                std::cout << "[" << omp_get_thread_num() << "]: calculation of the iteration number " << i << std::endl;
            }
        }
    }
    std::cout << "Sum from 1 to " << N << " = " << sum << std::endl;
}

void dynamic_schedule() 
{
    std::cout << "\nSchedule: dynamic" << std::endl;
    int sum = 0;
    #pragma omp parallel num_threads(k)
    {
        #pragma omp for schedule(dynamic) reduction(+:sum)
        for (int i = 1; i <= N; ++i) 
        {
            sum += i;
            #pragma omp critical
            {
                std::cout << "[" << omp_get_thread_num() << "]: calculation of the iteration number " << i << std::endl;
            }
        }
    }
    std::cout << "Sum from 1 to " << N << " = " << sum << std::endl;
}

void dynamic_schedule_2() 
{
    std::cout << "\nSchedule: dynamic, 2" << std::endl;
    int sum = 0;
    #pragma omp parallel num_threads(k)
    {
        #pragma omp for schedule(dynamic, 2) reduction(+:sum)
        for (int i = 1; i <= N; ++i) 
        {
            sum += i;
            #pragma omp critical
            {
                std::cout << "[" << omp_get_thread_num() << "]: calculation of the iteration number " << i << std::endl;
            }
        }
    }
    std::cout << "Sum from 1 to " << N << " = " << sum << std::endl;
}

void guided_schedule() 
{
    std::cout << "\nSchedule: guided" << std::endl;
    int sum = 0;
    #pragma omp parallel num_threads(k)
    {
        #pragma omp for schedule(guided) reduction(+:sum)
        for (int i = 1; i <= N; ++i) 
        {
            sum += i;
            #pragma omp critical
            {
                std::cout << "[" << omp_get_thread_num() << "]: calculation of the iteration number " << i << std::endl;
            }
        }
    }
    std::cout << "Sum from 1 to " << N << " = " << sum << std::endl;
}

void guided_schedule_2() 
{
    std::cout << "\nSchedule: guided, 2" << std::endl;
    int sum = 0;
    #pragma omp parallel num_threads(k)
    {
        #pragma omp for schedule(guided, 2) reduction(+:sum)
        for (int i = 1; i <= N; ++i) 
        {
            sum += i;
            #pragma omp critical
            {
                std::cout << "[" << omp_get_thread_num() << "]: calculation of the iteration number " << i << std::endl;
            }
        }
    }
    std::cout << "Sum from 1 to " << N << " = " << sum << std::endl;
}

int main() 
{
    static_schedule();
    static_schedule_1();
    static_schedule_2();
    dynamic_schedule();
    dynamic_schedule_2();
    guided_schedule();
    guided_schedule_2();

    return 0;
}