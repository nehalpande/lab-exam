#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 5;
const int M = 3;
const int POP = 50;
const int GEN = 100;

using Chromosome = vector<int>;

vector<Chromosome> population;

// Machine sequence for every product
int machine[N][M] = {
    {0, 1, 2},
    {1, 0, 2},
    {2, 1, 0},
    {0, 2, 1},
    {1, 2, 0}
};

// Processing time of each operation
int duration[N][M] = {
    {3, 4, 2},
    {2, 5, 3},
    {4, 2, 3},
    {3, 2, 4},
    {2, 3, 5}
};

mt19937 rng(42);

// 2. Fitness function
double fitness(Chromosome c)
{
    int machineTime[M] = {0};

    for (int product : c)
    {
        int productTime = 0;

        for (int op = 0; op < M; op++)
        {
            int m = machine[product][op];

            int start = max(machineTime[m],
                            productTime);

            int end = start + duration[product][op];

            machineTime[m] = end;
            productTime = end;
        }
    }

    return *max_element(machineTime,
                        machineTime + M);
}

// 3. Initialize population
void initializePopulation()
{
    for (int i = 0; i < POP; i++)
    {
        Chromosome c(N);
        iota(c.begin(), c.end(), 0);

        shuffle(c.begin(), c.end(), rng);

        population.push_back(c);
    }
}

// 4. Tournament selection
Chromosome selection()
{
    Chromosome a = population[rng() % POP];
    Chromosome b = population[rng() % POP];

    return fitness(a) < fitness(b) ? a : b;
}

// 5. Order crossover
Chromosome crossover(Chromosome p1,
                     Chromosome p2)
{
    Chromosome child(N, -1);

    int a = rng() % N;
    int b = rng() % N;

    if (a > b)
        swap(a, b);

    for (int i = a; i <= b; i++)
        child[i] = p1[i];

    int pos = (b+1) % N;

    for (int i = 0; i < N; i++)
    {
        int gene = p2[(b+1+i) % N];

        if (find(child.begin(), child.end(), gene)
            == child.end())
        {
            child[pos] = gene;
            pos = (pos+1) % N;
        }
    }

    return child;
}

// 6. Mutation
void mutation(Chromosome &c)
{
    if (rng() % 100 < 10)
    {
        int a = rng() % N;
        int b = rng() % N;

        swap(c[a], c[b]);
    }
}

// 7. Genetic Algorithm
Chromosome geneticAlgorithm()
{
    initializePopulation();

    Chromosome best = population[0];

    for (int gen = 0; gen < GEN; gen++)
    {
        for (Chromosome c : population)
        {
            if (fitness(c) < fitness(best))
                best = c;
        }

        vector<Chromosome> newPopulation;

        newPopulation.push_back(best);

        while (newPopulation.size() < POP)
        {
            Chromosome p1 = selection();
            Chromosome p2 = selection();

            Chromosome child = crossover(p1, p2);
            mutation(child);

            newPopulation.push_back(child);
        }

        population = newPopulation;
    }

    for (Chromosome c : population)
        if (fitness(c) < fitness(best))
            best = c;

    return best;
}

// 8. Display result
void display(Chromosome best)
{
    int machineTime[M] = {0};

    cout << "--- Production Schedule ---\n";

    for (int product : best)
    {
        int productTime = 0;

        for (int op = 0; op < M; op++)
        {
            int m = machine[product][op];

            int start = max(machineTime[m],
                            productTime);

            int end = start + duration[product][op];

            cout << "Product " << product+1
                 << " | Operation " << op+1
                 << " | Machine " << m+1
                 << " | Start: " << start
                 << " | End: " << end << endl;

            machineTime[m] = end;
            productTime = end;
        }
    }

    cout << "\nBest Makespan: "
         << fitness(best) << " time units\n";
}

// 9. Main function
int main()
{
    Chromosome best = geneticAlgorithm();

    display(best);

    return 0;
}


