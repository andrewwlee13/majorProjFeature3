#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include <cerrno>
#include <climits>
#include <exception>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <memory>
#include <random>
#include <sstream>
#include <system_error>
#include <vector>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>
#include "background-song.h"
#include "movement-sounds.h"
using namespace std;

// goal: rn is to make an enzyme parent class -> done!
// goal: create an mInCytosol bool variable. Binding will call pullFromCytosol(), but unbinding will not call this, there will be a seperate function. This way e1.f() can take m1-S and e2.f() will have to resepect that, but when e1.f() unbinds m1-I, e2.f() can't immediatley take it within the same time step, now this may not may seem like an unecessary waiting period in real time / computational time, but in simulation time this is reasonable

// clang++ -std=c++17 -fobjc-arc danimalg.cpp background-song.mm \
  -framework AudioToolbox -framework AVFoundation -framework Foundation -o danimalg && ./danimalg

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

        void f(){
            // if(mBound == false){return;} 
            if(mSpecies == "S")
                {mSpecies = "I";} 

            else if(mSpecies == "I")
                {mSpecies = "P";}
        
            else
                {mSpecies = "P";};
        };

        bool move(vector<vector<bool>>& occupied){
            int nextX = x;
            int nextY = y;
            switch(rand() % 5){
                case 0: nextY--; break;
                case 1: nextY++; break;
                case 2: nextX--; break;
                case 3: nextX++; break;
                default: return false;  // Stay in place.
            }
            if(nextX < 0 || nextY < 0 || nextY >= static_cast<int>(occupied.size()) ||
               nextX >= static_cast<int>(occupied[nextY].size()) || occupied[nextY][nextX]){
                return false;
            }

            // Later molecules in this step see the new position immediately.
            occupied[y][x] = false;
            setPosition(nextX, nextY);
            occupied[y][x] = true;
            return true;
        }

        //alternative formatting
            /*
            void f(){
                if (mBound == true){
                    if(mSpecies == "S"){
                        mSpecies = "I";
                    } else if(mSpecies == "I"){
                        mSpecies = "P";
                    } else {
                        mSpecies = "P";
                };
            };
            */

        friend class Enzyme;

    public: 
       // constructor and destructor    
            Molecule(string mid, string msp, Molecule* m[], int Msize): mID(mid) {
                if(msp!="S" && msp!="I" && msp!="P"){
                    throw invalid_argument("species must be S, I, or P");
                };
                mSpecies = msp;
                m[mCount] = mptr;
                mCount++;
            }
            ~Molecule(){}

        

      // getters
        string getmID() const{
            return mID;}

        string getmSpecies() const{
            return mSpecies;}

        int getmCount(){ 
            return mCount;}

        bool getmBound(){
            return mBound;}

        string getmBindingPartner(){
            return mBindingPartner;}

        bool getmInCytosol(){
            return mInCytosol;}

        int getX() const{
            return x;}

        int getY() const{
            return y;}

        void setPosition(int newX, int newY){
            x = newX;
            y = newY;
        }

        // This overload moves a free molecule; f() above changes its species.
        bool f(vector<vector<bool>>& occupied){
            if(!mBound && mInCytosol){
                return move(occupied);
            }
            return false;
        }

        string getmInfo(){
            string boundStr;
            if(mBound){
                boundStr = "bound";
            } else {
                boundStr = "unbound";
            }
            return mID + "-" + mSpecies + "-" + boundStr;
        }

      // setters
        void setmBoundTrue(){
            mBound = true;}

        void setmBoundFalse(){
            mBound = false;}

        void setmBindingPartner(string oid){
            mBindingPartner = oid;}

        void removemBindingPartner(){
            mBindingPartner = "";}

        void diffuseToCytosol(){
            mInCytosol = true;
        }

        void diffuseOutCytosol(){
            mInCytosol = false;
        }
            

     // printers
        void printmID() { 
            cout << "\n" << getmID() << endl;}

        void printmSpecies() { 
            cout << "\n" << getmSpecies() << endl;}

        void printmCount(){ 
            cout << "\n" << getmCount() << endl;}

        void printmBound(){
            if(getmBound()){
                cout << "\n" << "bound" << endl;
            } else {
                cout << "\n" << "unbound" << endl;
            }
        }

};



    // M printers
        void printM(Molecule* m[], int size) {
            cout << "\n" << "M" << " = {";

            for (int i = 0; i < size - 1; i++) {
                cout << m[i] << ", ";};

            cout << m[size - 1] << "}" << "\n" << endl;
        }

        void printMid(Molecule* m[], int size) {
                cout << "\n" << "M" << " = {";
            
                for (int i = 0; i < size - 1; i++) {
                    if(m[i] != nullptr){
                        cout << (*(m[i])).getmID() << ", ";
                    } else { 
                        cout << 0 << ", ";
                    };
                }
            
                if(m[size - 1] != nullptr){
                    cout << (*(m[size - 1])).getmID() << "}" << "\n" << endl;
                } else { 
                    cout << 0 << "}" << "\n" << endl;
                };
        }

        void printMidspec(Molecule* m[], int size) {
                cout << "\n" << "M" << " = {";
            
                for (int i = 0; i < size - 1; i++) {
                    if(m[i] != nullptr){
                        cout << (*(m[i])).getmID() << "-" << (*(m[i])).getmSpecies() << ", ";
                    } else { 
                        cout << 0 << ", ";
                    };
                }
            
                if(m[size - 1] != nullptr){
                    cout << (*(m[size - 1])).getmID() << "-" << (*(m[size - 1])).getmSpecies() << "}" << "\n" << endl;
                } else { 
                    cout << 0 << "}" << "\n" << endl;
                };
        }

        void printMidspecbound(Molecule* m[], int size) {
            
            cout << "\n" << "M" << " = {";
            if(size == 0){
                cout << "}" << "\n" << endl;
                return;
            }
        
            for (int i = 0; i < size - 1; i++) {
                if(m[i] != nullptr){
                    // cout << (*(m[i])).getmID() << (*(m[i])).getmSpecies();
                    cout << (*(m[i])).getmID() << "-" << (*(m[i])).getmSpecies();
                    if((*(m[i])).getmBound() == true){
                        cout << "<-" << (*(m[i])).getmBindingPartner()<< ", ";
                    } else if((*(m[i])).getmBound() == false){
                        cout << ", ";
                    }
                } else { 
                    cout << 0 << ", ";
                };
        }
    
        if(m[size - 1] != nullptr){
            cout << (*(m[size - 1])).getmID() << "-" << (*(m[size - 1])).getmSpecies(); // can change "." back to "-" if you would like
            if((*(m[size - 1])).getmBound() == true){
                cout << "<-" << (*(m[size-1])).getmBindingPartner()<< "}" << endl;
            } else {
                cout << "}" << "\n" << endl;
            }
        } else { 
            cout << 0 << "}" << "\n" << endl;
        };

    }
     

