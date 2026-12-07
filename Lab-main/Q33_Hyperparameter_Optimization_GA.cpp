
#include <bits/stdc++.h>
using namespace std;

struct Chromosome {
    double lr;
    int layers, neurons, batch;
    double fitness;
};

double evaluate(Chromosome c) {
    // Demonstration validation score
    double error = abs(c.lr - 0.01) * 10
                 + abs(c.layers - 2) * 0.1
                 + abs(c.neurons - 64) * 0.002
                 + abs(c.batch - 32) * 0.001;

    return 1.0 / (1.0 + error);
}

int main() {
    srand(time(0));

    const int POP = 20;
    vector<Chromosome> pop(POP);

    // Initialize population
    for(auto &c : pop) {
        c.lr = 0.001 + (rand()%100)/10000.0;
        c.layers = 1 + rand()%5;
        c.neurons = 16 + rand()%113;
        c.batch = 16 + rand()%113;
        c.fitness = evaluate(c);
    }

    for(int gen = 0; gen < 50; gen++) {
        sort(pop.begin(), pop.end(),
             [](auto a, auto b) {
                 return a.fitness > b.fitness;
             });

        vector<Chromosome> next = pop;

        while(next.size() < POP) {
            Chromosome child = pop[rand()%10];
            Chromosome p = pop[rand()%10];

            // Crossover
            child.lr = p.lr;
            child.neurons = p.neurons;

            // Mutation
            child.layers = 1 + rand()%5;
            child.batch = 16 + rand()%113;

            child.fitness = evaluate(child);
            next.push_back(child);
        }

        pop = next;
    }

    sort(pop.begin(), pop.end(),
         [](auto a, auto b) {
             return a.fitness > b.fitness;
         });

    auto b = pop[0];

    cout << "Best Hyperparameters\n";
    cout << "Learning Rate: " << b.lr;
    cout << "\nHidden Layers: " << b.layers;
    cout << "\nNeurons: " << b.neurons;
    cout << "\nBatch Size: " << b.batch;
    cout << "\nFitness: " << b.fitness;

    return 0;
}


