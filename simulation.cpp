#include "simulation.h"
#include "zone.h"
#include <vector>
#include <stdexcept>
#include <string>
#include <iostream>

#include <memory>

using namespace std;


config::config()
{
    layout = "";
    limit = -1;
    rate = -1;
    timestep = -1;

};






/************************************************************************************************************************************************************************************************/


position::position()
{
    row = -1;
    col = -1;    
};



// This function will return the x,y coordinate of the largest value. If the value is 0 or the type does not exist, it will return negative.
position largest(const vector<vector<zone*>>& grid, const string& type)
{
    position cell;
    int largest = 0;

    for (size_t row = 0; row < grid.size(); row++)
    {
        for (size_t col = 0; col < grid.at(row).size(); col++)
        {
            if ( grid.at(row).at(col)->type == type )
            {
                if ((grid.at(row).at(col)->getPopulation() > 0 )&& (grid.at(row).at(col)->getPopulation() > largest))
                {
                    cell.row = row;
                    cell.col = col;
                    largest = grid.at(row).at(col)->getPopulation();
                }
            }
        }
    }

    return cell;

}

unique_ptr<zone> available(const vector<vector<zone*>>& grid, const string& type)
{
    unique_ptr<zone> total = nullptr;
    //total->type = type;
    for (vector<vector<zone*>>::const_iterator row = grid.begin(); row != grid.end(); row++)
    {
        for (vector<zone*>::const_iterator cell = row->begin(); cell != row->end(); cell++)
        { 
            if ((*cell)->type == type)
            {   
                // The following condition can be used but unnecessary as operator + handles null cases during overloading
                // However, total must be after (*cell) as total will have cell's derived class
                // if (total == nullptr) {total = (*cell)->clone();}

                total = *(*cell) + total;

            }

        }
    }

    if (total == nullptr)
    {
        total = make_unique<zone>();
    }

    return total;
}

// This function will return the total values of the adjacent cells from a given position
unique_ptr<zone> adjacent(const vector<vector<zone*>>& grid, const position& cell, const string& type)
{
    unique_ptr<zone> adjacentCell = nullptr;


    for (int row = (cell.row - 1); row <= (cell.row + 1); row++)
    {
        if ((row < 0) || (row > ( static_cast<int>(grid.size())-1 ))) {continue;}
        
        for (int col = (cell.col - 1); col <= (cell.col + 1); col++)
        {
            if ((col < 0) || ( col > (static_cast<int>(grid.at(row).size())-1) ) ) {continue;}

            if ((row == cell.row )&& (col == cell.col)){continue;}

            if (grid.at(row).at(col)->type == type)
            {
                adjacentCell = *(grid.at(row).at(col)) + adjacentCell;
            }

        }
    }

    if (adjacentCell == nullptr)
    {
        adjacentCell = make_unique<zone>();
    }

    return adjacentCell;
}


// This function will return the x,y coordinate of the value with largest adjacent population. If the value is 0 or the type does not exist, it will return negative.
position largestAdjacent(const vector<vector<zone*>>& grid, const string& type)
{
    position cell, largestCell;
    int population = 0;
    unique_ptr<zone> largestAdjacent = nullptr;

    for (size_t row = 0; row < grid.size(); row++)
    {
        cell.row = row;

        for (size_t col = 0; col < grid.at(row).size(); col++)
        {   
            cell.col = col;

            if (grid.at(row).at(col)->type == type)
            {
                largestAdjacent = adjacent(grid, cell, type);

                if (largestAdjacent != nullptr && largestAdjacent->getPopulation() > population)
                {
                    largestCell = cell;
                }

            }

        }
    }

    return largestCell;


}

// This function will update the pollution of adjacent cells for a given position
void updatePollution(vector<vector<zone*>>& grid, const position& cell)
{   
    int pollution = grid.at(cell.row).at(cell.col)->pollution;

    for (int row = (cell.row - 1); row <= (cell.row + 1); row++)
    {
        if ((row < 0) || (row > (static_cast<int>(grid.size())-1) )) {continue;}
        
        for (int col = (cell.col - 1); col <= (cell.col + 1); col++)
        {
            if ((col < 0) || ( col > (static_cast<int>(grid.at(row).size())-1) ) ) {continue;}

            if ((row == cell.row) && (col == cell.col)){continue;}

            grid.at(row).at(col)->pollution = pollution -1;

            if (grid.at(row).at(col)->pollution < 0) {grid.at(row).at(col)->pollution = 0;}

        }
    }

    return;

}