int Molecule::mCount = 0;

class Enzyme{
    private: 
    const string eID;
    Molecule* substrate = nullptr;
    Enzyme* eptr = this;
    static int eCount;
    const string cognateSubstrate;
    const string eSpecies;
    int x = 0;
    int y = 0;


    public:
     //constructor and destructor
            Enzyme(int eid, string cs, Enzyme* e[], int size, string esp): eID(esp+to_string(eid)), cognateSubstrate(cs), eSpecies(esp){
                e[eCount] = eptr;
                eCount++;
            }
            ~Enzyme(){}

        const string& geteID() const{
            return eID;
        }

        const string& geteSpecies() const{
            return eSpecies;
        }

        const Molecule* getSubstrate() const{
            return substrate;
        }

        int getX() const{
            return x;}

        int getY() const{
            return y;}

        void setPosition(int newX, int newY){
            x = newX;
            y = newY;
        }

    // transition functions
        bool substrateEmpty(){
            if(substrate == nullptr){   // check that there's no substrate
                return true;          
            } else { return false; };
        }

        bool isNextTo(const Molecule& molecule) const{
            int xDistance = abs(x - molecule.getX());
            int yDistance = abs(y - molecule.getY());
            return (xDistance == 1 && yDistance == 0) ||
                   (xDistance == 0 && yDistance == 1);
        }