/*
=====================================================================
PROBLEM 27: MANUFACTURING PRODUCTION SCHEDULING (MAKESPAN
            MINIMIZATION) USING GENETIC ALGORITHM
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A manufacturing company produces 5 different products (Product 1 to
  Product 5) using 3 machines (Machine 1, Machine 2, Machine 3).
- Each product requires 3 operations that MUST be performed in a
  specific machine order, and each operation takes a fixed duration.
  For example, Product 1 must go to Machine 1 (3 units), then
  Machine 2 (4 units), then Machine 3 (2 units).
- A machine can only work on ONE product at a time, and a product
  cannot start its next operation until its previous operation is
  finished.
- The goal is to find the best order to schedule the 5 products so
  that the MAKESPAN (total completion time when all products are
  finished) is MINIMIZED.
- This is a classic Job Shop Scheduling Problem (JSSP), solved here
  using a GENETIC ALGORITHM (GA).

KEY GA TERMS IN THIS PROGRAM (very important for the viva):
1. CHROMOSOME:
   - One candidate production order, represented as a PERMUTATION
     of the 5 products (numbers 0 to 4).
   - Example: [2, 0, 4, 1, 3] means schedule Product 3's operations
     first, then Product 1, then Product 5, and so on.
   - Because it is a permutation, every product is scheduled
     exactly once.
2. FITNESS FUNCTION (Makespan):
   - Simulates running the schedule on the 3 machines and returns
     the MAKESPAN (the finish time of the last machine to stop).
   - For every operation, its start time is:
         start = max(machineTime[m], productTime)
     Why? Because an operation can only start when BOTH:
       (a) the required machine m is free (machineTime[m]), AND
       (b) the product's previous operation is done (productTime).
   - LOWER makespan = BETTER fitness.
3. SELECTION (Tournament Selection):
   - Picks 2 random schedules from the population and chooses the
     one with the SMALLER makespan as a parent.
4. CROSSOVER (Order Crossover - OX):
   - Combines two parent permutations into a child permutation.
   - Copies a slice from Parent 1 and fills the remaining unique
     products in order from Parent 2, ensuring NO product is
     duplicated or skipped.
5. MUTATION (Swap Mutation):
   - With a 10% chance, swaps two random products in the schedule
     to introduce diversity and avoid getting stuck in a local
     minimum.
6. ELITISM:
   - Copies the single BEST schedule directly into the next
     generation unchanged so the best makespan never gets worse.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, iota, shuffle,
  find, swap, max, max_element, mt19937) and skips writing std::.

SECTION 1: PROBLEM DATA
- const int N = 5; 5 products.
- const int M = 3; 3 machines (and 3 operations per product).
- const int POP = 50; 50 schedules in each generation.
- const int GEN = 100; evolve for 100 generations.
- using Chromosome = vector<int>; clean name for a schedule.
- int machine[N][M]: which machine each product needs for Operation
  1, Operation 2, and Operation 3 (0 = Machine 1, 1 = Machine 2,
  2 = Machine 3).
- int duration[N][M]: processing time of each operation.
- mt19937 rng(42); random number generator with fixed seed 42 for
  reproducible results.

SECTION 2: fitness(Chromosome c)
- Creates machineTime[M] = {0} to track when each of the 3 machines
  becomes free.
- Loops through each product in the chromosome order:
    * Starts productTime = 0 (product is ready at time 0).
    * Loops op from 0 to M - 1 (the 3 operations of that product):
        - Looks up required machine: m = machine[product][op].
        - Calculates start = max(machineTime[m], productTime).
        - Calculates end = start + duration[product][op].
        - Updates BOTH machineTime[m] = end and productTime = end.
- Uses *max_element(machineTime, machineTime + M) to return the
  largest finish time across all 3 machines (the makespan).

SECTION 3: initializePopulation()
- Creates POP (50) random valid product permutations:
    * iota(c.begin(), c.end(), 0) fills c with 0, 1, 2, 3, 4.
    * shuffle(..., rng) randomly scrambles the order.

SECTION 4: selection()
- Binary Tournament Selection: picks 2 random schedules (a and b)
  and returns whichever has the smaller makespan.

SECTION 5: crossover(Chromosome p1, Chromosome p2)
- Implements ORDER CROSSOVER (OX):
    1. Creates child filled with -1.
    2. Picks two random indices a and b (a <= b) and copies
       p1[a..b] into child[a..b].
    3. Scans p2 circularly starting from (b + 1) % N. Whenever a
       product from p2 is NOT already in child (checked via find()),
       places it into the next empty slot of child.

SECTION 6: mutation(Chromosome &c)
- With 10% probability (rng() % 100 < 10), picks two random
  positions a and b and swaps c[a] and c[b].

SECTION 7: geneticAlgorithm()
1. Calls initializePopulation() and sets best = population[0].
2. Loops for GEN (100) generations:
     a. Updates best if any schedule has a smaller makespan.
     b. Creates newPopulation and adds best first (ELITISM).
     c. Fills the remaining 49 spots using selection(), crossover(),
        and mutation().
     d. Replaces population with newPopulation.
3. Does one final scan to update best and returns it.

SECTION 8 & 9: display() AND main()
- main() runs geneticAlgorithm() and passes best to display().
- display() runs the exact same simulation as fitness() on the
  best chromosome, printing every operation's Product, Operation,
  Machine, Start time, and End time, followed by the Best Makespan.


=====================================================================
PART 3: DRY RUN (how start/end times and evolution work)
=====================================================================

How the schedule simulation works (example for first 2 products):
- Suppose the chromosome starts with Product 1 (index 0):
    * Op 1 on M1 (dur 3): start = max(0, 0) = 0, end = 3.
    * Op 2 on M2 (dur 4): start = max(0, 3) = 3, end = 7.
    * Op 3 on M3 (dur 2): start = max(0, 7) = 7, end = 9.
    Machine times are now: M1=3, M2=7, M3=9.
- Next product in chromosome is Product 2 (index 1):
    * Op 1 on M2 (dur 2): M2 is busy until 7! So start = max(7, 0)
      = 7, end = 9.
    * Op 2 on M1 (dur 5): M1 is free at 3, but Product 2 isn't
      ready until 9! So start = max(3, 9) = 9, end = 14.
    * Op 3 on M3 (dur 3): start = max(9, 14) = 14, end = 17.
- Notice how changing the order of products changes how long
  machines sit idle waiting for each other!
- Over 100 generations, the GA tests different permutations using
  Order Crossover, Swap Mutation, and Elitism to find the product
  order with the smallest possible makespan, then prints the full
  operation-by-operation timetable and Best Makespan.


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have solved the manufacturing production
scheduling problem for 5 products and 3 machines using a Genetic
Algorithm to minimize the makespan. Each chromosome is a
permutation of the 5 products representing their scheduling order.
The fitness function simulates the schedule while respecting both
machine availability and operation precedence: each operation starts
at the maximum of when its required machine becomes free and when
the product's previous operation finishes. The fitness value is the
makespan, which is the maximum finish time across all 3 machines.
Using a population of 50 schedules evolved over 100 generations
with tournament selection, Order Crossover, 10% swap mutation, and
elitism, the program finds an optimized production schedule with
minimum makespan."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(GEN = 100 generations, POP = 50 schedules, N = 5 products,
 M = 3 machines/operations)

TIME COMPLEXITY: O(GEN * POP * (N * M + N^2))
- In each generation, evaluating fitness for a schedule takes
  O(N * M) time, and Order Crossover takes O(N^2) time per child
  because of find().

SPACE COMPLEXITY: O(POP * N + N * M)
- Storing the population of POP schedules takes O(POP * N), and
  storing the machine and duration tables takes O(N * M).


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is "makespan"?
A1. Makespan is the total completion time of the entire production
    schedule—that is, the time when the very last operation on the
    last busy machine finishes.

Q2. How is a chromosome represented in this scheduling GA?
A2. As a permutation of integers 0 to 4 (length 5), representing
    the order in which the 5 products are scheduled onto the
    machines.

Q3. Explain the line "int start = max(machineTime[m], productTime);".
A3. An operation cannot begin until TWO conditions are met: the
    machine it needs must be free (machineTime[m]), AND the
    product's previous operation must be finished (productTime).
    Taking the maximum of the two enforces both constraints at once.

Q4. Why did you use Order Crossover (OX) and Swap Mutation?
A4. Because each chromosome is a permutation where every product
    must appear exactly once. Order Crossover and Swap Mutation
    guarantee that children always remain valid permutations with
    no duplicate or missing products.

Q5. What does "*max_element(machineTime, machineTime + M)" do?
A5. It finds and returns the largest value in the machineTime array,
    which represents the total completion time (makespan) of the
    schedule.

Q6. What is the difference between solving job scheduling with CSP
    (Problem 19) vs Genetic Algorithm (Problem 27)?
A6. CSP backtracking (Problem 19) stops at the FIRST valid schedule
    that fits within a given time limit, without trying to minimize
    the makespan. A Genetic Algorithm actively searches for the
    schedule with the MINIMUM possible makespan.

Q7. Why is Elitism used in geneticAlgorithm()?
A7. Elitism copies the best schedule directly into the next
    generation unchanged, ensuring that the minimum makespan found
    so far is never lost.

Q8. What is the time and space complexity of your code?
A8. Time complexity is O(GEN * POP * (N * M + N^2)) and space
    complexity is O(POP * N + N * M).
*/
