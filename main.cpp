#include "Bacteria.h"
#include "popcount.h"
#include <iomanip>
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

void printCentered(const string& message) {
    int width = 50;
    int padding = (width - message.length()) / 2;
    cout << string(padding, ' ') << message << endl;
}

void showMenu() {
    cout << "\n";
    printCentered("Welcome to the Bacteria Simulation!");
    printCentered("--------------------------------------");
    printCentered("1. Create a new Bacteria");
    printCentered("2. Show Bacteria Information");
    printCentered("3. Modify DNA");
    printCentered("4. Create copies");
    printCentered("5. Binary Fission");
    printCentered("6. Show Cell Envelope Information");
    printCentered("7. Show DNA menu");
    printCentered("8. Exit");
    printCentered("9. Inheritance Feature");
    printCentered("10. Polymorphism Feature");
    printCentered("11. Show Population");
    printCentered("--------------------------------------");
}

int main() {
    Bacteria* bacteria = nullptr;
    PopulationTracker<int> pcr;
    int choice;
    string dna;
    showMenu();
    while (true) {
        try {
            cout << "\nEnter your choice (1-11): ";
            cin >> choice;

            if (cin.fail()) {
                throw invalid_argument("Invalid input! Please enter a number between 1 and 11.");
            }

            switch (choice) {
                case 1:
                    cout << "\nEnter DNA sequence for the new bacterium (default: AACCTCTGG): ";
                    cin >> dna;
                    if (dna.empty()) {
                        dna = "AACCTCTGG";
                    }
                    bacteria = new Bacteria(dna);
                    pcr.addPopulation(1);
                    cout << "\nBacteria created and added to the population!" << endl;
                    break;

                case 2:
                    if (bacteria) {
                        bacteria->viewGenes();
                    } else {
                        cout << "\nNo bacteria created yet!" << endl;
                    }
                    break;

                case 3:
                    if (bacteria) {
                        bacteria->editDNA();
                        cout << "\nDNA modified!" << endl;
                    } else {
                        cout << "\nNo bacteria created yet!" << endl;
                    }
                    break;

                case 4:
                    if (bacteria) {
                        int copies;
                        cout << "Enter the number of copies to create: ";
                        cin >> copies;

                        if (copies <= 0) {
                            throw invalid_argument("Invalid input! Number of copies must be greater than 0.");
                        }

                        Bacteria* copiesArray = (*bacteria) * copies;

                        if (copiesArray != NULL) {
                            cout << copies << " copies of the bacteria have been created:" << endl;

                            for (int i = 0; i < copies; i++) {
                                cout << "Bacteria Copy " << (i + 1) << ":" << endl;
                                copiesArray[i].viewGenes();
                                cout << "----------------------------" << endl;
                            }

                            for (int i = 0; i < copies; i++) {
                                pcr.addPopulation(1);
                            }
                        } else {
                            cout << "Invalid multiplier" << endl;
                        }
                    } else {
                        cout << "\nNo bacteria created yet!" << endl;
                    }
                    break;

                case 5:
                    if (bacteria) {
                        int n;
                        cout << "\nEnter number of divisions (must be 2 for binary fission): ";
                        cin >> n;
                        if (n != 2)
                            n = 2;
                        Bacteria* newBacteria = *bacteria / n;
                        cout << "\nDivision completed!" << endl;
                        for (int i = 0; i < n; i++) {
                            cout << "Daughter Bacteria " << (i + 1) << ":" << endl;
                            newBacteria[i].show();
                            cout << "----------------------------" << endl;
                        }

                        for (int i = 0; i < n; i++) {
                            pcr.addPopulation(1);
                        }
                    } else {
                        cout << "\nNo bacteria created yet!" << endl;
                    }
                    break;

                case 6:
                    if (bacteria) {
                        bacteria->show_OMemb();
                        bacteria->show_CellWall();
                        bacteria->show_IMemb();
                    } else {
                        cout << "\nNo bacteria created yet!" << endl;
                    }
                    break;

                case 7:
                    if (bacteria) {
                        bacteria->DNAmenu();
                    } else {
                        cout << "\nNo bacteria created yet!" << endl;
                    }
                    break;

                case 8:
                    delete bacteria;
                    cout << "\nExiting the program. Goodbye!" << endl;
                    return 0;

                case 9: {
                    if (!bacteria) {
                        cout << "\nNo bacteria created yet! Create a bacterium first using option 1.\n";
                        break;
                    }

                    cout << "\nCreating derived bacteria objects...\n";
                    BacteriaChild childBacteria("AACCGGTT");
                    HybridBacteria hybridBacteria("TTGGAACC");

                    cout << "\nDemonstrating inheritance and operator overloading:\n";

                    cout << "\nBase Bacteria DNA (Parent Class): ";
                    bacteria->viewGenes();

                    cout << "\nChild Bacteria DNA (Derived from Bacteria): ";
                    childBacteria.viewGenes();

                    cout << "\nHybrid Bacteria DNA (Derived from Bacteria): ";
                    hybridBacteria.viewGenes();

                    cout << "\nUsing the overloaded '+' operator to combine Child and Hybrid Bacteria DNA:\n";
                    Bacteria combinedBacteria = childBacteria + hybridBacteria;

                    cout << "Combined DNA (Child + Hybrid): ";
                    combinedBacteria.viewGenes();
                    break;
                }

                case 10: {
                    if (!bacteria) {
                        cout << "\nNo bacteria created yet! Create a bacterium first using option 1.\n";
                        break;
                    }

                    cout << "\nDemonstrating Polymorphism with AbstractBacteria pointer... \n";

                    BacteriaChild childBacteria("GGCCAATT");
                    HybridBacteria hybridBacteria("AAGGATTGT");

                    AbstractBacteria* basePointer = &childBacteria;

                    cout << "\nAccessing methods through AbstractBacteria pointer:\n";

                    cout << "\nChild Bacteria (BacteriaChild class) [Example:childBacteria(GGCCAATT)]:\n";
                    basePointer->show();

                    basePointer = &hybridBacteria;
                    cout << "\nHybrid Bacteria (HybridBacteria class) [Example:hybridBacteria(AAGGATTGT)]:\n";
                    basePointer->show();
                    break;
                }

                case 11:
                    cout << "\nShowing current population of bacteria (using template feature):\n";
                    pcr.display();
                    break;

                default:
                    cout << "\nInvalid option. Please try again." << endl;
            }
        }
        catch (const exception& e) {
            cout << "\nError: " << e.what() << endl;
        }
    }
}

