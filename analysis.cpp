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




