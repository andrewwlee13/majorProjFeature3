#include "gogurt.h"

// clang++ -std=c++17 -o gogurt maingogurt.cpp gogurt.cpp && ./gogurt

int main(){
    srand(time(0));

    cout << "Gogurt - Two competing pathways\n\n"
         << "    S --Ea--> I --Eb--> P\n"
         << "    S --Ec--> Q --Ed--> R\n\n"
         << "30 S, one of each enzyme. Binding after contact uses affinity (0 to 1).\n"
         << "Press Space to step, d to toggle detailed IDs, or q to quit.\n\n";

    double affEa, affEb, affEc, affEd;
    cout << "Ea affinity (0 to 1): ";
    cin >> affEa;
    while(affEa < 0.0 || affEa > 1.0){
        cout << "enter a number from 0 to 1: ";
        cin >> affEa;
    }
    cout << "Eb affinity (0 to 1): ";
    cin >> affEb;
    while(affEb < 0.0 || affEb > 1.0){
        cout << "enter a number from 0 to 1: ";
        cin >> affEb;
    }
    cout << "Ec affinity (0 to 1): ";
    cin >> affEc;
    while(affEc < 0.0 || affEc > 1.0){
        cout << "enter a number from 0 to 1: ";
        cin >> affEc;
    }
    cout << "Ed affinity (0 to 1): ";
    cin >> affEd;
    while(affEd < 0.0 || affEd > 1.0){
        cout << "enter a number from 0 to 1: ";
        cin >> affEd;
    }
    cin.ignore(10000, '\n');

    Molecule* M[MSIZE] = {};
    Enzyme* E[ESIZE] = {};

    Molecule m1("m1", "S", M, MSIZE);
    Molecule m2("m2", "S", M, MSIZE);
    Molecule m3("m3", "S", M, MSIZE);
    Molecule m4("m4", "S", M, MSIZE);
    Molecule m5("m5", "S", M, MSIZE);
    Molecule m6("m6", "S", M, MSIZE);
    Molecule m7("m7", "S", M, MSIZE);
    Molecule m8("m8", "S", M, MSIZE);
    Molecule m9("m9", "S", M, MSIZE);
    Molecule m10("m10", "S", M, MSIZE);
    Molecule m11("m11", "S", M, MSIZE);
    Molecule m12("m12", "S", M, MSIZE);
    Molecule m13("m13", "S", M, MSIZE);
    Molecule m14("m14", "S", M, MSIZE);
    Molecule m15("m15", "S", M, MSIZE);
    Molecule m16("m16", "S", M, MSIZE);
    Molecule m17("m17", "S", M, MSIZE);
    Molecule m18("m18", "S", M, MSIZE);
    Molecule m19("m19", "S", M, MSIZE);
    Molecule m20("m20", "S", M, MSIZE);
    Molecule m21("m21", "S", M, MSIZE);
    Molecule m22("m22", "S", M, MSIZE);
    Molecule m23("m23", "S", M, MSIZE);
    Molecule m24("m24", "S", M, MSIZE);
    Molecule m25("m25", "S", M, MSIZE);
    Molecule m26("m26", "S", M, MSIZE);
    Molecule m27("m27", "S", M, MSIZE);
    Molecule m28("m28", "S", M, MSIZE);
    Molecule m29("m29", "S", M, MSIZE);
    Molecule m30("m30", "S", M, MSIZE);

    Ea ea1(1, E, ESIZE, affEa);
    Eb eb1(2, E, ESIZE, affEb);
    Ec ec1(3, E, ESIZE, affEc);
    Ed ed1(4, E, ESIZE, affEd);

    placeObjects(M, MSIZE, E, ESIZE, ROWS, COLS);

    StepInput input;
    int step = 0;
    bool detailed = false;
    printState(step, M, MSIZE, E, ESIZE, detailed, ROWS, COLS);
    char key;
    while(cin.get(key)){
        if(key == 'q' || key == '\x03' || key == '\x04'){
            break;
        }
        if(key == ' '){
            F(M, MSIZE, E, ESIZE, ROWS, COLS);
            step++;
            printState(step, M, MSIZE, E, ESIZE, detailed, ROWS, COLS);
        }
        if(key == 'd' || key == 'D'){
            detailed = !detailed;
            printState(step, M, MSIZE, E, ESIZE, detailed, ROWS, COLS);
        }
    }

    return 0;
}
