#include "CellEnv.h"
CellEnv :: CellEnv(bool a, bool b, bool c)
{
    IMemb.exist = a;
    CellWall.exist = b;
    OMemb.exist = c;
    if(a)
    {
    	set_IMemb();
    }
    if(b)
    {
    	set_CellWall();
    }
    if(c)
    {
    	set_OMemb();
    }
}
void CellEnv :: modifyCE(bool A, bool B, bool C)
{
	IMemb.exist = A;
    CellWall.exist = B;
    OMemb.exist = C;
}
void CellEnv :: set_IMemb()
{ 
    if(IMemb.exist)
    {    
    IMemb.diagram = 
    "============================        \t <-- Inner Membrane (plasma membrane, phospholipid bilayer)\n"
    "|   O   O   O   O   O   O   |       \t <-- Phospholipids (outer layer of inner membrane)\n"
    "|   |   |   |   |   |   |   |       \t <-- Lipid tails (hydrophobic region)\n"
    "|   |   |   |   |   |   |   |       \t <-- Lipid tails (hydrophobic region)\n"
    "|   O   O   O   O   O   O   |       \t <-- Phospholipids (inner layer of inner membrane)\n"
    "============================        \t <-- Inner face of Inner Membrane\n";

	IMemb.constituents = 
    "(constituents by weight)\n"
    "Proteins:\t60%\n"
    "Lipids:\t35%\n"
    "Carbs:\t5%\n";
    }

}

void CellEnv :: set_CellWall()
{
    if(CellWall.exist)
    {
    CellWall.diagram = 
    "----------------------------- 		 <-- Periplasmic Space (contains proteins and enzymes)\n"
    "|~~~~~~~Peptidoglycan ~~~~~~| 		 <-- Cell Wall (thin layer of peptidoglycan)\n"
    "----------------------------- 		 <-- Periplasmic Space continues below the cell wall\n";

	CellWall.constituents = 
    "(By Weight)\n"
    "Peptidoglycan:\t90%\n"
    "Teichoic Acids:\t5%\n"
    "Proteins:\t5%\n";
	}
}

void CellEnv :: set_OMemb()
{
    if(OMemb.exist)
    {
	OMemb.diagram = 
    "=============================       \t <-- Outer Membrane (contains lipopolysaccharides)\n"
    "|   LPS   LPS  LPS  LPS LPS  |      \t <-- Lipopolysaccharide molecules on outer face\n"
    "|    O    O     O    O   O   |      \t <-- O-antigen chains (sugars) extending outward\n"
    "|   /|\\ /|\\ /|\\ /|\\ /|\\ |      \t\t <-- O-antigen chains (hydrophilic)\n"
    "=============================       \t <-- Periplasmic space (space between outer and inner membranes)\n"
    "|~~~|~|~|~|~|~|~|~|~|~~~|    |      \t <-- Phospholipid bilayer (hydrophobic region)\n"
    "|   |   |   |   |   |   |    |      \t <-- Lipid A (hydrophobic region anchored in the membrane)\n"
    "=============================       \t <-- Inner face of Outer Membrane\n";


	OMemb.constituents = 
    "(By Weight)\n"
    "Phospholipids:\t40%\n"
    "Lipopolysaccharides (LPS):\t50%\n"
    "Proteins (Porins, etc.):\t10%\n";
    }

}


// Functions for getting membrane information
void CellEnv :: get_IMemb()
{
    if (IMemb.exist)
    {
        cout << IMemb.diagram << endl;
        //cout << IMemb.constituents << endl;
    }
    else 
    {
        cout << "Inner Membrane is not set up.\n";
    }
}

void CellEnv :: get_CellWall()
{
    if (CellWall.exist)
    {
        cout << CellWall.diagram << endl;
        //cout << CellWall.constituents << endl;
    }
    else
    {
        cout << "Cell Wall is not set up.\n";
    }
}

void CellEnv :: get_OMemb()
{
    if (OMemb.exist)
    {
        cout << OMemb.diagram << endl;
        //cout << OMemb.constituents << endl;
    }
    else
    {
        cout << "Outer Membrane is not set up.\n";
    }
}

void CellEnv :: display()
{
    if (OMemb.exist && IMemb.exist && CellWall.exist)  //Checks if bacteria is G-
    {
        cout << "GRAM-NEGATIVE BACTERIA CELL ENVELOPE DIAGRAM:\n"; 
        get_OMemb();
        get_CellWall();
        get_IMemb(); 
    }
    else if (!OMemb.exist && IMemb.exist && CellWall.exist) //Checks if bacteria is G+
    {
        cout << "GRAM-POSITIVE BACTERIA CELL ENVELOPE DIAGRAM:\n";
        get_CellWall(); 
        get_IMemb();  
    } 
    else //catches any erroneous inputs (if bacteria, for some reason, is not G+ or G-)
    {
        cout << "Incomplete Cell Structure: Some membranes or components are not set.\n";
    }
}

