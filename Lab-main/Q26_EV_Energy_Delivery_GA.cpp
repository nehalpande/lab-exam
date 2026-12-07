#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 30;
const int M = 10;
const int POP = 50;
const int GEN = 200;

using Chromosome = vector<int>;

vector<Chromosome> population;

int demand[N];
int energy[N];

int capacity[M] = {
    40, 45, 50, 40, 45,
    50, 40, 45, 50, 45
};

int battery[M] = {
    60, 65, 70, 60, 65,
    70, 60, 65, 70, 65
};

// Energy efficiency multiplier
double efficiency[M] = {
    1.0, 0.9, 0.8, 1.1, 0.9,
    0.8, 1.0, 0.9, 0.8, 1.0
};

mt19937 rng(42);

// 2. Fitness function
double fitness(Chromosome c)
{
    int load[M] = {0};
    double used[M] = {0};

    double totalEnergy = 0;
    double penalty = 0;

    for (int i = 0; i < N; i++)
    {
        int v = c[i];

        load[v] += demand[i];
        used[v] += energy[i] * efficiency[v];
    }

    for (int v = 0; v < M; v++)
    {
        totalEnergy += used[v];

        // Carrying capacity constraint
        if (load[v] > capacity[v])
            penalty += 1000 *
                       (load[v] - capacity[v]);

        // Battery capacity constraint
        if (used[v] > battery[v])
            penalty += 1000 *
                       (used[v] - battery[v]);
    }

    return totalEnergy + penalty;
}

