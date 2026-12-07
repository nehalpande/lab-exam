#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 10;
const int POP = 50;
const int GEN = 100;

using Chromosome = vector<int>;

vector<Chromosome> population;

// Warehouse = 0, Customers = 1 to 10
int x[N+1] = {0, 2, 5, 7, 3, 8, 9, 4, 6, 1, 5};
int y[N+1] = {0, 3, 2, 6, 8, 4, 9, 5, 7, 2, 9};

mt19937 rng(42);

// 2. Distance function
double distanceBetween(int a, int b)
{
    return hypot(x[a]-x[b], y[a]-y[b]);
}

// 3. Fitness function
double fitness(Chromosome c)
{
    double total = distanceBetween(0, c[0]);

    for (int i = 0; i < N-1; i++)
        total += distanceBetween(c[i], c[i+1]);

    total += distanceBetween(c[N-1], 0);

    return total;
}

// 4. Initialize population
void initializePopulation()
{
    for (int i = 0; i < POP; i++)
    {
        Chromosome c(N);
        iota(c.begin(), c.end(), 1);

        shuffle(c.begin(), c.end(), rng);

        population.push_back(c);
    }
}

// 5. Tournament selection
Chromosome selection()
{
    Chromosome a = population[rng() % POP];
    Chromosome b = population[rng() % POP];

    return fitness(a) < fitness(b) ? a : b;
}

// 6. Order crossover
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

// 7. Mutation
void mutation(Chromosome &c)
{
    if (rng() % 100 < 10)
    {
        int a = rng() % N;
        int b = rng() % N;

        swap(c[a], c[b]);
    }
}

