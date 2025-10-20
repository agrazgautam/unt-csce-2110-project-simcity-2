#include "simulation.h"
#include "zone.h"
#include "commercial.h"
#include "industrial.h"
#include "residential.h"
#include <vector>
#include <stdexcept>
#include <iostream>
#include <memory>



commercial::commercial() : zone("C") // calling zone constructor
{
    population = 0;
    goods = 0;
    job = 0;

}

commercial::~commercial()
{

}

commercial commercial::operator+ (const commercial& other)
{
    if (this->type != other.type)
    {
        throw invalid_argument("The type must match for adding. Type LHS: " + this->type + " Type RHS: " + this->type);
    }

    zone sumBase;
    commercial sum;
    sumBase = zone::operator+(other);

    sum.type = this->type;
    sum.pollution = sumBase.pollution;
    sum.count = sumBase.count;

    sum.population = this->population + other.population;
    sum.goods = this->goods + other.goods;
    sum.job = this->job + other.job;

    return sum;

}

void commercial::derivedClassIdentifier () {/* This is just for identifying derived classes during runtime */}


int commercial::getPopulation()
{
    return population;
}

int commercial::getGoods()
{
    return goods;
}

int commercial::getJob()
{
    return job;
}


void commercial::setPopulation(int val)
{
    population = val;
}

void commercial::setGoods(int val)
{
    goods = val;
}

void commercial::setJob(int val)
{
    job = val;
}


unique_ptr<zone> commercial::operator+ (const unique_ptr<zone>& other)
{
    if (other != nullptr && type != other->type)
    {
        throw invalid_argument("The type must match for adding. Type LHS: " + type + " Type RHS: " + other->type);
    }

    unique_ptr<commercial> sum = make_unique<commercial>();

    sum->type = type;

    

    commercial* d = dynamic_cast<commercial*>(other.get());

    if (d)
    {
        sum->pollution = pollution + other->pollution;
        sum->count = count + other->count;
        sum->population = population + d->population;
        sum->goods = goods + d->goods;
        sum->job = job + d->job;


        return sum;       
    }
    else
    {
        sum->pollution = pollution;
        sum->count = count;
        sum->population = population;
        sum->goods = goods;
        sum->job = job;


        return sum;

    }
    
    return sum;

}


unique_ptr<zone> commercial::clone()
{
    return make_unique<commercial>();
}





/*
Commercial

    If a cell has a population of 0, is adjacent to a powerline in the current time step, there is at least 1 available worker, and there is at least one available good, that cell’s population will increase by 1 in the next time step and the available worker and available good are assigned to that job
    If a cell has a population of 0, is adjacent to at least one cell with a population of at least 1, there is at least 1 available worker, and there is at least one available good, that cell’s population will increase by 1 in the next time step and the available worker and available good are assigned to that job
    If a cell has a population of 1, is adjacent to at least two cells with a population of at least 1, there is at least 1 available worker, and there is at least one available good, that cell’s population will increase by 1 in the next time step and the available worker and available good are assigned to that job


    In the event of a decision needing to be made over two zoned cells that could grow and use available resources, the following rules must be used in order:

    Commercial zoned cells are prioritized over industrial zoned cells one
    The growth of larger population zoned cells is prioritized over smaller population zoned cells (i.e. a 1 population cell will always grow before a 0 population cell)
    The growth of zoned cells with greater total adjacent populations is prioritized over zoned cells with smaller total adjacent populations
    The growth of zoned cells with smaller Y coordinates is prioritized over zoned cells with greater Y coordinates, assuming the top left cell is 0,0
    The growth of zoned cells with smaller X coordinates is prioritized over zoned cells with greater X coordinates, assuming the top left cell is 0,0
*/

// It will loop through all the cells and changes the value if condition is met.
// If a cell is changed state will return true, otherwise false.