        Molecule* searchM(Molecule* M[], int size){
            for(int i = 0; i < size; i++){
                if( M[i] != nullptr && (*M[i]).getmSpecies() == cognateSubstrate &&
                    !(*M[i]).getmBound() && (*M[i]).getmInCytosol() == true &&
                    isNextTo(*M[i])) {
                    (*M[i]).diffuseOutCytosol();
                    return M[i];
                } // cursor adds a nullptr check M[i] != nullptr &&
            }
            
            return nullptr;
        }
        
    
        void bind(Molecule* Mi){
            if((*Mi).getmBound() == false){ // double check redundant with searchM 
                (*Mi).setmBoundTrue();
                (*Mi).setmBindingPartner(this->eID);
                substrate = Mi;
                
            };

        } 

        void transformMolecule(){
            (*substrate).f();    // simply call the molecule's transition function
        }

        void unbind(){
            Molecule* Mi = substrate;            // stop calling Mi the substrate
            (*Mi).setmBoundFalse();             // change the actual object to unbound
            (*Mi).removemBindingPartner();     // change the binding partner to empty string
            substrate = nullptr;              // reset the enzyme's substrate
        }
        
        void ef(Molecule* M[], int size){ 

            if(substrateEmpty() == true){            // if there is no substrate
                Molecule* Mi = searchM(M,size);     // search for a substrate in M
                if(Mi == nullptr){return;};     // searchM() returns nullptr when nothing is free; bind() would dereference it
                bind(Mi);                         // bind the selected molecule 
                return;                          // terminate the transition fxn post binding

            } else if(substrateEmpty() == false){       // if this is false then there's a substrate
                    if((*substrate).getmSpecies() == cognateSubstrate){ // if it's starting material / unreacted then
                        transformMolecule(); // transform the starting material
                        return;             // exit the function
                    } 
                    else if( (*substrate).getmSpecies() != cognateSubstrate) { // if not the starting material
                    unbind();             // then it is the end product, the rxn done -> unbind
                    Molecule* Mi = searchM(M,size);     // search for a substrate in M
                    if(Mi == nullptr){return;};     // searchM() returns nullptr when nothing is free; bind() would dereference it
                    bind(Mi);                         // bind the selected molecule 
                    return;  
                    };
            };
        }
        

};

int Enzyme::eCount = 0;

class Ea: public Enzyme{
    public:
    Ea(int eid, Enzyme* e[], int size): Enzyme(eid, "S", e, size, "Ea"){}
    ~Ea(){}
};

class Eb: public Enzyme{
    public:
    Eb(int eid, Enzyme* e[], int size): Enzyme(eid, "I", e, size, "Eb"){} // child constructor takes in arguments and decides where to put them in the parent constructor
    ~Eb(){}
};

void diffuseMolecules(Molecule* m[], int size){
    for(int i = 0; i < size; i++){
        if(m[i] != nullptr && (*m[i]).getmBound() == false){
            (*m[i]).diffuseToCytosol();
        };
    };
}

void shuffleE(Enzyme* barr[], int bCount){
    for(int i = 0; i < bCount; i++){
        int j = i + (rand() % (bCount - i));
        Enzyme* temp = barr[i];
        barr[i] = barr[j];
        barr[j] = temp;
    }
}

void shuffleM(Molecule* barr[], int bCount){
    for(int i = 0; i < bCount; i++){
        int j = i + (rand() % (bCount - i));
        Molecule* temp = barr[i];
        barr[i] = barr[j];
        barr[j] = temp;
    }
}

// void F(Molecule* m[], int size, Ea& ea1, Eb& eb2){      // soon this will need to take E as well bc we can't hardcode all the enzymes transition functions
//         ea1.ef(m,size);
//         eb2.ef(m,size);
//         diffuseMolecules(m,size);
// }

struct GridLayout{
    int columns;
    int rows;
    int cellWidth;
};

vector<vector<bool>> makeOccupancy(Molecule* m[], int size, Enzyme* e[], int eSize,
                                  const GridLayout& grid){
    vector<vector<bool>> occupied(grid.rows, vector<bool>(grid.columns, false));
    // Include bound molecules: their last free cells are reserved for release.
    for(int i = 0; i < size; i++){
        if(m[i] != nullptr){
            occupied[m[i]->getY()][m[i]->getX()] = true;
        }
    }
    for(int i = 0; i < eSize; i++){
        if(e[i] != nullptr){
            occupied[e[i]->getY()][e[i]->getX()] = true;
        }
    }
    return occupied;
}