/*
=====================================================================
PROBLEM 33: NEURAL NETWORK HYPERPARAMETER OPTIMIZATION USING
            GENETIC ALGORITHM
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- When training a Neural Network, we must choose settings BEFORE
  training starts—called HYPERPARAMETERS:
    1. Learning Rate (lr) : how big each weight-update step is.
    2. Hidden Layers      : how deep the network is.
    3. Neurons            : how many units are in each layer.
    4. Batch Size         : how many samples are processed at once.
- Trying every possible combination manually (Grid Search) is very
  slow because there are thousands of combinations.
- We use a GENETIC ALGORITHM (GA) to automatically search for the
  hyperparameter combination that gives the highest validation
  performance.

KEY GA TERMS IN THIS PROGRAM (very important for the viva):
1. CHROMOSOME (struct Chromosome):
   - Instead of a plain array of integers, each chromosome is a
     C++ struct holding mixed data types:
       * lr (double)   : 0.001 to 0.0109
       * layers (int)  : 1 to 5
       * neurons (int) : 16 to 128
       * batch (int)   : 16 to 128
       * fitness (double): its validation score.
2. FITNESS FUNCTION (evaluate):
   - In a real ML pipeline, we would train the neural network and
     measure its validation accuracy. Here, we use a fast
     demonstration formula that calculates how far the chromosome
     is from an ideal target (lr = 0.01, layers = 2, neurons = 64,
     batch = 32):
         error = |lr - 0.01|*10 + |layers - 2|*0.1
               + |neurons - 64|*0.002 + |batch - 32|*0.001
         fitness = 1.0 / (1.0 + error)
   - If error == 0 (exact ideal match), fitness = 1.0 / 1.0 = 1.0
     (100% score). Larger error gives a smaller fitness closer to 0.
   - HIGHER fitness = BETTER hyperparameter set!
3. SELECTION (Rank / Truncation Selection):
   - Sorts the population in DESCENDING order of fitness (highest
     fitness at index 0).
   - Parents are picked randomly from the top 10 chromosomes
     (pop[rand() % 10]).
4. CROSSOVER (Uniform / Parameter Crossover):
   - Takes two parents (child and p) and copies lr and neurons from
     parent p into child, mixing hyperparameters from both parents.
5. MUTATION (Random Reset Mutation):
   - Assigns new random values to layers (1..5) and batch (16..128)
     to explore fresh combinations.
6. ELITISM:
   - Keeps the best chromosomes from the current generation so the
     highest validation score never drops.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, sort, abs, srand,
  rand, time) and lets us write cout instead of std::cout.

SECTION 1: struct Chromosome
- Groups the 4 hyperparameters (lr, layers, neurons, batch) and
  the resulting fitness score into a single object.

SECTION 2: evaluate(Chromosome c) — FITNESS FUNCTION
- Computes weighted absolute error from the target hyperparameters
  (0.01, 2, 64, 32).
- Converts error into a score between 0 and 1 using:
  1.0 / (1.0 + error).
- Adding 1.0 in the denominator prevents division by zero when
  error is 0.

SECTION 3: main() — INITIALIZATION
- srand(time(0)); seeds the random number generator with the
  current clock time.
- const int POP = 20; population size of 20 hyperparameter sets.
- Loops through all 20 chromosomes and initializes random values
  within valid ranges:
    * lr      : 0.001 + (rand() % 100) / 10000.0  -> [0.001, 0.0109]
    * layers  : 1 + rand() % 5                    -> [1, 5]
    * neurons : 16 + rand() % 113                 -> [16, 128]
    * batch   : 16 + rand() % 113                 -> [16, 128]
    * fitness : evaluate(c)

SECTION 4: EVOLUTION LOOP (50 GENERATIONS)
- Loops gen from 0 to 49:
    1. SORTING: sort() arranges pop in DESCENDING order of fitness
       using a lambda function:
       [](auto a, auto b) { return a.fitness > b.fitness; }
    2. NEXT GENERATION (CROSSOVER & MUTATION):
       - Copies elites into vector<Chromosome> next.
       - While next.size() < POP:
           * Picks two parents from the top 10 (pop[rand() % 10]).
           * Crossover: copies p.lr and p.neurons into child.
           * Mutation: randomizes child.layers and child.batch.
           * Re-evaluates child.fitness = evaluate(child) and adds
             child to next.
       - Replaces pop = next.
    (Note for viva awareness: just like Problems 31 and 32,
    "vector<Chromosome> next = pop;" copies all 20 chromosomes, so
    next.size() is already POP and the while loop is skipped. To
    let the while loop actively evolve new children, copy only the
    top elites, e.g., top 5 chromosomes, into next.)

SECTION 5: FINAL SORT & DISPLAY OUTPUT
- Sorts pop one final time in descending order of fitness.
- Picks the best chromosome b = pop[0] and prints its Learning
  Rate, Hidden Layers, Neurons, Batch Size, and Fitness score.


=====================================================================
PART 3: DRY RUN (example of how evaluate() scores chromosomes)
=====================================================================

Suppose we compare two chromosomes in the population:
1. Chromosome A: lr = 0.002, layers = 5, neurons = 120, batch = 100
   - error = |0.002-0.01|*10 + |5-2|*0.1 + |120-64|*0.002
           + |100-32|*0.001
           = 0.08 + 0.30 + 0.112 + 0.068 = 0.560
   - fitness = 1.0 / (1.0 + 0.560) = 0.641

2. Chromosome B: lr = 0.0098, layers = 2, neurons = 62, batch = 35
   - error = |0.0098-0.01|*10 + |2-2|*0.1 + |62-64|*0.002
           + |35-32|*0.001
           = 0.002 + 0 + 0.004 + 0.003 = 0.009
   - fitness = 1.0 / (1.0 + 0.009) = 0.991

- Because 0.991 > 0.641, sort() places Chromosome B at pop[0], and
  main() prints Chromosome B as the Best Hyperparameters.

EXAMPLE OUTPUT:
  Best Hyperparameters
  Learning Rate: 0.0098
  Hidden Layers: 2
  Neurons: 62
  Batch Size: 35
  Fitness: 0.991


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have used a Genetic Algorithm to optimize four
neural network hyperparameters: learning rate, number of hidden
layers, number of neurons, and batch size. Each chromosome is
represented as a struct containing these four mixed-type parameters
and its fitness score. The fitness function computes a simulated
validation score using 1 divided by (1 plus weighted error), so
combinations closer to the optimal hyperparameters receive a
fitness closer to 1.0. Over 50 generations, the population of 20
chromosomes is sorted in descending order of fitness, and new
candidates are formed from the top 10 parents by crossing over
learning rate and neurons and mutating layers and batch size.
Finally, the program outputs the best hyperparameter combination
and its fitness score."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(GEN = 50 generations, POP = 20 chromosomes)

TIME COMPLEXITY: O(GEN * POP * log(POP))
- In each of the GEN generations, sort() takes O(POP * log(POP))
  time. Evaluating each chromosome takes O(1) constant time since
  there are a fixed 4 hyperparameters.

SPACE COMPLEXITY: O(POP)
- Storing the population and next generation of POP structs (each
  of constant size) takes O(POP) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What are hyperparameters in a neural network?
A1. They are configuration settings chosen before training begins—
    such as learning rate, number of hidden layers, number of
    neurons, and batch size—as opposed to weights, which are
    learned automatically during training.

Q2. Why did you use a "struct Chromosome" here instead of
    vector<int>?
A2. Because the hyperparameters have different data types: learning
    rate is a decimal (double), while layers, neurons, and batch
    size are integers (int). A struct cleanly stores mixed types
    together along with the fitness score.

Q3. Explain the fitness formula "1.0 / (1.0 + error)".
A3. It converts a minimization error (>= 0) into a maximization
    fitness score in the range (0, 1]. When error is 0, fitness is
    1.0 (maximum). Adding 1.0 in the denominator prevents division
    by zero.

Q4. Why is "abs(c.lr - 0.01)" multiplied by 10, while
    "abs(c.batch - 32)" is multiplied by 0.001?
A4. Because the parameters are on very different scales! Learning
    rate is tiny (around 0.01), while batch size is large (16 to
    128). The weights normalize all four terms so no single
    parameter dominates the error calculation.

Q5. Why use a Genetic Algorithm instead of Grid Search for
    hyperparameter tuning?
A5. Grid Search tests every single combination exhaustively, which
    becomes exponentially slow as the number of hyperparameters
    grows. A Genetic Algorithm searches the space intelligently by
    combining good settings, finding strong solutions much faster.

Q6. What ranges are used for the 4 hyperparameters in your code?
A6. Learning rate: 0.001 to 0.0109, Hidden layers: 1 to 5,
    Neurons: 16 to 128, and Batch size: 16 to 128.

Q7. Why do we store "c.fitness" inside the struct instead of
    calling evaluate() inside sort()?
A7. Caching the fitness score inside the struct avoids recalculating
    evaluate() repeatedly during sorting, making the algorithm
    faster (especially important when evaluating real neural
    networks).

Q8. What is the time and space complexity of your code?
A8. Time complexity is O(GEN * POP * log(POP)) and space complexity
    is O(POP).
*/
