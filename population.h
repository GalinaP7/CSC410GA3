#ifndef POPULATION_H
#define POPULATION_H

#include "genome.h"

class population {
public:
    population(); //constructor (initializes individuals to NULL, nIndividuals to 0, nCrossover to 1)
    ~population(); // destructor (deletes individuals if not NULL, sets to NULL and nIndividuals to 0)
    void generate_population(int popSize, int nGenes); //creates a population of popSize individuals each with nGenes genes
    void set_target(Pixel* target, int imageSize);  //sets the target image to be used for fitness calculations
    void select_parents();   //finds the two best individuals in the population based on fitness
    void set_nCrossover(int numCrossover); //sets num of crossover points to pos int, default is 1
    int get_nCrossover(); // returns num of crossover points
    void set_mutation(double mRate); // sets mutation rate of each individual genome to mRate
    void generate_new_population(int useRoulette); // generates next population using crossover of two selected parents
    double calculate_overall_fitness(); //returns average fitness of entire population
    void print_parents(); //prints two parents used to create next generation
    void print_population(); //prints num of crossover points, mutation rate, and all individuals

private:
    genome* individuals;   //dynamically allocated array of genome objects
    int nIndividuals;      //number of genomes in population
    int nCrossover;        //number of crossover points, default = 1
    double mutationRate;   //mutation rate applied to new generation
    Pixel* targetGenome;   //target image used for fitness calculations
    int targetSize;        //number of pixels in the target image
    int parent1Index;      //index of first selected parent
    int parent2Index;      //index of second selected parent
    bool parentsSelected;  //tracks whether select_parents() has been called
};

#endif