int movementRounds(double temperature){
    int rounds = static_cast<int>(temperature);
    double extraChance = temperature - rounds;
    // At 2.5, for example, try two moves with a 50% chance of a third.
    if(extraChance > 0 && rand() / (RAND_MAX + 1.0) < extraChance){
        rounds++;
    }
    return rounds;
}

void F(Molecule* m[], int size, Enzyme* e[], int eSize, const GridLayout& grid,
       double temperature, MovementSounds* movementSound){
        int eCount = 0;
        while(eCount < eSize && e[eCount] != nullptr){
            eCount++;
        }
        // shuffleE(e, eCount);
        // Copy the pointer lists so the originals keep their order.
        vector<Enzyme*> order(eSize);
        for(int i = 0; i < eSize; i++){
            order[i] = e[i];
        }
        shuffleE(order.data(), eCount);
        int nM = 0;
        while(nM < size && m[nM] != nullptr){
            nM++;
        }
        vector<Molecule*> mOrder(size);
        for(int i = 0; i < size; i++){
            mOrder[i] = m[i];
        }
        shuffleM(mOrder.data(), nM);

        // Move free molecules first, then let enzymes search the new positions.
        vector<vector<bool>> occupied = makeOccupancy(m, size, e, eSize, grid);
        int rounds = movementRounds(temperature);
        for(int round = 0; round < rounds; round++){
            for(int i = 0; i < size; i++){
                if(mOrder[i] != nullptr){
                    bool moved = mOrder[i]->f(occupied);
                    if(moved && movementSound != nullptr){
                        movementSound->record(mOrder[i]->getmSpecies());
                    }
                }
            }
        }
        for(int i = 0; i < eCount; i++){
            // (*order[i]).ef(m, size);
            (*order[i]).ef(mOrder.data(), size);
        }
        // Newly unbound molecules become available only after all enzymes act.
        diffuseMolecules(m,size);
}

// the child constructor runs the parent constructor, you don't input cs as an argument, it's hardcoded for the class definition.
// the parent constructor gives you the option to specify cs, but we'll never be running the parent function

// purpose: 

/*
*/
    
bool readCount(const char* species, int& count){
    string line;
    while(true){
        cout << "Starting " << species << " count: " << flush;
        if(!getline(cin, line)){
            return false;
        }

        istringstream input(line);
        char extra;
        if((input >> count) && count >= 0 && !(input >> extra)){
            return true;
        }
        cout << "Enter a nonnegative whole number." << endl;
    }
}

bool readTemperature(double& temperature){
    const int maxTemperature = 10;
    string line;
    while(true){
        cout << "Temperature (0-" << maxTemperature << " simulation units; 1 = original speed): " << flush;
        if(!getline(cin, line)){
            return false;
        }

        istringstream input(line);
        char extra;
        if((input >> temperature) && temperature >= 0 && temperature <= maxTemperature &&
           !(input >> extra)){
            return true;
        }
        cout << "Enter a temperature from 0 to " << maxTemperature << "." << endl;
    }
}

bool readLabelMode(bool& showIDs){
    string line;
    while(true){
        cout << "Labels: 1 = detailed (Ea1:S3), 2 = species only (Ea:S): " << flush;
        if(!getline(cin, line)){
            return false;
        }

        istringstream input(line);
        char choice, extra;
        if((input >> choice) && (choice == '1' || choice == '2') && !(input >> extra)){
            showIDs = (choice == '1');
            return true;
        }
        cout << "Enter 1 or 2." << endl;
    }
}

enum class EnzymeStyle{
    Plain = 1, Ring, Diamond, Cup, Blob
};

bool readEnzymeStyle(EnzymeStyle& style){
    cout << "\nEnzyme display:\n"
         << "  1. Plain text   Ea:S\n"
         << "  2. Round ring   (Ea:S)\n"
         << "  3. Diamond      <Ea:S>\n"
         << "  4. Small cup    two lines, open at the top\n"
         << "  5. Full blob    original three-line outline\n";

    string line;
    while(true){
        cout << "Choose 1-5 [2]: " << flush;
        if(!getline(cin, line)){
            return false;
        }

        istringstream input(line);
        input >> ws;
        if(input.eof()){
            style = EnzymeStyle::Ring;
            return true;
        }

        int choice;
        char extra;
        if((input >> choice) && choice >= 1 && choice <= 5 && !(input >> extra)){
            style = static_cast<EnzymeStyle>(choice);
            return true;
        }
        cout << "Enter 1 through 5, or press Enter for the round ring.\n";
    }
}

