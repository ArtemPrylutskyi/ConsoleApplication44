#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <mutex>
#include "condition_variable_custom.h" 


c_condition_variable simple_cv; 
std::mutex mtx;               
bool ready = false;             


 
void worker(int id) 
{
    std::cout << "Thread # " << id << " started and is waiting...\n";
    
    std::unique_lock<std::mutex> lock(mtx); 

    
    simple_cv.wait(lock, [] {return ready; }); 

 
    std::cout << "Thread # " << id << " woke up!\n"; 
}

int main() 
{
    const int num_threads = 3;
    std::vector<std::thread> threads;

    
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(worker, i + 1);
    }

    
    std::cout << "\nMain thread is sleeping for 2 seconds to let workers start...\n\n";
    std::this_thread::sleep_for(std::chrono::seconds(2));

    
    std::cout << "Main thread is preparing to notify worker threads.\n";
    {
        std::lock_guard<std::mutex> lock(mtx);
        ready = true; 
        std::cout << "Condition 'ready' is now true.\n";
    } 

  
    simple_cv.notify_one();
    std::cout << "notify_one() has been called.\n\n";

    
    for (auto& th : threads) {
        th.join();
    }

    std::cout << "\nAll threads have finished their work.\n";

    return 0; 
}