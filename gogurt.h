# ifndef GOGURT_H
# define GOGURT_H

#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include <termios.h>
#include <unistd.h>
using namespace std;

const int COLS = 8;
const int ROWS = 6;
const int MSIZE = 30;
const int ESIZE = 4;
const int CELL = 5;  // four characters for Ea:S, plus a space
const int CELL_DETAIL = 7;  // six characters for Ea:S20, plus a space

class Molecule{
    private:
        const string mID;
        string mSpecies;
        Molecule* mptr = this;
        bool mBound = false;
        string mBindingPartner = "";
        bool mInCytosol = true;
        int x = 0;
        int y = 0;

        static int mCount;

        void f();
        void fAlt();
        void move(bool occupied[ROWS][COLS], int rows, int cols);

        friend class Enzyme;

    public:
        Molecule(string mid, string msp, Molecule* m[], int Msize);
        ~Molecule();

        string getmID() const;
        string getmSpecies() const;
        int getmCount();
        bool getmBound();
        string getmBindingPartner();
        bool getmInCytosol();
        int getX() const;
        int getY() const;
        void setPosition(int newX, int newY);
        void f(bool occupied[ROWS][COLS], int rows, int cols);

        void setmBoundTrue();
        void setmBoundFalse();
        void setmBindingPartner(string oid);
        void removemBindingPartner();
        void diffuseToCytosol();
        void diffuseOutCytosol();
};

class Enzyme{
    private:
        const string eID;
        Molecule* substrate = nullptr;
        Enzyme* eptr = this;
        static int eCount;
        const string cognateSubstrate;
        const string eSpecies;
        double affinity;
        int x = 0;
        int y = 0;

    public:
        Enzyme(int eid, string cs, Enzyme* e[], int size, string esp, double aff);
        ~Enzyme();

        const string& geteID() const;
        const string& geteSpecies() const;
        double getAffinity() const;
        const Molecule* getSubstrate() const;
        int getX() const;
        int getY() const;
        void setPosition(int newX, int newY);

        bool substrateEmpty();
        bool isNextTo(const Molecule& molecule) const;
        Molecule* searchM(Molecule* M[], int size);
        void bind(Molecule* Mi);
        void transformMolecule();
        void unbind();
        void ef(Molecule* M[], int size);
};

class Ea: public Enzyme{
    public:
        Ea(int eid, Enzyme* e[], int size, double aff);
        ~Ea();
};

class Eb: public Enzyme{
    public:
        Eb(int eid, Enzyme* e[], int size, double aff);
        ~Eb();
};

class Ec: public Enzyme{
    public:
        Ec(int eid, Enzyme* e[], int size, double aff);
        ~Ec();
};

class Ed: public Enzyme{
    public:
        Ed(int eid, Enzyme* e[], int size, double aff);
        ~Ed();
};

void diffuseMolecules(Molecule* m[], int size);
void shuffleE(Enzyme* e[], int eSize);
void shuffleM(Molecule* m[], int mSize);
void fillOccupancy(Molecule* m[], int mSize, Enzyme* e[], int eSize,
                   bool occupied[ROWS][COLS], int rows, int cols);
void placeObjects(Molecule* m[], int mSize, Enzyme* e[], int eSize, int rows, int cols);
void F(Molecule* m[], int mSize, Enzyme* e[], int eSize, int rows, int cols);  // shuffles local copies; M and E are unchanged
void printState(int step, Molecule* M[], int mSize, Enzyme* E[], int eSize,
                bool detailed, int rows, int cols);

class StepInput{
    private:
        termios saved{};
        bool active = false;

    public:
        StepInput();
        ~StepInput();
};

#endif