enum class CountPlacement{
    Side = 1, Bottom, Hidden
};

bool readCountPlacement(CountPlacement& placement){
    cout << "\nSpecies counts (including bound molecules):\n"
         << "  1. Beside the grid (below it if the terminal is narrow)\n"
         << "  2. Below the grid\n"
         << "  3. Hide counts\n";

    string line;
    while(true){
        cout << "Choose 1-3 [2]: " << flush;
        if(!getline(cin, line)){
            return false;
        }

        istringstream input(line);
        input >> ws;
        if(input.eof()){
            placement = CountPlacement::Bottom;
            return true;
        }

        int choice;
        char extra;
        if((input >> choice) && choice >= 1 && choice <= 3 && !(input >> extra)){
            placement = static_cast<CountPlacement>(choice);
            return true;
        }
        cout << "Enter 1 through 3, or press Enter for counts below the grid.\n";
    }
}

bool readAudioMode(BackgroundSong& song, bool& useMoleculeSounds){
    cout << "\nAudio:\n"
         << "  1. Molecule noises\n"
         << "  2. Axel F-style arcade tune (one sound per step)\n"
         << "  3. Same arcade tune on autoplay (about 2:55 per loop)\n"
         << "  4. Actual recording from a file (one slice per step)\n"
         << "  5. Actual recording from a file (constant playback)\n";

    string line;
    while(true){
        cout << "Choose 1-5 [1]: " << flush;
        if(!getline(cin, line)){
            return false;
        }

        istringstream input(line);
        input >> ws;
        if(input.eof()){
            useMoleculeSounds = true;
            return true;
        }
        char choice, extra;
        if((input >> choice) && !(input >> extra)){
            if(choice == '1'){
                useMoleculeSounds = true;
                return true;
            }
            if(choice == '2' || choice == '3'){
                string error;
                useMoleculeSounds = !song.prepare(choice == '3', error);
                if(useMoleculeSounds){
                    cout << error << " Using molecule noises instead.\n";
                }
                return true;
            }
            if(choice == '4' || choice == '5'){
                cout << "Paste your audio file's path, or press Enter to go back: " << flush;
                string path;
                if(!getline(cin, path)){
                    return false;
                }
                if(path.empty()){
                    continue;
                }
                string error;
                if(song.prepareRecording(path, choice == '5', error)){
                    useMoleculeSounds = false;
                    return true;
                }
                cout << error << "\n";
                continue;
            }
        }
        cout << "Enter 1 through 5.\n";
    }
}

string moleculeLabel(const Molecule& molecule, bool showIDs){
    string label = molecule.getmSpecies();
    if(showIDs){
        // The program names molecules m1, m2, ...; S followed by m3's number is S3.
        string id = molecule.getmID();
        if(!id.empty() && id[0] == 'm'){
            label += id.substr(1);
        } else {
            label += id;
        }
    }
    return label;
}

string enzymeLabel(const Enzyme& enzyme, bool showIDs){
    string label;
    if(showIDs){
        label = enzyme.geteID();
    } else {
        label = enzyme.geteSpecies();
    }

    const Molecule* substrate = enzyme.getSubstrate();
    if(substrate != nullptr){
        label += ":" + moleculeLabel(*substrate, showIDs);
    }
    return label;
}

struct Position{
    int x;
    int y;
};

size_t terminalColumns(){
    winsize window{};
    if(isatty(STDOUT_FILENO) && ioctl(STDOUT_FILENO, TIOCGWINSZ, &window) == 0 &&
       window.ws_col > 0){
        return window.ws_col;
    }
    return 80;
}

