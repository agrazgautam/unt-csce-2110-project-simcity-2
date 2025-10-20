#include "analysis.h"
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
#include <thread>


using namespace std;

void menuOptions(const vector<vector<zone*>>& grid)
{
    
    int choice = 0;

    while(choice != 6)
    {
        cout << "Analysis Menu: " << endl << endl;

        cout << "1. Analyze a specific region with radius r" << endl
             << "2. Analyze n region(s) with radius r" << endl
             << "3. Analyze a specific zone" << endl
             << "4. Analyze a specific property" << endl
             << "5. Export the data" << endl
             << "6. Return to Main Menu" << endl << endl;


        cout << "Please enter your choice (1-6): ";



        while (!(cin >> choice)) // error handling when invalid input is given
            {
                cout << "Invalid input. Please try again with a number" << endl;
                cin.clear();
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            }
        
        if (choice < 1 || choice > 6)
        {
            cout << "Please enter a valid integer between 1 and 6. Try again." << endl;
        }

        switch (choice)
        {
        case 1:
            /* code */
            break;



        case 2:

            break;


        case 3:

            break;



        case 4:
            break;




        case 5:
            break;




        case 6:
            cout << "Returning to Main Menu..." << endl;
            break;
        
        
        default:
            break;
        }

        cout << endl;
    }


    return;
}


void analysisMenu(const vector<vector<zone*>>& grid)
{
    menuOptions(grid);
    return;
}


void analyzeSpecificRegion(const vector<vector<zone*>>& grid)
{
    position cell;

    int radius;

    bool condition = true;

    cout << "1. Analyze a specific region with radius r" << endl << endl;

    while (condition)
        {
        
            cout << "Please enter the X-Coordinate (Column): ";

            while (!(cin >> cell.col)) // error handling when invalid input is given
            {
                cout << "Invalid input. Please try again with a valid integer." << endl;
                cin.clear();
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            }

            cout << "Please enter the Y-Coordinate (Row): ";

            while (!(cin >> cell.row)) // error handling when invalid input is given
            {
                cout << "Invalid input. Please try again with a valid integer." << endl;
                cin.clear();
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            }

            if (cell.row < 0 || cell.col < 0) {cout << "Invalid input. Please enter a positive number." << endl; continue;}

            if ( cell.row > (static_cast<int>(grid.size())-1) || cell.col > (static_cast<int>(grid.at(0).size())-1))
            {
                cout << "Invalid input. Please enter a value X-Coordinate: 0-" << grid.at(0).size()-1 << " Y-Coordinate: 0-" << grid.size()-1 << endl;
                continue;
            }


            cout << "Please enter the radius of region to analyze. Analyzed region will be less than or equal to the radius (r > 0): ";
            while (!(cin >> radius))
            {
                cout << "Invalid input. Please try again with a valid integer." << endl;
                cin.clear();
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            }

            if (radius < 0)
            {
                cout << "Invalid input. Please enter a valid radius. r > 0" << endl;
                continue;
            }

            if (radius > (static_cast<int>(grid.size()))) {radius = static_cast<int>(grid.size());}


            cout << "Total Population of the Area: " << selectRegion(grid, cell, "C", radius)->getPopulation() + selectRegion(grid, cell, "I", radius)->getPopulation() + selectRegion(grid, cell, "R", radius)->getPopulation() << endl
                << "Commercial Population of the Area: " << selectRegion(grid, cell, "C", radius)->getPopulation() << endl
                << "Industrial Population of the Area: " << selectRegion(grid, cell, "I", radius)->getPopulation() << endl
                << "Residential Population of the Area: " << selectRegion(grid, cell, "R", radius)->getPopulation() << endl
                << "Total Pollution of the Area: " << selectRegion(grid, cell, "C", radius)->pollution + selectRegion(grid, cell, "I", radius)->pollution + selectRegion(grid, cell, "R", radius)->pollution + selectRegion(grid, cell, "-", radius)->pollution +
                selectRegion(grid, cell, "T", radius)->pollution + selectRegion(grid, cell, "#", radius)->pollution + selectRegion(grid, cell, "P", radius)->pollution + selectRegion(grid, cell, " ", radius)->pollution << endl
                << "Commercial Pollution of the Area: " << selectRegion(grid, cell, "C", radius)->pollution << endl
                << "Industrial Pollution of the Area: " << selectRegion(grid, cell, "I", radius)->pollution << endl
                << "Residential Pollution of the Area: " << selectRegion(grid, cell, "R", radius)->pollution << endl;

                cout << endl;


            condition = false;
            break;

        }
}