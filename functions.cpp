#include "Bacteria.h"

Bacteria::Bacteria(string dna) : Cell_Env(gramStain == "G-" ? true : false, true, true) {
    if (validDNA(dna)) {
        DNA = dna;
        readDNA();
    } else {
        DNA = "AACCTCTGG";
        readDNA();
    }
}
void Bacteria::set_OMemb(bool a) {
    Cell_Env.modifyCE(true, true, a);
}
void Bacteria::show() const {
    cout << "Cell Shape: " << cellShape << endl << "Gram Stain: " << gramStain << endl << "flagella: ";
    if (flagella) {
        cout << "Exists" << endl;
    } else {
        cout << "Does Not Exist" << endl;
    }
}
void Bacteria::DNAmenu() {
    cout << "DNA Menu - What each section of DNA means (in this Simulation):" << endl;
    cout << "For length:" << endl;
    cout << "-> AA: Short length" << endl;
    cout << "-> TT: Long length" << endl;
    cout << "For colour:" << endl;
    cout << "-> CC: Red color" << endl;
    cout << "-> GG: Pink color" << endl;
    cout << "For shape:" << endl;
    cout << "-> TC: Rod shape" << endl;
    cout << "-> AT: Spiral shape" << endl;
    cout << "-> CG: Helix shape" << endl;
    cout << "For Cell Wall Type:" << endl;
    cout << "-> TG: Gram Positive" << endl;
    cout << "-> AC: Gram Negative" << endl;
    cout << "For existence of flagella:" << endl;
    cout << "-> T: flagella present" << endl;
    cout << "-> G: No flagella" << endl;
}
void Bacteria::viewGenes() {
    cout << "DNA of this Bacterium: " << endl;

    string g = DNA.substr(0, 2);
    if (g == "AA") {
        cout << "Bacteria is short." << endl;
    } else if (g == "TT") {
        cout << "Bacteria is long." << endl;
    }

    g = DNA.substr(2, 2);
    if (g == "CC") {
        cout << "Bacteria color: Red." << endl;
    } else if (g == "GG") {
        cout << "Bacteria color: Pink." << endl;
    }

    g = DNA.substr(4, 2);
    if (g == "TC") {
        cout << "Bacteria shape: Rod." << endl;
    } else if (g == "AT") {
        cout << "Bacteria shape: Sphere." << endl;
    } else if (g == "CG") {
        cout << "Bacteria shape: Helix." << endl;
    }

    g = DNA.substr(6, 2);
    if (g == "TG") {
        cout << "Bacteria Cell Wall Type: Gram +." << endl;
    } else if (g == "AC") {
        cout << "Bacteria Cell Wall Type: Gram -." << endl;
    }

    g = DNA.substr(8, 1);
    if (g == "T") {
        cout << "flagella Exists" << endl;
    } else if (g == "G") {
        cout << "flagella D.N.E" << endl;
    }
}
void Bacteria::readDNA() {
    string g = DNA.substr(0, 2);
    if (g == "AA") {
        length = 0.9 * length;
    } else if (g == "TT") {
        length = 1.1 * length;
    } else {
        g = "AA";
    }

    g = DNA.substr(2, 2);
    if (g == "CC") {
        col = 'R';
    } else if (g == "GG") {
        col = 'P';
    } else {
        g = "GG";
    }

    g = DNA.substr(4, 2);
    if (g == "TC") {
        cellShape = "Rod";
    } else if (g == "AT") {
        cellShape = "Sphere";
    } else if (g == "CG") {
        cellShape = "Helix";
    } else {
        g = "TC";
    }

    g = DNA.substr(6, 2);
    if (g == "TG") {
        gramStain = "G+";
        set_OMemb(false);
    } else if (g == "AC") {
        gramStain = "G-";
        set_OMemb(true);
    } else {
        g = "AC";
    }

    g = DNA.substr(8, 1);
    if (g == "T") {
        flagella = true;
    } else if (g == "G") {
        flagella = false;
    } else {
        flagella = false;
    }
}
BacteriaChild Bacteria::child() {
    return BacteriaChild(DNA);
}
Bacteria operator+(Bacteria& a, Bacteria& b) {
    string combinedDNA = a.createDNA();
    for (size_t i = 0; i < combinedDNA.size(); i++) {
        if (a.createDNA()[i] != b.createDNA()[i]) combinedDNA[i] = 'A';
    }
    return HybridBacteria(combinedDNA);
}

bool validDNA(string dna) {
    if (dna.size() == 9) {
        for (char c : dna) {
            if (c != 'A' && c != 'T' && c != 'C' && c != 'G') {
                return false;
            }
        }
        return true;
    }
    return false;
}


string Bacteria::createDNA() {
    return DNA;
}

void Bacteria::editDNA() {
    cout << "Editing DNA. Enter new DNA sequence: ";
    string newDNA;
    cin >> newDNA;
    if (validDNA(newDNA)) {
        DNA = newDNA;
        readDNA();
    } else {
        cout << "Invalid DNA sequence!" << endl;
    }
}

Bacteria* Bacteria::operator*(int copies) {
    Bacteria* offspring = new Bacteria[copies];
    for (int i = 0; i < copies; i++) {
        offspring[i] = Bacteria(DNA);
    }
    return offspring;
}

Bacteria* Bacteria::operator/(int division) {
    if (division <= 0) return nullptr;
    return operator*(division);
}


void Bacteria::show_CellWall() {
    cout << "Cell Wall: Present" << endl;
}


void Bacteria::show_IMemb() {
    cout << "Inner Membrane: " << (Cell_Env.getInnerMembrane() ? "Present" : "Absent") << endl;
}

void Bacteria::show_OMemb() {
    cout << "Outer Membrane: " << (Cell_Env.getOuterMembrane() ? "Present" : "Absent") << endl;
}