GridLayout makeGridLayout(Molecule* M[], int size, Enzyme* E[], int eSize, bool showIDs){
    GridLayout grid{};
    grid.cellWidth = 6;  // Space for Ea:S and two outline characters.
    if(showIDs){
        grid.cellWidth += static_cast<int>(to_string(size).length() + to_string(eSize).length());
    }

    // Leave one space between columns, with no border on either side.
    size_t columnsThatFit = (terminalColumns() + 1) / (grid.cellWidth + 1);
    grid.columns = static_cast<int>(max<size_t>(1, min<size_t>(8, columnsThatFit)));
    size_t objectCount = static_cast<size_t>(size) + eSize;
    size_t rowCount = max<size_t>(3, (2 * objectCount + grid.columns - 1) / grid.columns);
    if(rowCount > INT_MAX){
        throw length_error("Too many rows for the grid.");
    }
    grid.rows = static_cast<int>(rowCount);

    vector<Position> cells;
    for(int y = 0; y < grid.rows; y++){
        for(int x = 0; x < grid.columns; x++){
            cells.push_back({x, y});
        }
    }

    // Take distinct cells from one shuffled list so nothing can overlap.
    // Use a separate generator so placement does not consume F's rand() draws.
    mt19937 placementRng{random_device{}()};
    shuffle(cells.begin(), cells.end(), placementRng);
    size_t nextCell = 0;
    for(int i = 0; i < size; i++){
        if(M[i] != nullptr){
            Position pos = cells[nextCell++];
            M[i]->setPosition(pos.x, pos.y);
        }
    }
    for(int i = 0; i < eSize; i++){
        if(E[i] != nullptr){
            Position pos = cells[nextCell++];
            E[i]->setPosition(pos.x, pos.y);
        }
    }
    return grid;
}

void writeFrame(ostream& out, const string& frame, bool addDivider){
    if(addDivider){
        out << "\n------------------------\n\n\n";
    }
    out << frame << flush;
}

struct DisplayCell{
    string label;
    bool isEnzyme = false;
};

string drawCellLine(const DisplayCell& cell, int width, int line, EnzymeStyle style){
    if(cell.label.empty()){
        return "";
    }

    int padding = width - static_cast<int>(cell.label.size());
    if(line != 0){
        if(!cell.isEnzyme){
            return "";
        }
        if(style == EnzymeStyle::Blob){
            string edge(width - 2, '-');
            return line < 0 ? "/" + edge + "\\" : "\\" + edge + "/";
        }
        if(style == EnzymeStyle::Cup){
            return string((padding - 2) / 2, ' ') + "\\" + string(cell.label.size(), '-') + "/";
        }
        return "";
    }

    if(!cell.isEnzyme || style == EnzymeStyle::Plain){
        return string(padding / 2, ' ') + cell.label;
    }
    padding -= 2;
    string indent(padding / 2, ' ');
    if(style == EnzymeStyle::Ring){
        return indent + "(" + cell.label + ")";
    }
    if(style == EnzymeStyle::Diamond){
        return indent + "<" + cell.label + ">";
    }
    if(style == EnzymeStyle::Cup){
        return indent + "|" + cell.label + "|";
    }
    return "|" + indent + cell.label + string(padding - padding / 2, ' ') + "|";
}

vector<string> speciesCountLabels(Molecule* M[], int size, Enzyme* E[], int eSize){
    int sCount = 0, iCount = 0, pCount = 0, eaCount = 0, ebCount = 0;
    // Bound molecules are still in M and count toward their current species.
    for(int i = 0; i < size; i++){
        if(M[i] != nullptr){
            string species = M[i]->getmSpecies();
            if(species == "S"){
                sCount++;
            } else if(species == "I"){
                iCount++;
            } else if(species == "P"){
                pCount++;
            }
        }
    }
    for(int i = 0; i < eSize; i++){
        if(E[i] != nullptr){
            if(E[i]->geteSpecies() == "Ea"){
                eaCount++;
            } else if(E[i]->geteSpecies() == "Eb"){
                ebCount++;
            }
        }
    }
    return {"S: " + to_string(sCount), "I: " + to_string(iCount), "P: " + to_string(pCount),
            "Ea: " + to_string(eaCount), "Eb: " + to_string(ebCount)};
}

