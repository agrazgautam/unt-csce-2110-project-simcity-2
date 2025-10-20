
#ifndef SIMULATION
#define SIMULATION


#include "zone.h"

#include <string>
#include <vector>

// Implementing unique_ptr for automatic memory deletion for certian cases
#include <memory>

using namespace std;

// This is the config class which stores the basic simulation configuration data.

class config
{
    public:

        config();
        string layout;
        int limit;
        int rate;
        int timestep;

};



/**********************************************************************************************************************************************************/


struct position
{   
    position();
    int row, col;
};


position largest(const vector<vector<zone*>>& grid, const string& type); // It will return the position of the first largest value.


unique_ptr<zone> available(const vector<vector<zone*>>& grid, const string& type);


unique_ptr<zone> adjacent(const vector<vector<zone*>>& grid, const position& cell, const string& type);

unique_ptr<zone> selectRegion(const vector<vector<zone*>>& grid, const position& cell, const string& type);

position largestAdjacent(const vector<vector<zone*>>& grid, const string& type); // Returns the position of the largest adjacent total population


void updatePollution(vector<vector<zone*>>& grid, const position& cell);

void updateAvailableZone(vector<vector<zone*>>& grid, const unique_ptr<zone>& cell, const string& type);

string capitalizeString(const string text);

string whiteSpaceString(const string text);

unique_ptr<zone> selectRegion(const vector<vector<zone*>>& grid, const position& cell, const string& type, const int& radius);

#endif