// It willl update the values for available zones
void updateAvailableZone(vector<vector<zone*>>& grid, const unique_ptr<zone>& cell, const string& type)
{

    for (size_t row = 0; row < grid.size(); row++)
    {

        for (size_t col = 0; col < grid.at(row).size(); col++)
        {   
            if ((cell->getPopulation() == 0) && (cell->pollution == 0) && (cell->getGoods() == 0) && (cell->getJob() == 0)) {return;}


            if (grid.at(row).at(col)->type == type)
            {

                if (grid.at(row).at(col)->getPopulation() + cell->getPopulation() < 0)
                {
    
                    cell->setPopulation(cell->getPopulation() + grid.at(row).at(col)->getPopulation());
                    grid.at(row).at(col)->setPopulation(0);
                }

                else
                {
                    grid.at(row).at(col)->setPopulation(grid.at(row).at(col)->getPopulation() + cell->getPopulation());
                    cell->setPopulation(0);

                }
                ///////////////////////////////////////////////////////////////


                if (grid.at(row).at(col)->pollution + cell->pollution < 0)
                {
    
                    cell->pollution = cell->pollution + grid.at(row).at(col)->pollution;
                    grid.at(row).at(col)->pollution = 0;
                }
                
                else
                {
                    grid.at(row).at(col)->pollution = grid.at(row).at(col)->pollution + cell->pollution;
                    cell->pollution = 0;

                }
                ///////////////////////////////////////////////////////////////////


                if (grid.at(row).at(col)->getGoods() + cell->getGoods() < 0)
                {
    
                    cell->setGoods(cell->getGoods() + grid.at(row).at(col)->getGoods());
                    grid.at(row).at(col)->setGoods(0);
                }
                
                else
                {
                    grid.at(row).at(col)->setGoods( grid.at(row).at(col)->getGoods() + cell->getGoods());
                    cell->setGoods(0);

                }
                ///////////////////////////////////////////////////////////////////



                if (grid.at(row).at(col)->getJob() + cell->getJob() < 0)
                {
    
                    cell->setJob( cell->getJob() + grid.at(row).at(col)->getJob());
                    grid.at(row).at(col)->setJob(0);
                }
                
                else
                {
                    grid.at(row).at(col)->setJob(grid.at(row).at(col)->getJob() + cell->getJob());
                    cell->setJob(0);

                }
                ///////////////////////////////////////////////



            }

        }
    }

    return;

}

// This function will return the total values of and adjacent region for a given position
unique_ptr<zone> selectRegion(const vector<vector<zone*>>& grid, const position& cell, const string& type)
{

    unique_ptr<zone> adjacentCell = nullptr;



    for (int row = (cell.row - 1); row <= (cell.row + 1); row++)
    {
        if ((row < 0) || (row > ( static_cast<int>(grid.size())-1 ))) {continue;}
        
        for (int col = (cell.col - 1); col <= (cell.col + 1); col++)
        {
            if ((col < 0) || ( col > (static_cast<int>(grid.at(row).size())-1) ) ) {continue;}

            if (grid.at(row).at(col)->type == type)
            {
                adjacentCell = *(grid.at(row).at(col)) + adjacentCell;
            }

        }
    }

    if (adjacentCell == nullptr)
    {
        adjacentCell = make_unique<zone>();
    }

    return adjacentCell;


}


// This function is to capitalize a given string
string capitalizeString(const string text)
{
    string value = text;

    for (unsigned long int i = 0; i < text.length(); i++)
    {
        value[i] = toupper(text[i]);
    }

    return value;
}

string whiteSpaceString(const string text)
{
    string value = text;

    for (unsigned long int i = 0; i < text.length(); i++)
    {
        if (isspace(value[i]) || value[i] == '\0') {value[i] = ' ';}
    }

    return value;
}



unique_ptr<zone> selectRegion(const vector<vector<zone*>>& grid, const position& cell, const string& type, const int& radius)
{
    unique_ptr<zone> adjacentCell = nullptr;



    for (int row = (cell.row - radius); row <= (cell.row + radius); row++)
    {
        if ((row < 0) || (row > ( static_cast<int>(grid.size())-1 ))) {continue;}
        
        for (int col = (cell.col - radius); col <= (cell.col + radius); col++)
        {
            if ((col < 0) || ( col > (static_cast<int>(grid.at(row).size())-1) ) ) {continue;}

            if (grid.at(row).at(col)->type == type)
            {
                adjacentCell = *(grid.at(row).at(col)) + adjacentCell;
            }

        }
    }

    if (adjacentCell == nullptr)
    {
        adjacentCell = make_unique<zone>();
    }

    return adjacentCell;

}