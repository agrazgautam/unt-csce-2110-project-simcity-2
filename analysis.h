#ifndef ANALYSIS
#define ANALYSIS

#include "simulation.h"
#include "zone.h"
#include "commercial.h"
#include "residential.h"
#include "industrial.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cctype>


// Analysis
using namespace std;


void menuOptions(const vector<vector<zone*>>& grid); // This is to print the menu

void analyzeSpecificRegion(const vector<vector<zone*>>& grid);

void analysisMenu(const vector<vector<zone*>>& grid);



#endif