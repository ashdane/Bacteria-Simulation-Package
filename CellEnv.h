#include<iostream>
using namespace std;

class Bacteria; // Declaring the class Bacteria so that it can be accessed by the class below

struct CEC // CEC stands for Cell Envelope Component
{
    bool exist; // This component (if true) means that this particular component exists
    string diagram = " "; // Contains the ASCII diagram of this component
    string constituents = " "; // Contains the chemical constituents of the Component
};

class CellEnv
{
private:
    struct CEC IMemb; // Inner Membrane
    struct CEC CellWall; // Cell Wall
    struct CEC OMemb; // Outer Membrane

public:
    friend class Bacteria; // Bacteria class as a friend -> allows access to private members of CellEnv
    CellEnv(bool, bool, bool); // Constructor
    void modifyCE(bool, bool, bool);
    void set_IMemb();
    void set_CellWall();
    void set_OMemb();
    void get_IMemb();
    void get_CellWall();
    void get_OMemb();
    void display(); // Displays all components of the cell envelope and their condition

    // Added getter methods for outer and inner membranes
    bool getInnerMembrane() const { return IMemb.exist; }
    bool getOuterMembrane() const { return OMemb.exist; }
};

