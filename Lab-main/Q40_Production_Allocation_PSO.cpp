
#include <bits/stdc++.h>
using namespace std;

const int N = 9;
const int P = 20;

// Required quantities of three products
double demand[3] = {50,60,40};

// Machine capacities
double capacity[3] = {70,70,70};

// Production cost per unit
double cost[3][3] = {
    {2,3,4},
    {3,2,5},
    {4,3,2}
};

struct Particle {
    double x[N], v[N], best[N];
    double fitness, bestFitness;
};

double fitness(double x[]) {
    double totalCost = 0;
    double load[3] = {};
    double penalty = 0;

    for(int i = 0; i < 3; i++) {
        double produced = 0;

        for(int j = 0; j < 3; j++) {
            double q = x[i*3+j];

            produced += q;
            load[j] += q;
            totalCost += q*cost[i][j];
        }

        penalty += 1000*pow(produced-demand[i],2);
    }

    for(int j = 0; j < 3; j++) {
        if(load[j] > capacity[j])
            penalty += 1000*pow(load[j]-capacity[j],2);
    }

    double makespan = *max_element(load, load+3);

    return totalCost + makespan + penalty;
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[N], gFitness = 1e18;

    // Initialization
    for(int i = 0; i < P; i++) {
        for(int j = 0; j < N; j++) {
            p[i].x[j] = rand()%51;
            p[i].v[j] = 0;
            p[i].best[j] = p[i].x[j];
        }

        p[i].fitness = fitness(p[i].x);
        p[i].bestFitness = p[i].fitness;

        if(p[i].fitness < gFitness) {
            gFitness = p[i].fitness;
            copy(p[i].x, p[i].x+N, gBest);
        }
    }

    // PSO iterations
    for(int t = 0; t < 100; t++) {
        for(int i = 0; i < P; i++) {
            for(int j = 0; j < N; j++) {
                double r1 = (rand()%100)/100.0;
                double r2 = (rand()%100)/100.0;

                p[i].v[j] = 0.7*p[i].v[j]
                    + 1.5*r1*(p[i].best[j]-p[i].x[j])
                    + 1.5*r2*(gBest[j]-p[i].x[j]);

                p[i].x[j] += p[i].v[j];

                p[i].x[j] = max(0.0,
                    min(70.0, p[i].x[j]));
            }

            p[i].fitness = fitness(p[i].x);

            if(p[i].fitness < p[i].bestFitness) {
                p[i].bestFitness = p[i].fitness;
                copy(p[i].x, p[i].x+N, p[i].best);
            }

            if(p[i].fitness < gFitness) {
                gFitness = p[i].fitness;
                copy(p[i].x, p[i].x+N, gBest);
            }
        }
    }

    cout << "Production Allocation:\n";

    for(int i = 0; i < 3; i++) {
        cout << "Product " << i+1 << ": ";

        for(int j = 0; j < 3; j++)
            cout << gBest[i*3+j] << " ";

        cout << "\n";
    }

    cout << "Best Fitness: " << gFitness;

    return 0;
}


