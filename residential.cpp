#include "zone.h"
#include "simulation.h"
#include "residential.h"
#include "industrial.h"
#include "commercial.h"

#include <vector>
#include <stdexcept>



residential::residential() : zone("R")
{
    population = 0;
    job = 0;
}

residential::~residential()
{

}

residential residential::operator+ (const residential& other)
{
    if (this->type != other.type)
    {
        throw invalid_argument("The type must match for adding. Type LHS: " + this->type + " Type RHS: " + this->type);
    }

    zone sumBase;
    residential sum;
    sumBase = zone::operator+(other);

    sum.type = this->type;
    sum.pollution = sumBase.pollution;
    sum.count = sumBase.count;

    sum.population = this->population + other.population;
    sum.job = this->job + other.job;

    return sum;

}

void residential::derivedClassIdentifier () {/* This is just for identifying derived classes during runtime */}

int residential::getPopulation()
{
    return population;
}

int residential::getJob()
{
    return job;
}



void residential::setPopulation(int val)
{
    population = val;
}


void residential::setJob(int val)
{
    job = val;
}



unique_ptr<zone> residential::operator+ (const unique_ptr<zone>& other)
{
    if (other != nullptr && type != other->type)
    {
        throw invalid_argument("The type must match for adding. Type LHS: " + type + " Type RHS: " + other->type);
    }

    unique_ptr<residential> sum = make_unique<residential>();
    sum->type = type;


    residential* d = dynamic_cast<residential*>(other.get());

    if (d)
    {
        sum->pollution = pollution + other->pollution;
        sum->count = count + other->count;
        sum->population = population + d->population;
        sum->job = job + d->job;


        return sum;       
    }
    else
    {
        sum->pollution = pollution;
        sum->count = count;
        sum->population = population;
        sum->job = job;


        return sum;

    }
    
    return sum;

}



unique_ptr<zone> residential::clone()
{
    return make_unique<residential>();
}



/*
Residential

    If a cell has a population of 0 and is adjacent to a powerline in the current time step, that cell’s population will increase by 1 in the next time step
    If a cell has a population of 0 and is adjacent to at least one cell with a population of at least 1, that cell’s population will increase by 1 in the next time step
    If a cell has a population of 1 and is adjacent to at least two cells with a population of at least 1, that cell’s population will increase by 1 in the next time step
    If a cell has a population of 2 and is adjacent to at least four cells with a population of at least 2, that cell’s population will increase by 1 in the next time step
    If a cell has a population of 3 and is adjacent to at least six cells with a population of at least 3, that cell’s population will increase by 1 in the next time step
    If a cell has a population of 4 and is adjacent to at least eight cells with a population of at least 4, that cell’s population will increase by 1 in the next time step
    The residential population provides workers to the industrial and commercial zones, but each worker can only have one job


    In the event of a decision needing to be made over two zoned cells that could grow and use available resources, the following rules must be used in order:

    Commercial zoned cells are prioritized over industrial zoned cells one
    The growth of larger population zoned cells is prioritized over smaller population zoned cells (i.e. a 1 population cell will always grow before a 0 population cell)
    The growth of zoned cells with greater total adjacent populations is prioritized over zoned cells with smaller total adjacent populations
    The growth of zoned cells with smaller Y coordinates is prioritized over zoned cells with greater Y coordinates, assuming the top left cell is 0,0
    The growth of zoned cells with smaller X coordinates is prioritized over zoned cells with greater X coordinates, assuming the top left cell is 0,0

*/