// 3. Initialize population
void initializePopulation()
{
    for (int i = 0; i < POP; i++)
    {
        Chromosome c(N);

        for (int j = 0; j < N; j++)
            c[j] = rng() % M;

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

// 5. One-point crossover
Chromosome crossover(Chromosome p1,
                     Chromosome p2)
{
    Chromosome child(N);

    int point = rng() % N;

    for (int i = 0; i < N; i++)
    {
        if (i < point)
            child[i] = p1[i];
        else
            child[i] = p2[i];
    }

    return child;
}

// 6. Mutation
void mutation(Chromosome &c)
{
    if (rng() % 100 < 20)
    {
        int index = rng() % N;

        c[index] = rng() % M;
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
    double totalEnergy = 0;
    bool valid = true;

    cout << "--- Electric Vehicle Allocation ---\n";

    for (int v = 0; v < M; v++)
    {
        int load = 0;
        double used = 0;

        cout << "Vehicle " << v+1 << ": Depot";

        for (int i = 0; i < N; i++)
        {
            if (best[i] == v)
            {
                cout << " -> C" << i+1;

                load += demand[i];
                used += energy[i] * efficiency[v];
            }
        }

        cout << " -> Depot\n";

        cout << "Load: " << load
             << "/" << capacity[v] << endl;

        cout << "Energy: " << used
             << "/" << battery[v] << "\n\n";

        totalEnergy += used;

        if (load > capacity[v] ||
            used > battery[v] + 1e-9)
            valid = false;
    }

    cout << "Total Energy Consumption: "
         << totalEnergy << " kWh\n";

    if (valid)
        cout << "All constraints satisfied!\n";
    else
        cout << "Capacity or battery violations remain.\n";
}

// 9. Main function
int main()
{
    // Generate sample customer requirements
    for (int i = 0; i < N; i++)
    {
        demand[i] = 5 + i % 6;
        energy[i] = 8 + i % 7;
    }

    Chromosome best = geneticAlgorithm();

    display(best);

    return 0;
}


/*
=====================================================================
PROBLEM 26: ELECTRIC VEHICLE DELIVERY OPTIMIZATION USING GENETIC
            ALGORITHM
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A delivery company has 10 electric vehicles (EVs) and 30 customers
  (C1 to C30).
- Every customer has a package weight (demand) and a base energy
  requirement.
- Every EV has:
    1. A carrying CAPACITY limit (max package weight).
    2. A BATTERY limit (max energy in kWh).
    3. An EFFICIENCY multiplier (e.g., 0.8 means it uses 20% less
       energy than normal; 1.1 means it uses 10% more energy).
- The goal is to assign ALL 30 customers to the 10 EVs so that:
    * Total energy consumption is MINIMIZED.
    * No vehicle exceeds its carrying capacity.
    * No vehicle exceeds its battery capacity.
- With 10 vehicles and 30 customers, there are 10^30 possible
  allocations! Checking all of them is impossible, so we use a
  GENETIC ALGORITHM (GA) to find an energy-efficient, valid plan.

KEY GA TERMS IN THIS PROGRAM (very important for the viva):
1. CHROMOSOME:
   - A vector of 30 integers (one for each customer).
   - Each number is a vehicle index from 0 to 9.
   - Example: c[0] = 2 means Customer 1 is assigned to Vehicle 3.
   - Because every index 0..29 holds a vehicle number, ALL 30
     customers are automatically assigned to a vehicle!
2. FITNESS FUNCTION (Energy + Penalty):
   - Calculates two things (LOWER value = BETTER solution):
       a. TOTAL ENERGY: sum of (energy[i] * efficiency[v]) for all
          customers assigned to each vehicle v.
       b. PENALTY: if any vehicle's load > capacity[v], add
          1000 * excess_load. If any vehicle's energy > battery[v],
          add 1000 * excess_energy.
   - The huge 1000x penalty forces the GA to fix all capacity and
     battery violations first, and then minimize total energy by
     preferring more energy-efficient vehicles (efficiency 0.8, 0.9).
3. SELECTION (Tournament Selection):
   - Picks 2 random chromosomes from the population and chooses the
     one with the LOWER fitness (less energy / fewer violations) as
     a parent.
4. CROSSOVER (One-Point Crossover):
   - Picks a random cut point in the 30-customer vector. Copies
     assignments before the cut from Parent 1, and after the cut
     from Parent 2.
5. MUTATION (Random Reset Mutation):
   - With a 20% chance, picks 1 random customer and reassigns them
     to a random vehicle (0 to 9). This adds diversity and helps
     escape local minima.
6. ELITISM:
   - Copies the single BEST chromosome directly into the next
     generation unchanged so our best solution never gets worse.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, mt19937) and lets
  us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 30; 30 customers.
- const int M = 10; 10 electric vehicles.
- const int POP = 50; 50 chromosomes per generation.
- const int GEN = 200; evolve for 200 generations.
- using Chromosome = vector<int>; clean name for an allocation.
- int demand[N], energy[N]; package weight and base energy for each
  customer (filled in main()).
- int capacity[M], battery[M]; max weight and max battery (kWh) for
  each of the 10 EVs.
- double efficiency[M]; energy multiplier for each EV (smaller is
  more efficient: 0.8 is best, 1.1 is least efficient).
- mt19937 rng(42); random number generator with fixed seed 42 for
  reproducible results.

SECTION 2: fitness(Chromosome c)
- Creates load[M] = {0} and used[M] = {0} to track each EV's total
  weight and energy.
- Loop 1 (Customers 0 to 29): looks up vehicle v = c[i], adds
  demand[i] to load[v], and adds energy[i] * efficiency[v] to
  used[v].
- Loop 2 (Vehicles 0 to 9):
    * Adds used[v] to totalEnergy.
    * If load[v] > capacity[v], adds 1000 * (load[v] - capacity[v])
      to penalty.
    * If used[v] > battery[v], adds 1000 * (used[v] - battery[v])
      to penalty.
- Returns totalEnergy + penalty.

SECTION 3: initializePopulation()
- Creates POP (50) random chromosomes. For each customer j (0..29),
  assigns a random vehicle from 0 to 9 (rng() % M).

SECTION 4: selection()
- Binary Tournament Selection: picks 2 random chromosomes (a and b)
  and returns whichever has the smaller fitness value.

SECTION 5: crossover(Chromosome p1, Chromosome p2)
- One-Point Crossover: picks a random split index "point" (0..29).
  Takes p1[0 .. point-1] and p2[point .. 29] to form child.

SECTION 6: mutation(Chromosome &c)
- With 20% probability (rng() % 100 < 20), picks a random customer
  index and reassigns them to a random vehicle (rng() % M).

SECTION 7: geneticAlgorithm()
1. Calls initializePopulation() and sets best = population[0].
2. Loops for GEN (200) generations:
     a. Updates best if any chromosome has a lower fitness value.
     b. Creates newPopulation and adds best first (ELITISM).
     c. Fills the remaining 49 spots using selection(), crossover(),
        and mutation().
     d. Replaces population with newPopulation.
3. Does one final scan to update best and returns it.

SECTION 8: display(Chromosome best)
- Loops through each vehicle v (0 to 9):
    * Prints "Vehicle v+1: Depot -> C... -> Depot" for all
      customers assigned to vehicle v.
    * Prints that vehicle's Load/Capacity and Energy/Battery.
    * Checks if load > capacity[v] or used > battery[v] + 1e-9
      (the tiny 1e-9 avoids floating-point rounding bugs).
- Prints Total Energy Consumption in kWh and confirms whether all
  constraints are satisfied.

SECTION 9: main()
- Generates sample customer data using modulo:
    * demand[i] = 5 + i % 6  (weights between 5 and 10)
    * energy[i] = 8 + i % 7  (base energy between 8 and 14)
- Runs geneticAlgorithm() and passes best to display().


=====================================================================
PART 3: DRY RUN (how evolution works in this program)
=====================================================================

- Customer totals: 30 customers with demand 5..10 (total weight
  around 225) and base energy 8..14 (total base energy around 325).
- Fleet totals: 10 EVs with combined capacity = 450 and combined
  battery = 650 kWh (plenty of room if balanced well).
- Generation 1: Random allocations overload some vehicles (triggering
  huge +1000 penalties) and assign customers to inefficient EVs
  (efficiency 1.0 or 1.1).
- Early generations: Tournament selection quickly eliminates
  overloaded vehicles.
- Later generations (up to 200): Once penalty drops to 0, the GA
  shifts customers toward the most efficient vehicles (efficiency
  0.8 and 0.9) up to their capacity/battery limits, lowering Total
  Energy Consumption significantly.
- Final Output: Prints all 10 vehicle routes (Depot -> C... ->
  Depot), each vehicle's Load and Energy within limits, Total
  Energy Consumption in kWh, and "All constraints satisfied!".


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have solved the electric vehicle delivery
optimization problem for 10 EVs and 30 customers using a Genetic
Algorithm. Each chromosome is a vector of 30 integers from 0 to 9,
where each value specifies which vehicle serves that customer—so
every customer is guaranteed to be assigned. The fitness function
computes total energy consumption using each vehicle's efficiency
multiplier and adds a heavy penalty of 1000 per unit of excess
weight or excess battery usage. Starting with 50 random allocations,
the algorithm evolves for 200 generations using tournament selection,
one-point crossover, 20% random-reset mutation, and elitism. It
produces a valid, energy-efficient fleet allocation that satisfies
all carrying capacity and battery constraints."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(GEN = 200 generations, POP = 50 chromosomes, N = 30 customers,
 M = 10 vehicles)

TIME COMPLEXITY: O(GEN * POP * (N + M))
- In each of the GEN generations, we evaluate fitness in O(N + M)
  and perform one-point crossover in O(N) for POP chromosomes.

SPACE COMPLEXITY: O(POP * N + M)
- Storing the population of POP chromosomes (length N) takes
  O(POP * N) memory, and the vehicle arrays take O(M) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How is a chromosome represented in this EV delivery problem?
A1. As a vector of 30 integers (one per customer), where each value
    is a vehicle index from 0 to 9. This automatically ensures all
    30 customers are assigned to a vehicle.

Q2. How are vehicle capacity and battery constraints handled in
    your Genetic Algorithm?
A2. Through a penalty method in the fitness function. If a vehicle
    exceeds its carrying capacity or battery limit, we add 1000
    times the excess amount to its fitness, which strongly pushes
    the GA toward valid solutions.

Q3. Why is there an "efficiency[]" array for the vehicles?
A3. Different EVs have different energy efficiency multipliers
    (0.8 to 1.1). Multiplying customer energy by efficiency[v]
    lets the GA save energy by assigning more deliveries to the
    most efficient vehicles (0.8 and 0.9) first.

Q4. Why did you use One-Point Crossover instead of Order Crossover?
A4. Because multiple customers are assigned to the same vehicle
    (duplicate vehicle numbers are expected), so the chromosome is
    not a permutation. One-Point Crossover is simple, fast (O(N)),
    and always produces a valid assignment.

Q5. Why is the mutation rate 20% here instead of 10%?
A5. Because the search space is larger (30 customers and 10
    vehicles = 10^30 combinations), a slightly higher mutation rate
    (20%) helps explore more vehicle reassignments and avoid getting
    stuck in a local minimum.

Q6. Why did you write "used > battery[v] + 1e-9" in display()?
A6. Because "used" is a floating-point (double) number. Adding a
    tiny tolerance (1e-9 = 0.000000001) prevents false violation
    warnings caused by tiny computer decimal rounding errors (like
    60.00000000000001 vs 60.0).

Q7. What is Elitism and why is it used?
A7. Elitism copies the best chromosome of each generation straight
    into the next generation unchanged, guaranteeing that the best
    energy score found so far is never lost.

Q8. What is the time and space complexity of your code?
A8. Time complexity is O(GEN * POP * (N + M)) and space complexity
    is O(POP * N + M).
*/