/*
=====================================================================
PROBLEM 40: PRODUCTION ALLOCATION OPTIMIZATION USING PARTICLE SWARM
            OPTIMIZATION (PSO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A factory needs to manufacture 3 different products (Product 1,
  Product 2, Product 3) using 3 machines (Machine 1, Machine 2,
  Machine 3).
- Required quantities (demand):
    * Product 1: 50 units
    * Product 2: 60 units
    * Product 3: 40 units   (Total = 150 units)
- Each machine has a maximum operating capacity of 70 units
  (total capacity = 210 units).
- Producing 1 unit of Product i on Machine j has a specific cost
  given by cost[i][j] (e.g., Product 1 costs 2 on Machine 1, 3 on
  Machine 2, and 4 on Machine 3).
- The goal is to decide how many units of each product to make on
  each machine so that:
    1. Every product's exact demand is met (50, 60, 40).
    2. No machine exceeds its capacity of 70 units.
    3. Total production cost AND completion time (makespan) are
       MINIMIZED.
- We use PARTICLE SWARM OPTIMIZATION (PSO) with 20 particles
  moving through a 9-dimensional space (3 products x 3 machines =
  9 quantities) over 100 iterations.

KEY PSO CONCEPTS IN THIS PROGRAM (very important for the viva):
1. PARTICLE POSITION (x[0..8]) & VELOCITY (v[0..8]):
   - A 3 x 3 production matrix flattened into a 1D array of size 9:
       x[i*3 + j] = quantity of Product i made on Machine j.
   - Velocity v[j] controls how each quantity adjusts each iteration.
2. PERSONAL BEST (pBest / best[]) & GLOBAL BEST (gBest[]):
   - pBest stores the best production plan and lowest fitness found
     by particle i so far.
   - gBest stores the best production plan and lowest fitness found
     across all 20 particles.
3. PSO UPDATE EQUATIONS & BOUNDARY CLAMPING:
   - Velocity:
       v = 0.7*v + 1.5*r1*(pBest - x) + 1.5*r2*(gBest - x)
     (0.7 inertia + 1.5 cognitive pull + 1.5 social pull, with
      random r1, r2 in [0.00, 0.99]).
   - Position + Clamping:
       x = max(0.0, min(70.0, x + v))
     keeps every allocation between 0 and 70 units (no negative
     production, and no single allocation above machine capacity).
4. FITNESS FUNCTION (Cost + Makespan + Penalties):
   - totalCost : sum of (q * cost[i][j]) across all 9 allocations.
   - makespan  : *max_element(load, load + 3), the load of the
                 busiest machine (represents total completion time).
   - penalty   :
       * Demand penalty: 1000 * (produced - demand[i])^2 for each
         product whose total doesn't match its required demand.
       * Capacity penalty: 1000 * (load[j] - capacity[j])^2 for
         each machine whose total load exceeds 70.
   - LOWER fitness = CHEAPER, FASTER, and VALID production plan.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, pow, max, min, max_element,
  copy, srand, rand, time) and skips writing std::.

SECTION 1: PROBLEM DATA & struct Particle
- const int N = 9; 9 decision variables (3 products x 3 machines).
- const int P = 20; 20 particles in the swarm.
- double demand[3] = {50, 60, 40}; required units per product.
- double capacity[3] = {70, 70, 70}; max units per machine.
- double cost[3][3]: unit production cost matrix (notice the
  cheapest cost for each product is on the diagonal: cost[0][0]=2,
  cost[1][1]=2, cost[2][2]=2).
- struct Particle stores:
    * x[N], v[N], best[N] : current production plan, velocity, and
      personal best plan.
    * fitness, bestFitness: current fitness and personal best
      fitness.

SECTION 2: fitness(double x[])
- Initializes totalCost = 0, load[3] = {} (all zeros), penalty = 0.
- Outer loop (i = 0..2 for products):
    * Starts produced = 0.
    * Inner loop (j = 0..2 for machines):
        - Reads q = x[i*3 + j].
        - Adds q to produced (product total) and load[j] (machine
          total), and adds q * cost[i][j] to totalCost.
    * Adds 1000 * pow(produced - demand[i], 2) to penalty.
- Machine capacity loop (j = 0..2):
    * If load[j] > capacity[j], adds
      1000 * pow(load[j] - capacity[j], 2) to penalty.
- Computes makespan = *max_element(load, load + 3).
- Returns totalCost + makespan + penalty.

SECTION 3: INITIALIZATION
- srand(time(0)); seeds the random number generator.
- Declares p[P] (20 particles), gBest[N], and gFitness = 1e18.
- For each particle i (0..19):
    * Initializes x[j] randomly in [0, 50] (rand() % 51), sets
      v[j] = 0, and copies x into best[].
    * Evaluates fitness and bestFitness; updates gBest and gFitness
      if particle i beats the global best so far.

SECTION 4: PSO ITERATIONS (100 ITERATIONS)
- Loops t from 0 to 99:
    * For each particle i and variable j (0..8):
        - Generates r1, r2 in [0, 0.99].
        - Updates v[j] using inertia (0.7), cognitive pull (1.5*r1),
          and social pull (1.5*r2).
        - Updates x[j] += v[j] and clamps to [0.0, 70.0].
    * Recomputes p[i].fitness.
    * Updates pBest if p[i].fitness < p[i].bestFitness.
    * Updates gBest if p[i].fitness < gFitness.

SECTION 5: DISPLAY OUTPUT
- Prints "Production Allocation:" as a 3 x 3 table (one row per
  Product showing how many units are made on Machines 1, 2, and 3)
  using gBest[i*3 + j], followed by "Best Fitness: " and gFitness.


=====================================================================
PART 3: DRY RUN (what happens during PSO iterations)
=====================================================================

- Ideal mathematical solution (for reference):
    * Product 1 -> 50 units on Machine 1 (cost 2 each = 100)
    * Product 2 -> 60 units on Machine 2 (cost 2 each = 120)
    * Product 3 -> 40 units on Machine 3 (cost 2 each = 80)
    * Total cost = 300, Machine loads = {50, 60, 40} (all <= 70),
      Makespan = 60, Penalty = 0 -> Ideal Fitness = 360!
- Iteration 0 (Initialization):
    * Random values in [0, 50] for all 9 slots mean each product's
      sum is around 75 instead of 50/60/40, and machines get
      overloaded (> 70), producing huge penalties in the millions.
- Iterations 1 to 100:
    * Particles with smaller demand and capacity violations quickly
      become pBest and gBest, pulling the swarm into the valid
      region.
    * Once penalties drop toward 0, PSO shifts units toward the
      cheapest machines (diagonal costs of 2) while balancing
      machine loads to keep makespan low.

EXAMPLE OUTPUT:
  Production Allocation:
  Product 1: ... ... ...
  Product 2: ... ... ...
  Product 3: ... ... ...
  Best Fitness: ...


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have used Particle Swarm Optimization to
optimize a 3-product, 3-machine production allocation plan. Each
of the 20 particles has a 9-element position vector representing
the flattened 3 by 3 production matrix, where x[i*3 + j] is the
quantity of Product i assigned to Machine j. The fitness function
combines total production cost, makespan (the maximum load across
the 3 machines), and squared penalties of 1000x for any product
demand mismatch or machine capacity overload above 70. Over 100
iterations, particles update velocity and position using inertia
0.7, cognitive weight 1.5 toward pBest, and social weight 1.5
toward gBest, with positions clamped between 0 and 70. Finally,
the program prints the optimized 3 by 3 production plan and its
best fitness score."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(T = 100 iterations, P = 20 particles, N = 9 allocations)

TIME COMPLEXITY: O(T * P * N)
- In each of the T iterations, we update velocity, position, and
  fitness across all P particles and N variables in O(N) time per
  particle.

SPACE COMPLEXITY: O(P * N)
- Storing P particles (each with x, v, and best arrays of size N)
  plus gBest of size N takes O(P * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. Why is N equal to 9 in this program?
A1. Because there are 3 products and 3 machines (3 x 3 = 9). Each
    particle flattens this 3 x 3 allocation table into a 1D array
    of length 9 using the index formula i * 3 + j.

Q2. What are the three components inside your fitness function?
A2. 1. totalCost: sum of units * cost[i][j].
    2. makespan: maximum load among the 3 machines (completion time).
    3. penalty: 1000 * squared error for any product demand mismatch
       or any machine exceeding its capacity of 70.

Q3. What does "*max_element(load, load + 3)" calculate?
A3. It finds the highest total load among the 3 machines, which
    represents the makespan (total completion time of the factory).

Q4. How are non-negative production and machine capacity bounds
    enforced on individual allocations?
A4. After updating x[j] += v[j], we clamp every element to
    [0.0, 70.0] using "max(0.0, min(70.0, p[i].x[j]))", and the
    fitness function penalizes any machine whose combined load
    across all 3 products exceeds 70.

Q5. What is the role of pBest and gBest in PSO?
A5. pBest remembers the best production plan found by an individual
    particle so far, while gBest remembers the best plan found by
    the entire swarm. Together they guide particle velocities
    toward lower-cost, valid schedules.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(T * P * N) and space complexity is
    O(P * N).
*/
