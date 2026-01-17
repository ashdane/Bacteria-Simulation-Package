#include <iostream>
#include <string>
#include "CellEnv.h"
#include "ABC.h"
using namespace std;

class BacteriaChild;

class Bacteria : public AbstractBacteria{
private:
    string cellShape;
    string gramStain = "G-";
    bool flagella;
    float length = 5.0;
    char col = 'P';
    string DNA;
    CellEnv Cell_Env;

public:
    Bacteria(string DNA = "AACCTCTGG");
    void show() const override;
    void readDNA();
    void DNAmenu();
    void viewGenes();
    void editDNA();
    void modifyDNASegments();
    string createDNA();
    Bacteria* operator/(int division);
    Bacteria* operator*(int copies);
    void set_OMemb(bool);
    void show_IMemb();
    void show_CellWall();
    void show_OMemb();
    void displayCellEnv();
    BacteriaChild child();
};

class BacteriaChild : public Bacteria {
public:
    BacteriaChild(string DNA = "AACCTCTGG") : Bacteria(DNA) {}
};

class HybridBacteria : public Bacteria {
private:
    string hybridDNA;
public:
    HybridBacteria(string hDNA) : Bacteria(hDNA), hybridDNA(hDNA) {}
};
Bacteria operator+(Bacteria& a, Bacteria& b);
bool validDNA(string dna);