void printState(size_t step, double temperature, Molecule* M[], int size, Enzyme* E[], int eSize,
                const GridLayout& grid, bool showIDs, EnzymeStyle style, CountPlacement countPlacement,
                bool redraw, ostream* savedFrames){
    ostringstream frame;
    frame << "t = " << step << "\nTemperature: " << temperature << "\n\nCytosol:\n\n\n";

    vector<string> countLines;
    if(countPlacement != CountPlacement::Hidden){
        countLines = speciesCountLabels(M, size, E, eSize);
    }
    int sidebarColumn = grid.columns * (grid.cellWidth + 1) + 1;
    size_t sidebarWidth = max<size_t>(6, 4 + to_string(max(size, eSize)).length());
    bool showSide = countPlacement == CountPlacement::Side &&
                    (!redraw || sidebarColumn + sidebarWidth <= terminalColumns());
    if(showSide){
        countLines.insert(countLines.begin(), "Counts");
    }
    size_t nextCountLine = 0;
    auto writeGridLine = [&](const string& line){
        if(showSide && nextCountLine < countLines.size()){
            frame << left << setw(sidebarColumn) << line << countLines[nextCountLine++];
        } else {
            frame << line;
        }
        frame << "\n";
    };

    vector<vector<DisplayCell>> cells(grid.rows, vector<DisplayCell>(grid.columns));
    // A bound molecule's home cell stays empty until the enzyme releases it.
    for(int i = 0; i < size; i++){
        if(M[i] != nullptr && !M[i]->getmBound()){
            cells[M[i]->getY()][M[i]->getX()].label = moleculeLabel(*M[i], showIDs);
        }
    }
    for(int i = 0; i < eSize; i++){
        if(E[i] != nullptr){
            cells[E[i]->getY()][E[i]->getX()] = {enzymeLabel(*E[i], showIDs), true};
        }
    }
    // Line 0 holds labels; the cup adds a bottom, and the blob adds a top too.
    int firstLine = style == EnzymeStyle::Blob ? -1 : 0;
    int lastLine = (style == EnzymeStyle::Cup || style == EnzymeStyle::Blob) ? 1 : 0;
    for(int y = 0; y < grid.rows; y++){
        for(int line = firstLine; line <= lastLine; line++){
            int end = grid.columns;
            while(end > 0 && (line == 0 ? cells[y][end - 1].label.empty()
                                       : !cells[y][end - 1].isEnzyme)){
                end--;
            }
            ostringstream gridLine;
            for(int x = 0; x < end; x++){
                if(x + 1 < end){
                    gridLine << left << setw(grid.cellWidth + 1);
                }
                gridLine << drawCellLine(cells[y][x], grid.cellWidth, line, style);
            }
            writeGridLine(gridLine.str());
        }
        if(y + 1 < grid.rows){
            writeGridLine("");
        }
    }
    if(showSide){
        while(nextCountLine < countLines.size()){
            writeGridLine("");
        }
    } else if(countPlacement != CountPlacement::Hidden){
        frame << "\n\nCounts (including bound molecules):\n"
              << countLines[0] << "   " << countLines[1] << "   " << countLines[2] << "\n"
              << countLines[3] << "   " << countLines[4] << "\n";
    }
    frame << "\n\nSpace: advance one step. q: quit.\n\n";

    string frameText = frame.str();
    if(redraw){
        cout << "\x1b[2J\x1b[H";
    }
    writeFrame(cout, frameText, !redraw && step != 0);
    if(savedFrames != nullptr){
        writeFrame(*savedFrames, frameText, step != 0);
    }
}

class StepInput{
    private:
        termios saved{};
        bool active = false;

    public:
        StepInput(){
            if(!isatty(STDIN_FILENO)){
                return;
            }
            if(tcgetattr(STDIN_FILENO, &saved) == -1){
                throw system_error(errno, generic_category(), "reading terminal settings");
            }

            // Read Space without Enter, and handle Ctrl+C as a quit key.
            termios keys = saved;
            keys.c_lflag &= ~(ICANON | ECHO | ISIG);
            keys.c_cc[VMIN] = 1;
            keys.c_cc[VTIME] = 0;
            if(tcsetattr(STDIN_FILENO, TCSANOW, &keys) == -1){
                throw system_error(errno, generic_category(), "setting terminal mode");
            }
            active = true;
        }

        StepInput(const StepInput&) = delete;
        StepInput& operator=(const StepInput&) = delete;

        ~StepInput(){
            if(active){
                // Discard leftover simulation keystrokes on exit.
                tcsetattr(STDIN_FILENO, TCSAFLUSH, &saved);
            }
        }
};