// 8. Genetic Algorithm
Chromosome geneticAlgorithm()
{
    initializePopulation();

    Chromosome best = population[0];

    ofstream file("fitness.csv");
    file << "Generation,Distance\n";

    for (int gen = 0; gen < GEN; gen++)
    {
        for (Chromosome c : population)
        {
            if (fitness(c) < fitness(best))
                best = c;
        }

        file << gen+1 << "," << fitness(best) << endl;

        if ((gen+1) % 10 == 0)
        {
            cout << "Generation " << gen+1
                 << " | Distance: "
                 << fitness(best) << endl;
        }

        vector<Chromosome> newPopulation;

        // Elitism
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

    file << GEN+1 << "," << fitness(best) << endl;

    return best;
}

// 9. Display result
void display(Chromosome best)
{
    cout << "\n--- Best Delivery Route ---\n";

    cout << "Warehouse";

    for (int customer : best)
        cout << " -> C" << customer;

    cout << " -> Warehouse\n";

    cout << "Minimum distance found: "
         << fitness(best) << endl;

    cout << "Fitness history saved in fitness.csv\n";
}

// 10. Main function
int main()
{
    Chromosome best = geneticAlgorithm();

    display(best);

    return 0;
}


/*
=====================================================================
PROBLEM 23: LOGISTICS DELIVERY ROUTE OPTIMIZATION USING GENETIC
            ALGORITHM (TRAVELING SALESMAN PROBLEM)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A delivery vehicle starts at a central Warehouse (location 0),
  must visit 10 customer locations (C1 to C10) EXACTLY ONCE, and
  return to the Warehouse.
- The goal is to find the route with the MINIMUM total travelling
  distance.
- This is the famous TRAVELING SALESMAN PROBLEM (TSP). With 10
  customers, there are 10! = 3,628,800 possible routes, so checking
  every single one is slow. We use a GENETIC ALGORITHM (GA) to find
  a near-optimal or optimal route quickly.

WHAT IS A GENETIC ALGORITHM (GA)?
- A Genetic Algorithm is an optimization method inspired by natural
  evolution ("survival of the fittest").
- Instead of testing one route at a time, it keeps a group
  (POPULATION) of 50 routes and improves them over 100 GENERATIONS.

KEY GA TERMS IN THIS PROGRAM (very important for the viva):
1. CHROMOSOME (Individual):
   - One candidate delivery route, represented as a PERMUTATION
     (ordered list) of customers 1 to 10.
   - Example: [3, 1, 9, 2, 5, 8, 6, 4, 7, 10]
2. POPULATION:
   - A collection of 50 random chromosomes (routes) evolving together.
3. FITNESS FUNCTION:
   - Measures how good a route is. Here, it calculates the total
     round-trip Euclidean distance (Warehouse -> C... -> Warehouse).
   - Since we want the shortest route, LOWER distance = BETTER fitness.
4. SELECTION (Tournament Selection):
   - Picks 2 routes at random from the population and chooses the
     shorter one to be a parent. Better routes get more chances to
     reproduce.
5. CROSSOVER (Order Crossover - OX):
   - Combines two parent routes to create a child route.
   - WHY NOT NORMAL CROSSOVER? If you just cut two routes in half
     and glue them together, some customers would appear TWICE and
     others would be MISSING! Order Crossover copies a slice from
     Parent 1 and fills the rest in order from Parent 2, keeping
     every customer unique.
6. MUTATION (Swap Mutation):
   - With a 10% chance, swaps two random customers in the child
     route. This adds variety and stops the algorithm from getting
     stuck in a local minimum (a "good" route that isn't the best).
7. ELITISM:
   - Copies the single BEST route straight into the next generation
     unchanged, so our best answer can never get worse.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, hypot, iota,
  shuffle, find, swap, ofstream, mt19937) and skips writing std::.

SECTION 1: PROBLEM DATA
- const int N = 10; 10 customers.
- const int POP = 50; 50 routes in each generation.
- const int GEN = 100; run evolution for 100 generations.
- using Chromosome = vector<int>; gives vector<int> a clean name.
- int x[N+1], y[N+1]; 2D map coordinates. Index 0 is the Warehouse
  at (0, 0), and indices 1 to 10 are the 10 customers.
- mt19937 rng(42); a random number generator with fixed seed 42 (so
  you get the exact same reproducible result every time you run it).

SECTION 2: distanceBetween(int a, int b)
- Uses hypot(dx, dy) to calculate the straight-line (Euclidean)
  distance: sqrt((x[a] - x[b])^2 + (y[a] - y[b])^2).

SECTION 3: fitness(Chromosome c)
- Calculates the total round-trip distance of route c:
    1. Warehouse (0) to first customer c[0].
    2. Loop from c[0] to c[9], adding distance between each pair.
    3. Last customer c[9] back to Warehouse (0).
- Returns the total distance.

SECTION 4: initializePopulation()
- Creates POP (50) random routes:
    * iota(c.begin(), c.end(), 1) fills the vector with 1, 2, ..., 10.
    * shuffle(..., rng) randomly scrambles the order.
    * Adds each route to population.

SECTION 5: selection()
- Binary Tournament Selection: picks 2 random routes (a and b) from
  the population and returns whichever has the smaller distance.

SECTION 6: crossover(Chromosome p1, Chromosome p2)
- Implements ORDER CROSSOVER (OX):
    1. Creates a child filled with -1 (empty).
    2. Picks two random indices a and b (with a <= b) and copies
       p1[a..b] directly into child[a..b].
    3. Starts at position (b + 1) % N and scans p2 circularly.
       Whenever a customer from p2 is NOT already in child (checked
       using find()), it places that customer into the next empty
       slot of child.
- Guarantees the child is a valid permutation with no duplicates.

SECTION 7: mutation(Chromosome &c)
- Generates a random number 0 to 99. If it is < 10 (10% probability),
  picks two random positions a and b and swaps c[a] and c[b].
- Passed by reference (&c) so the child is modified directly.

SECTION 8: geneticAlgorithm()
1. Calls initializePopulation() and sets best = population[0].
2. Opens "fitness.csv" to record "Generation,Distance" so the
   fitness improvement can be plotted in Excel or Python.
3. Loops for GEN (100) generations:
     a. Updates best if any route in population has a shorter distance.
     b. Writes (gen+1, distance) to fitness.csv, and prints progress
        to the screen every 10 generations.
     c. Creates newPopulation and adds best first (ELITISM).
     d. Repeats until newPopulation has 50 routes:
          - Select parents p1 and p2 via selection().
          - Create child via crossover(p1, p2).
          - Apply mutation(child).
          - Add child to newPopulation.
     e. Replaces old population with newPopulation.
4. Does one final check for best, saves it to fitness.csv, and
   returns best.

SECTION 9 & 10: display() AND main()
- main() runs geneticAlgorithm() and passes the best route to
  display().
- display() prints "Warehouse -> C... -> Warehouse", the minimum
  distance found, and confirms that fitness history is saved in
  fitness.csv.


=====================================================================
PART 3: DRY RUN (how crossover & evolution work in this program)
=====================================================================

Example of Order Crossover (on a smaller 5-customer route):
  Parent 1: [1, 2, 3, 4, 5]   (random slice a=1, b=3 -> copy 2,3,4)
  Parent 2: [5, 4, 1, 2, 3]
  Step 1: Child starts as [_, 2, 3, 4, _]
  Step 2: Read Parent 2 starting after index 3 -> 3 (already in),
          5 (new -> put at index 4), 4 (in), 1 (new -> put at index 0),
          2 (in).
  Result: Child = [1, 2, 3, 4, 5] -> Valid route, no duplicates!

How the distance improves over 100 generations:
- Generation 1  : Random routes have a high distance (around 50-65).
- Generation 10 : Shorter routes win tournaments and combine via
                  crossover -> distance drops sharply (around 30-35).
- Generation 50-100: Swap mutation fine-tunes the order, and elitism
                  keeps the best route -> converges to a short,
                  near-optimal route (saved in fitness.csv to plot).


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have solved the logistics delivery route problem
—which is a Traveling Salesman Problem—using a Genetic Algorithm.
Each chromosome is a permutation of the 10 customers, and the
fitness function calculates the total Euclidean round-trip distance
starting and ending at the warehouse. I initialize a population of
50 random routes and evolve them for 100 generations using binary
tournament selection, Order Crossover to preserve valid
permutations without duplicate customers, and 10% swap mutation for
diversity. I also use elitism to carry the best route directly into
the next generation and save the best distance per generation into
fitness.csv so the convergence can be plotted."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(GEN = 100 generations, POP = 50 routes, N = 10 customers)

TIME COMPLEXITY: O(GEN * POP * N^2)
- In each of the GEN generations, we create POP children. Order
  Crossover uses find() inside a loop of N customers, taking O(N^2)
  per child, which dominates the O(N) fitness calculation.

SPACE COMPLEXITY: O(POP * N)
- Storing the current population and newPopulation of POP routes
  (each of length N) takes O(POP * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is a Genetic Algorithm?
A1. It is a nature-inspired optimization algorithm based on
    evolution. It evolves a population of candidate solutions over
    generations using selection, crossover, and mutation to find an
    optimal or near-optimal solution.

Q2. How is a chromosome represented in your program?
A2. As a permutation (vector<int>) of customer numbers 1 to 10,
    representing the order in which the delivery vehicle visits
    them. The warehouse (0) is automatically added at the start and
    end in the fitness function.

Q3. Why did you use Order Crossover (OX) instead of standard
    single-point crossover?
A3. In a delivery route (TSP), every customer must be visited
    exactly once. Standard crossover can create duplicate customers
    and miss others. Order Crossover copies a slice from Parent 1
    and fills the remaining unique customers in order from Parent 2.

Q4. Why do we need mutation? What kind of mutation did you use?
A4. Mutation introduces random diversity so the population does not
    get stuck in a local optimum. I used Swap Mutation (10% chance),
    which swaps two random customers while keeping the permutation
    valid.

Q5. What is Elitism and why did you include it?
A5. Elitism copies the best chromosome of the current generation
    directly into the next generation unchanged. It guarantees that
    the best distance found so far never gets lost or worse.

Q6. What is Tournament Selection?
A6. It picks two random chromosomes from the population and selects
    the one with the better fitness (shorter distance) to be a
    parent.

Q7. Why did you use "mt19937 rng(42)"?
A7. mt19937 is a high-quality C++ random number generator, and
    passing a fixed seed (42) makes the results reproducible every
    time the program runs.

Q8. Does a Genetic Algorithm guarantee the exact global optimal
    route?
A8. No, it is a metaheuristic—it is not mathematically guaranteed to
    find the absolute global optimum, but it consistently finds an
    optimal or very close to optimal route much faster than
    checking all N! permutations.

Q9. How do you plot the improvement in fitness over generations?
A9. The program exports every generation's best distance to a file
    called "fitness.csv" (Generation,Distance), which can be opened
    directly in Excel or plotted in Python (matplotlib) as a line
    graph.

Q10. What is the time and space complexity of your code?
A10. Time complexity is O(GEN * POP * N^2) and space complexity is
     O(POP * N).
*/
