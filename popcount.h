#include <iostream>
using namespace std;
template <class T>
class PopulationTracker {
private:
    T populationCount;  // int or float (my choice)

public:
    PopulationTracker(T count = T(0)) : populationCount(count) {}

    void addPopulation(T amount) {
        populationCount += amount;
    }

    void display() {
        cout << "Current population: " << populationCount << endl;
    }
};