int main(){
    try {
        srand(time(0));

        cout << "Danimal G - Simple metabolic pathway\n\n"
             << "    S --Ea (E1)--> I --Eb (E2)--> P\n"
             << "    S = substrate, I = intermediate, P = product\n\n"
             << "Choose an enzyme display style; free molecules are always plain labels.\n"
             << "Higher temperatures give free molecules more move attempts per step.\n"
             << "Fixed enzymes bind from neighboring cells that share an edge.\n"
             << "Choose molecule noises, a step-by-step tune, or autoplay.\n"
             << "Set counts and temperature, then press Space to step or q to quit.\n\n";

        int sCount, iCount, pCount, eaCount, ebCount;
        if(!readCount("S", sCount) || !readCount("I", iCount) ||
           !readCount("P", pCount) || !readCount("Ea", eaCount) ||
           !readCount("Eb", ebCount)){
            return 0;
        }

        // The original constructors and loops take int sizes.
        long long moleculeTotal = static_cast<long long>(sCount) + iCount + pCount;
        long long enzymeTotal = static_cast<long long>(eaCount) + ebCount;
        if(moleculeTotal > INT_MAX || enzymeTotal > INT_MAX){
            cerr << "Too many molecules or enzymes." << endl;
            return 1;
        }
        double temperature;
        bool showIDs;
        EnzymeStyle style;
        CountPlacement countPlacement;
        if(!readTemperature(temperature) || !readLabelMode(showIDs) ||
           !readEnzymeStyle(style) || !readCountPlacement(countPlacement)){
            return 0;
        }

        bool redraw = isatty(STDOUT_FILENO);
        bool useMoleculeSounds = redraw;
        BackgroundSong song;
        if(redraw && !readAudioMode(song, useMoleculeSounds)){
            return 0;
        }

        int size = static_cast<int>(moleculeTotal);
        int eSize = static_cast<int>(enzymeTotal);
        vector<Molecule*> M(size, nullptr);
        vector<Enzyme*> E(eSize, nullptr);

        // The constructors still fill M and E. These owners keep the objects alive.
        vector<unique_ptr<Molecule>> molecules;
        vector<unique_ptr<Ea>> eaEnzymes;
        vector<unique_ptr<Eb>> ebEnzymes;
        const string species[] = {"S", "I", "P"};
        const int counts[] = {sCount, iCount, pCount};
        for(int group = 0; group < 3; group++){
            for(int i = 0; i < counts[group]; i++){
                string id = "m" + to_string(molecules.size() + 1);
                molecules.push_back(make_unique<Molecule>(id, species[group], M.data(), size));
            }
        }
        for(int i = 0; i < eaCount; i++){
            eaEnzymes.push_back(make_unique<Ea>(i + 1, E.data(), eSize));
        }
        for(int i = 0; i < ebCount; i++){
            ebEnzymes.push_back(make_unique<Eb>(eaCount + i + 1, E.data(), eSize));
        }

        const GridLayout grid = makeGridLayout(M.data(), size, E.data(), eSize, showIDs);
        ofstream frames;
        if(redraw){
            // Piped output already carries every frame, so leave saving to tee.
            frames.open("frames.txt", ios::app);
            if(!frames){
                throw runtime_error("Could not open frames.txt.");
            }
            frames.exceptions(ios::failbit | ios::badbit);
            frames << "\n=== Danimal G run ===\n\n";
        }
        ostream* savedFrames = redraw ? &frames : nullptr;
        MovementSounds movementSounds;
        MovementSounds* movementSound = useMoleculeSounds ? &movementSounds : nullptr;

        StepInput input;
        size_t step = 0;
        printState(step, temperature, M.data(), size, E.data(), eSize,
                   grid, showIDs, style, countPlacement, redraw, savedFrames);
        char key;
        while(cin.get(key)){
            if(key == 'q' || key == '\x03' || key == '\x04'){
                break;
            }
            if(key == ' '){
                // F(M, size, ea1, eb2);
                F(M.data(), size, E.data(), eSize, grid, temperature, movementSound);
                step++;
                if(movementSound != nullptr){
                    movementSounds.play();
                } else {
                    song.playNextNote();
                }
                printState(step, temperature, M.data(), size, E.data(), eSize,
                           grid, showIDs, style, countPlacement, redraw, savedFrames);
            }
        }
    } catch(const exception& error){
        cerr << "Danimal G: " << error.what() << endl;
        return 1;
    }

    



    
    return 0;
}
        

