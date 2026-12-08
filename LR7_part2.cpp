// Лабораторная работа №7, часть 2, вариант 1.

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <cstdlib>
#include <string>
using namespace std;

mutex mut, mut1;
condition_variable con_var;
bool flag[3] = {false, false, false};

// Common output function: modes 1-2 without synchronization.
void printValue(string name, int value, int mode, int delay)
{
    if (mode == 3) mut.lock();
    if (mode >= 4)
    {
        lock_guard<mutex> lock(mut);
        cout << '\n' << name << ": ";
        this_thread::sleep_for(chrono::milliseconds(delay));
        cout << value;
    }
    else
    {
        cout << '\n' << name << ": ";
        this_thread::sleep_for(chrono::milliseconds(delay));
        cout << value;
    }
    if (mode == 3) mut.unlock();
}

void signalEnd(int number, int mode)
{
    if (mode != 5) return;
    {
        lock_guard<mutex> lock(mut1);
        flag[number] = true;
    }
    con_var.notify_one();
}

void func1(string name, int n, int mode, int delay)
{
    int a = 0, b = 1;
    for (int i = 0; i < n; ++i)
    {
        printValue(name, a, mode, delay);
        int c = a + b;
        a = b;
        b = c;
    }
    signalEnd(0, mode);
}

void func2(string name, int n, int mode, int delay)
{
    for (int i = 1; i <= n; ++i)
        printValue(name, i, mode, delay);
    signalEnd(1, mode);
}

void func3(string name, int n, int mode, int delay)
{
    for (int i = 0; i < n; ++i)
        printValue(name, rand() % 100, mode, delay);
    signalEnd(2, mode);
}

void waitSignals()
{
    int count = 0;
    while (count < 3)
    {
        unique_lock<mutex> lock(mut1);
        while (!flag[0] && !flag[1] && !flag[2])
            con_var.wait(lock);
        for (int i = 0; i < 3; ++i)
        {
            if (flag[i])
            {
                flag[i] = false;
                ++count;
                lock_guard<mutex> printLock(mut);
                cout << "\nMain: thread" << i + 1 << " finished\n";
            }
        }
    }
}

void run(int mode, int delay)
{
    const int n1 = 20, n2 = 25, n3 = 30;
    srand(1); // Same initial random sequence for each experiment.
        thread th1(func1, "thread1", n1, mode, delay);
        thread th2(func2, "thread2", n2, mode, delay);
        thread th3(func3, "thread3", n3, mode, delay);
        if (mode == 5) waitSignals();
        th1.join(); th2.join(); th3.join();
    cout << "\nEnd Main\n";
}

int main()
{
    int mode, delay;
    while (true)
    {
        cout << "\nLR7 - Variant 1 - Part 2\n"
             << "1. mutex\n2. lock_guard\n3. condition_variable\n0. Exit\nChoice: ";
        if (!(cin >> mode) || mode == 0) break;
        if (mode < 1 || mode > 3) continue;
        run(mode + 2, 10);
    }
    return 0;
}
// mutex and lock_guard protect output; condition_variable reports completion.