void updateResidential(vector<vector<zone*>>& grid, bool& state)
{   
    state = false;

    position largestCell = largest(grid, "R");
    position largestAdjacentCell = largestAdjacent(grid, "R");
    position cell;

    
    if (largestCell.row != -1)
    {
        updateResidentialCondition(grid, largestCell, state);

    }

    if (state == true){return;}

    if (largestAdjacentCell.row != -1)
    {
        updateResidentialCondition(grid, largestAdjacentCell, state);
    }

    if (state == true){return;}


    for (size_t row = 0; row < grid.size(); row++)
    {
        cell.row = row;

        for (size_t col = 0; col < grid.at(row).size(); col++)
        {   
            
            cell.col = col;

            if (grid.at(row).at(col)->type == "R")
            {
                updateResidentialCondition(grid, cell, state);

                if (state == true){return;}

            }

        }
    }
    
    return;


}

// Update the values according to given instruction
void updateResidentialCondition(vector<vector<zone*>>& grid, const position& cell, bool& state)
{   

    int population = grid.at(cell.row).at(cell.col)->getPopulation();

    switch (population)

    {
    case 0:
        if ((adjacent(grid, cell, "T")->count > 0) || (adjacent(grid, cell, "#")->count > 0))
        {
            state = true;
            grid.at(cell.row).at(cell.col)->setPopulation(grid.at(cell.row).at(cell.col)->getPopulation() + 1);
            grid.at(cell.row).at(cell.col)->setJob(grid.at(cell.row).at(cell.col)->getJob() + 1);
            grid.at(cell.row).at(cell.col)->count = 1;

            return;

        }

        else if (adjacent(grid, cell, "R")->count >= 1 && adjacent(grid, cell, "R")->getPopulation() >= 1)
        {
            state = true;
            grid.at(cell.row).at(cell.col)->setPopulation(grid.at(cell.row).at(cell.col)->getPopulation() + 1);
            grid.at(cell.row).at(cell.col)->setJob(grid.at(cell.row).at(cell.col)->getJob() + 1);
            grid.at(cell.row).at(cell.col)->count = 1;

            return;

        }

    break;


    
    case 1:

        if (adjacent(grid, cell, "R")->count >= 2 && adjacent(grid, cell, "R")->getPopulation() >= 1)
        {
            state = true;
            grid.at(cell.row).at(cell.col)->setPopulation(grid.at(cell.row).at(cell.col)->getPopulation() + 1);
            grid.at(cell.row).at(cell.col)->setJob(grid.at(cell.row).at(cell.col)->getJob() + 1);
            grid.at(cell.row).at(cell.col)->count = 1;

            return;

        }

    break;


    case 2:

        if (adjacent(grid, cell, "R")->count >= 4 && adjacent(grid, cell, "R")->getPopulation() >= 2)
        {
            state = true;
            grid.at(cell.row).at(cell.col)->setPopulation(grid.at(cell.row).at(cell.col)->getPopulation() + 1);
            grid.at(cell.row).at(cell.col)->setJob(grid.at(cell.row).at(cell.col)->getJob() + 1);
            grid.at(cell.row).at(cell.col)->count = 1;

            return;

        }
    break;


    
    case 3:
        if (adjacent(grid, cell, "R")->count >= 6 && adjacent(grid, cell, "R")->getPopulation() >= 3)
        {
            state = true;
            grid.at(cell.row).at(cell.col)->setPopulation(grid.at(cell.row).at(cell.col)->getPopulation() + 1);
            grid.at(cell.row).at(cell.col)->setJob(grid.at(cell.row).at(cell.col)->getJob() + 1);
            grid.at(cell.row).at(cell.col)->count = 1;

            return;

        }
    break;

    
    case 4:
        if (adjacent(grid, cell, "R")->count >= 8 && adjacent(grid, cell, "R")->getPopulation() >= 4)
        {
            state = true;
            grid.at(cell.row).at(cell.col)->setPopulation(grid.at(cell.row).at(cell.col)->getPopulation() + 1);
            grid.at(cell.row).at(cell.col)->setJob(grid.at(cell.row).at(cell.col)->getJob() + 1);
            grid.at(cell.row).at(cell.col)->count = 1;

            return;

        }
    break;



    default:
    break;

    }

    return;

}