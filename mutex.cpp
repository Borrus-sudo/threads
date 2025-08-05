#include <iostream>
#include <thread>
#include <chrono>
#include <mutex>
#include <vector>
#include <atomic>
using namespace std;

static bool completed = false;
static atomic<int> counter(0);
static mutex cout_mutex;

void worker()
{
    while (!completed)
    {
        counter++;
        // {
        //     lock_guard<mutex> lock(cout_mutex);
        //     cout << "[" << (this_thread::get_id()) << "] Incremented Counter" << endl;
        // }
        this_thread::sleep_for(chrono::seconds(1));
    }
}

int main()
{
    cout << "Enter number of threads: ";
    int no;
    cin >> no;
    int copy = no;
    vector<thread> threads;
    while (copy--)
        threads.emplace_back(worker);

    int seconds = 20;
    this_thread::sleep_for(chrono::seconds(seconds));
    completed = true;

    for (auto &thread : threads)
    {
        thread.join();
    }

    cout << "Output: " << counter << endl;

    return 0;
}
