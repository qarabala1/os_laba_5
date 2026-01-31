#include <iostream>
#include <random>
#include <thread>
#include <chrono>
#include <iomanip>

int main(int argc, char** argv) {
    int interval_ms = 1000;
    int steps = 0; // 0 = infinite
    for (int i=1;i<argc;++i) {
        std::string a = argv[i];
        if (a == "--interval-ms" && i+1<argc) interval_ms = std::stoi(argv[++i]);
        else if (a == "--steps" && i+1<argc) steps = std::stoi(argv[++i]);
        else if (a=="-h"||a=="--help") {
            std::cout << "simulator [--interval-ms N] [--steps N]\n";
            return 0;
        }
    }

    std::ios::sync_with_stdio(false);

    std::mt19937 gen((unsigned)std::chrono::system_clock::now().time_since_epoch().count());
    std::normal_distribution<> noise(0.0, 0.3);
    double base = 20.0;
    int i=0;
    while (steps==0 || i<steps) {
        double t = base + noise(gen);
        std::cout << std::fixed << std::setprecision(6) << t << std::endl;

        base += ((double)(gen()%200)/100.0 - 1.0) * 0.02;
        if (base < 15.0) base = 15.0;
        if (base > 25.0) base = 25.0;
        ++i;

        std::this_thread::sleep_for(std::chrono::milliseconds(interval_ms));
    }

    return 0;
}
