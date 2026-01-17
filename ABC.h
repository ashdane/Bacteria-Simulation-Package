#include <iostream>
#include <string>
using namespace std;

class AbstractBacteria {
public:

    // Pure virtual function
    virtual void show() const = 0;               // Display properties of the bacteria
};
