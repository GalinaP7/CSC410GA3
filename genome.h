#ifndef GENOME_H
#define GENOME_H

struct Pixel {
    int red;
    int blue;
    int green;
};

class genome {
public:
    genome(); // constructor - initializes genes to NULL and nGenes to 0
    ~genome(); // destructor - cleans up memory when object is destroyed
    void allocate(int nGenes); // takes a num, creates array of that many Pixels with RGB all set to 0
    void deallocate(); // frees the memory used by the genes array and sets nGenes to 0
    void randomize(); // gives every Pixel a random RGB value between 0 and 256
    void set_red(int index, int value); // sets red val of Pixel at given index
    int get_red(int index); // returns red value of Pixel at index, returns -1 if index is invalid
    void set_green(int index, int value); 
    int get_green(int index); 
    void set_blue(int index, int value); 
    int get_blue(int index); 
    void print();
    void set_mRate(double val); //sets the mRate equal to val
    double get_mRate(); //returns the current mRate value
    void mutate_gene(int index); //for each colour in the Pixel at index, generates random num 0-1
    void mutate(); //calls mutate_gene on every Pixel in the genes array
    double calculate_gene_fitness(int index, Pixel targetPixel); //returns average percent difference between genes[index] and targetPixel
    double calculate_overall_fitness(Pixel* target, int nPixels); //returns average error across all pixels between genome and target array
    void set_pixel(int index, Pixel newPixel); //sets Pixel at index to newPixel, ignores invalid index/RGB values
    Pixel get_pixel(int index); //returns the Pixel at index
    int get_nGenes();  // returns the number of genes in this genome

private:
    Pixel* genes; // pointer to the array of Pixels
    int nGenes;   // stores the num of Pixels in array
    double mRate; //to store a number between 0 and 1 for the mutation rate
};

#endif