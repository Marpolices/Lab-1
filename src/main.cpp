#include <iostream>
#include <random>
#include <chrono>
#include <vector>
#include <iomanip>

using namespace std;
using namespace std::chrono;


int simulateRandomWalk(int steps, mt19937 &rng) 
{
    uniform_int_distribution<int> dist(0, 1); 
    int position = 0;

    for (int i = 0; i < steps; ++i) 
    {
        position += dist(rng) == 0 ? -1 : 1;
    }

    return position;
}

int main() 
{
    vector<int> stepCounts = {10, 100, 1000, 10000, 50000}; 
    const int trials = 10; 
    mt19937 rng(random_device{}());

    
    cout << left << setw(20) << "Number of Steps (N)"
         << setw(15) << "Trial Number (M)"
         << setw(20) << "Final Position (D)"
         << setw(25) << "Time Taken (ms)" << endl;

    for (int N : stepCounts) 
    {
        for (int m = 1; m <= trials; ++m) 
        {
            auto startTime = high_resolution_clock::now();
            int finalPosition = simulateRandomWalk(N, rng);
            auto endTime = high_resolution_clock::now();

            auto duration = duration_cast<milliseconds>(endTime - startTime).count();

            cout << left << setw(20) << N
                 << setw(15) << m
                 << setw(20) << finalPosition
                 << setw(25) << duration << endl;
        }
    }

    return 0;
}
