#include <iostream>
#include "CellEnv.h"

int main() {
    // Test case 1: All components present (Gram-negative)
    CellEnv cellEnv1(true, true, true);
    cout << "Test Case 1: All components (Gram-negative)\n";
    cellEnv1.set_IMemb();
    cellEnv1.set_CellWall();
    cellEnv1.set_OMemb();
    cellEnv1.display();  // Should display the Gram-negative envelope
    
    cout << "\n---------------------------------------------------\n";
    
    // Test case 2: No outer membrane, but inner membrane and cell wall present (Gram-positive)
    CellEnv cellEnv2(true, true, false);
    cout << "Test Case 2: No outer membrane (Gram-positive)\n";
    cellEnv2.set_IMemb();
    cellEnv2.set_CellWall();
    cellEnv2.display();  // Should display the Gram-positive envelope
    
    cout << "\n---------------------------------------------------\n";
    
    // Test case 3: Only inner membrane and cell wall present (No outer membrane)
    CellEnv cellEnv3(true, false, false);
    cout << "Test Case 3: No outer membrane, no cell wall\n";
    cellEnv3.set_IMemb();
    cellEnv3.display();  // Should display only the inner membrane information
    
    cout << "\n---------------------------------------------------\n";
    
    // Test case 4: Only outer membrane present (No inner membrane or cell wall)
    CellEnv cellEnv4(false, false, true);
    cout << "Test Case 4: Only outer membrane (Invalid case)\n";
    cellEnv4.set_OMemb();
    cellEnv4.display();  // Should indicate no inner membrane or cell wall, possibly invalid state
    
    return 0;
}

