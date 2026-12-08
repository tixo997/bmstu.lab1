//// Лабораторная работа №7, часть 1, вариант 1.

#include <iostream>
#include <thread>
#include <future>
#include <chrono>
#include <cstdlib>
#include <string>
using namespace std;

void printValue(string name, int value, int mode, int delay)
{
    cout << '\n' << name << ": ";
    this_thread::sleep_for(chrono::milliseconds(delay));
    cout << value;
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
}

void func2(string name, int n, int mode, int delay)
{
    for (int i = 1; i <= n; ++i)
        printValue(name, i, mode, delay);
}

void func3(string name, int n, int mode, int delay)
{
    for (int i = 0; i < n; ++i)
        printValue(name, rand() % 100, mode, delay);
}

void run(int mode, int delay)
{
    const int n1 = 20, n2 = 25, n3 = 30;
    srand(1); // Same initial random sequence for each experiment.
    if (mode == 1)
    {
        future<void> f1(async(launch::async, func1, "thread1", n1, mode, delay));
        future<void> f2(async(launch::async, func2, "thread2", n2, mode, delay));
        future<void> f3(async(launch::async, func3, "thread3", n3, mode, delay));
        f1.get(); f2.get(); f3.get();
    }
    else
    {
        thread th1(func1, "thread1", n1, mode, delay);
        thread th2(func2, "thread2", n2, mode, delay);
        thread th3(func3, "thread3", n3, mode, delay);
        th1.join(); th2.join(); th3.join();
    }
    cout << "\nEnd Main\n";
}

int main()
{
    int mode, delay;
    while (true)
    {
        cout << "\nLR7 - Variant 1 - Part 1\n"
             << "1. future + async\n2. thread\n0. Exit\nChoice: ";
        if (!(cin >> mode) || mode == 0) break;
        if (mode < 1 || mode > 2) continue;
        delay = 10;
        if (mode <= 2)
        {
            cout << "Delay (0 or 10 ms): ";
            if (!(cin >> delay)) break;
            if (delay != 0 && delay != 10) continue;
        }
        run(mode, delay);
    }
    return 0;
}

// Output order depends on scheduling; delay can increase mixing.