void updateCommercial(vector<vector<zone*>>& grid, bool& state)
{   
    state = false;

    position largestCell = largest(grid, "C");
    position largestAdjacentCell = largestAdjacent(grid, "C");
    position cell;

    
    if (largestCell.row != -1)
    {
        updateCommercialCondition(grid, largestCell, state);

    }

    if (state == true){return;}


    if (largestAdjacentCell.row != -1)
    {
        updateCommercialCondition(grid, largestAdjacentCell, state);
    }

    if (state == true){return;}


    for (size_t row = 0; row < grid.size(); row++)
    {
        cell.row = row;

        for (size_t col = 0; col < grid.at(row).size(); col++)
        {   
            
            cell.col = col;

            if (grid.at(row).at(col)->type == "C")
            {
                updateCommercialCondition(grid, cell, state);

                if (state == true){return;}

            }

        }
    }
    
    return;


}

// Update the values according to given instruction
void updateCommercialCondition(vector<vector<zone*>>& grid, const position& cell, bool& state)
{   
    unique_ptr<zone> worker = available(grid, "R"); // This will return Residential type class pointer
    unique_ptr<zone> goods = available(grid, "I"); // This will return Industrial type class pointer
    unique_ptr<zone> update = nullptr;

    int population = grid.at(cell.row).at(cell.col)->getPopulation();

    switch (population)

    {
    case 0:
        if ((adjacent(grid, cell, "T")->count > 0 || adjacent(grid, cell, "#")->count > 0) && worker->getJob() >= 1 && goods->getGoods() >= 1)
        {
            state = true;
            grid.at(cell.row).at(cell.col)->setPopulation(grid.at(cell.row).at(cell.col)->getPopulation() + 1);
            grid.at(cell.row).at(cell.col)->setGoods(grid.at(cell.row).at(cell.col)->getGoods() + goods->getGoods());
            grid.at(cell.row).at(cell.col)->setJob(grid.at(cell.row).at(cell.col)->getJob() + worker->getJob());
            grid.at(cell.row).at(cell.col)->count = 1;
            

            update = make_unique<residential>();
            update->setJob(-worker->getJob());
            updateAvailableZone(grid, update, "R");
            update.reset();

            update = make_unique<industrial>();
            update->setJob(0);
            update->setGoods(-goods->getGoods());
            updateAvailableZone(grid, update, "I");

            update.reset();


        }

        else if (adjacent(grid, cell, "C")->count >= 1 && adjacent(grid, cell, "C")->getPopulation() >= 1 && worker->getJob() >= 1 && goods->getGoods() >= 1)
        {
            state = true;
            grid.at(cell.row).at(cell.col)->setPopulation(grid.at(cell.row).at(cell.col)->getPopulation() + 1);
            grid.at(cell.row).at(cell.col)->setGoods(grid.at(cell.row).at(cell.col)->getGoods() + goods->getGoods());
            grid.at(cell.row).at(cell.col)->setJob(grid.at(cell.row).at(cell.col)->getJob() + worker->getJob());
            grid.at(cell.row).at(cell.col)->count = 1;
            

            update = make_unique<residential>();
            update->setJob(-worker->getJob());
            updateAvailableZone(grid, update, "R");
            update.reset();

            update = make_unique<industrial>();
            update->setJob(0);
            update->setGoods(-goods->getGoods());
            updateAvailableZone(grid, update, "I");

            update.reset();


        }

    break;


    
    case 1:

        if (adjacent(grid, cell, "C")->count >= 2 && adjacent(grid, cell, "C")->getPopulation() >= 1 && worker->getJob() >= 1 && goods->getGoods() >= 1)
        {
            state = true;
            grid.at(cell.row).at(cell.col)->setPopulation(grid.at(cell.row).at(cell.col)->getPopulation() + 1);
            grid.at(cell.row).at(cell.col)->setGoods(grid.at(cell.row).at(cell.col)->getGoods() + goods->getGoods());
            grid.at(cell.row).at(cell.col)->setJob(grid.at(cell.row).at(cell.col)->getJob() + worker->getJob());
            grid.at(cell.row).at(cell.col)->count = 1;
            

            update = make_unique<residential>();
            update->setJob(-worker->getJob());
            updateAvailableZone(grid, update, "R");
            update.reset();

            update = make_unique<industrial>();
            update->setJob(0);
            update->setGoods(-goods->getGoods());
            updateAvailableZone(grid, update, "I");

            update.reset();

        }

    break;
    

    default:
    break;

    }

    worker.reset();
    goods.reset();

    return;

}