#include "population.h"
#include <iostream>

using namespace std;

population::population(){
    individuals = NULL;
    nIndividuals = 0;
    nCrossover = 1;
    mutationRate = 0;
    targetGenome = NULL;
    targetSize = 0;
    parent1Index = -1;
    parent2Index = -1;
    parentsSelected = false;
}

population::~population(){
    if (individuals != NULL){
        delete[] individuals;
        individuals = NULL;
        nIndividuals = 0;
    }
}

// creates popSize individuals each with nGenes genes, randomizes each one
void population::generate_population(int popSize, int nGenes) {
    if (individuals != NULL) {
        delete[] individuals;
        individuals = NULL;
    }

    nIndividuals = popSize;
    individuals = new genome[popSize];

    // loop through each individual, allocate nGenes genes and randomize
    for (int i = 0; i < nIndividuals; i++) {
        individuals[i].allocate(nGenes);
        individuals[i].randomize();
    }
}

// saves target pixel array for use in fitness calculations
void population::set_target(Pixel* target, int imageSize) {
    targetSize = imageSize;

    if (targetGenome != NULL) {
        delete[] targetGenome;
        targetGenome = NULL;
    }

    targetGenome = new Pixel[imageSize];

    // copy each pixel from target into targetGenome
    for (int i = 0; i < targetSize; i++) {
        targetGenome[i] = target[i];
    }
}

// finds two individuals with lowest error and saves their indices
void population::select_parents() {
    double bestFitness = -1;
    double secondBestFitness = -1;

    for (int i = 0; i < nIndividuals; i++) {
        double fitness = individuals[i].calculate_overall_fitness(targetGenome, targetSize);
        
        //if this is better than our best so far:
        if (bestFitness == -1 || fitness < bestFitness) {
            // current best becomes second best
            secondBestFitness = bestFitness;
            parent2Index = parent1Index;
            // this individual becomes the new best
            bestFitness = fitness;
            parent1Index = i;
        }
        // if its better than second best but not best:
        else if (secondBestFitness == -1 || fitness < secondBestFitness) {
            secondBestFitness = fitness;
            parent2Index = i;
        }
    }
    parentsSelected = true;
}

void population::set_nCrossover(int numCrossover) {
    if (numCrossover > 0) {
        nCrossover = numCrossover;
    }
}

int population::get_nCrossover() {
    return nCrossover;
}

// sets mutation rate and applies it to every individual
void population::set_mutation(double mRate) {
    mutationRate = mRate;
    for (int i = 0; i < nIndividuals; i++) {
        individuals[i].set_mRate(mRate);
    }
}

void population::generate_new_population(int useRoulette) {
    // make sure parents are selected
    if (!parentsSelected) {
        select_parents();
    }

    int numGenes = individuals[parent1Index].get_nGenes();

    // go through population and replace non-parents with children
    for (int i = 0; i < nIndividuals; i += 2) {
        if (i == parent1Index || i == parent2Index) {
            continue;  // skip parents
        }

        // generate random crossover points
        int* crossoverPoints = new int[nCrossover];
        for (int c = 0; c < nCrossover; c++) {
            crossoverPoints[c] = rand() % numGenes;
        }

        // build two children using crossover
        bool useParent1 = true;
        for (int g = 0; g < numGenes; g++) {
            // check if we hit a crossover point
            for (int c = 0; c < nCrossover; c++) {
                if (g == crossoverPoints[c]) {
                    useParent1 = !useParent1;  // swap which parent we copy from
                }
            }

            // copy pixel from the appropriate parent
            if (useParent1) {
                individuals[i].set_pixel(g, individuals[parent1Index].get_pixel(g));
                if (i + 1 < nIndividuals) {
                    individuals[i+1].set_pixel(g, individuals[parent2Index].get_pixel(g));
                }
            } else {
                individuals[i].set_pixel(g, individuals[parent2Index].get_pixel(g));
                if (i + 1 < nIndividuals) {
                    individuals[i+1].set_pixel(g, individuals[parent1Index].get_pixel(g));
                }
            }
        }

        // apply mutation to the new children
        individuals[i].mutate();
        if (i + 1 < nIndividuals) {
            individuals[i+1].mutate();
        }

        delete[] crossoverPoints;  // free memory for this iteration
    }

    // reset parentsSelected for next generation
    parentsSelected = false;
}

// averages fitness across all individuals in the population
double population::calculate_overall_fitness() {
    double totalFitness = 0;

    for (int i = 0; i < nIndividuals; i++) {
        totalFitness += individuals[i].calculate_overall_fitness(targetGenome, targetSize);
    }

    return totalFitness / nIndividuals;
}

void population::print_parents() {
    if (!parentsSelected) {
        cout << "No parents yet selected." << endl;
        return;
    }
    cout << "Parent 1 (index " << parent1Index << "): ";
    individuals[parent1Index].print();
    cout << "Parent 2 (index " << parent2Index << "): ";
    individuals[parent2Index].print();
}

void population::print_population() {
    cout << "Number of crossover points: " << nCrossover << endl;
    cout << "Mutation rate: " << mutationRate << endl;
    cout << "Population (" << nIndividuals << " individuals):" << endl;
    for (int i = 0; i < nIndividuals; i++) {
        cout << "Individual " << i << ": ";
        individuals[i].print();
    }
}