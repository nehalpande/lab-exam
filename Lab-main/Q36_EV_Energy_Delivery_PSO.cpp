
#include <bits/stdc++.h>
using namespace std;

const int N = 10;
const int P = 20;

struct Particle {
    double x[N], v[N], best[N];
    double fitness, bestFitness;
};

double demand = 300;
double battery = 40;

double fitness(double x[]) {
    double total = 0, cost = 0;
    double penalty = 0;

    for(int i = 0; i < N; i++) {
        total += x[i];
        cost += x[i] * (1 + 0.01*i);

        if(x[i] > battery)
            penalty += 1000;
    }

    penalty += 100 * abs(total-demand);

    return cost + penalty;
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[N], gFitness = 1e9;

    // Initialization
    for(int i = 0; i < P; i++) {
        for(int j = 0; j < N; j++) {
            p[i].x[j] = 30 + rand()%11;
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

    // PSO
    for(int t = 0; t < 100; t++) {
        for(int i = 0; i < P; i++) {
            for(int j = 0; j < N; j++) {
                double r1 = (rand()%100)/100.0;
                double r2 = (rand()%100)/100.0;

                p[i].v[j] = 0.7*p[i].v[j]
                    + 1.5*r1*(p[i].best[j]-p[i].x[j])
                    + 1.5*r2*(gBest[j]-p[i].x[j]);

                p[i].x[j] += p[i].v[j];
                p[i].x[j] = max(0.0, min(40.0, p[i].x[j]));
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

    cout << "Vehicle Energy Allocation:\n";

    for(int i = 0; i < N; i++)
        cout << "Vehicle " << i+1 << ": "
             << gBest[i] << " units\n";

    cout << "Total Energy: ";
    double total = 0;
    for(double x : gBest) total += x;

    cout << total << "\nFitness: " << gFitness;

    return 0;
}



/*
=====================================================================
PROBLEM 36: ELECTRIC VEHICLE FLEET ENERGY OPTIMIZATION USING
            PARTICLE SWARM OPTIMIZATION (PSO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A logistics company operates 10 electric vehicles (EVs) to serve
  delivery routes requiring a total energy/delivery demand of
  300 units (demand = 300).
- Each vehicle has a battery capacity limit of 40 units
  (battery = 40), and each vehicle i has a slightly different
  energy cost factor (1 + 0.01 * i)—earlier vehicles have lower
  cost factors (1.00, 1.01, ...), while later vehicles have higher
  cost factors (up to 1.09).
- The goal is to allocate energy/work x[0..9] across the 10 EVs so
  that:
    1. Total allocated energy equals the 300-unit demand.
    2. No vehicle exceeds its 40-unit battery limit.
    3. Weighted energy cost is MINIMIZED.
- We use PARTICLE SWARM OPTIMIZATION (PSO) with 20 particles
  moving through a 10-dimensional space (one dimension per EV) over
  100 iterations.

KEY PSO CONCEPTS IN THIS PROGRAM (very important for the viva):
1. PARTICLE POSITION (x[j]) & VELOCITY (v[j]):
   - Position x[j] is the energy allocated to Vehicle j (0.0 to 40.0).
   - Velocity v[j] controls how x[j] changes each iteration.
2. PERSONAL BEST (pBest / best[]) & GLOBAL BEST (gBest[]):
   - pBest stores the best energy allocation and lowest fitness
     found by particle i so far.
   - gBest stores the best energy allocation and lowest fitness
     found by ANY particle in the swarm.
3. PSO UPDATE EQUATIONS:
   - Velocity:
       v = 0.7*v + 1.5*r1*(pBest - x) + 1.5*r2*(gBest - x)
     (0.7 inertia + 1.5 cognitive pull + 1.5 social pull, with random
      r1, r2 in [0.00, 0.99]).
   - Position + Boundary Clamp:
       x = max(0.0, min(40.0, x + v))
     keeps every vehicle's allocation within [0, 40] units.
4. FITNESS FUNCTION (Energy Cost + Constraint Penalties):
   - Sums "total += x[i]" and weighted energy cost
     "cost += x[i] * (1 + 0.01 * i)".
   - Adds +1000 penalty for each vehicle with x[i] > battery (40).
   - Adds 100 * abs(total - demand) penalty if the sum across all 10
     vehicles differs from 300.
   - LOWER fitness = BETTER allocation.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, abs, max, min, copy, srand,
  rand, time) and skips writing std::.

SECTION 1: PROBLEM DATA & struct Particle
- const int N = 10; 10 electric vehicles.
- const int P = 20; 20 particles in the swarm.
- double demand = 300; total energy/delivery demand required.
- double battery = 40; maximum battery capacity per vehicle.
- struct Particle stores:
    * x[N], v[N], best[N] : current allocation, velocity, and
      personal best allocation.
    * fitness, bestFitness: current fitness and personal best
      fitness.

SECTION 2: fitness(double x[])
- Loops i from 0 to N - 1:
    * Accumulates total energy allocated across all 10 vehicles.
    * Accumulates weighted cost using multiplier (1 + 0.01 * i).
    * If x[i] > battery (40), adds 1000 to penalty.
- Adds 100 * abs(total - demand) to penalize any mismatch with
  300 units.
- Returns cost + penalty.

SECTION 3: INITIALIZATION
- srand(time(0)); seeds the random number generator.
- Creates p[P] (20 particles), gBest[N], and sets gFitness = 1e9.
- For each particle i (0..19):
    * Initializes x[j] randomly between 30 and 40 (30 + rand()%11),
      sets v[j] = 0, and copies x into best[].
    * Evaluates fitness and bestFitness; updates gBest and gFitness
      if particle i has a lower fitness than gFitness.

SECTION 4: PSO ITERATIONS (100 ITERATIONS)
- Loops t from 0 to 99:
    * For each particle i and vehicle j:
        - Picks random r1, r2 in [0, 0.99].
        - Updates v[j] using inertia (0.7), personal best pull
          (1.5*r1), and global best pull (1.5*r2).
        - Updates x[j] += v[j] and clamps to [0.0, 40.0].
    * Recomputes p[i].fitness.
    * Updates pBest if p[i].fitness < p[i].bestFitness.
    * Updates gBest if p[i].fitness < gFitness.

SECTION 5: DISPLAY OUTPUT
- Prints the allocated energy (in units) for Vehicle 1 to 10 from
  gBest[].
- Sums all elements of gBest and prints Total Energy and Fitness.


=====================================================================
PART 3: DRY RUN (what happens during initialization & PSO)
=====================================================================

- Initial state:
    * Each vehicle starts around 30..40 units (say total ~350
      units). Since 350 != 300, "abs(total - demand)" is ~50,
      adding a 100 * 50 = 5000 penalty!
- Iterations 1 to 100:
    * Particles with total energy closer to 300 have much lower
      penalties and become gBest.
    * Velocity updates pull other particles toward pBest and gBest
      while staying clamped inside [0.0, 40.0].
    * Once total energy approaches 300 (zero demand penalty) and
      no vehicle exceeds 40 (zero battery penalty), PSO favors
      lower-index vehicles with smaller cost multipliers (1.00 +
      0.01*i) to minimize cost.

EXAMPLE OUTPUT:
  Vehicle Energy Allocation:
  Vehicle 1: ... units
  ...
  Vehicle 10: ... units
  Total Energy: 300
  Fitness: ...


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have used Particle Swarm Optimization to
allocate energy across 10 electric vehicles to meet a 300-unit
demand while respecting a 40-unit battery limit per vehicle. Each
of the 20 particles represents a 10-vehicle energy allocation and
updates its velocity and position using inertia 0.7, cognitive
weight 1.5 toward pBest, and social weight 1.5 toward gBest, with
positions clamped between 0 and 40. The fitness function computes
weighted energy consumption plus penalties for exceeding battery
capacity or missing the 300-unit total demand. Over 100 iterations,
the swarm minimizes fitness and outputs the optimized per-vehicle
energy allocation and total energy."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(T = 100 iterations, P = 20 particles, N = 10 vehicles)

TIME COMPLEXITY: O(T * P * N)
- Each of the T iterations loops over all P particles and N
  vehicles to update velocity, position, and fitness in O(N) time
  per particle.

SPACE COMPLEXITY: O(P * N)
- Storing P particles (each with x, v, and best arrays of size N)
  plus gBest of size N takes O(P * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How is a particle represented in this EV energy PSO?
A1. As a struct containing arrays x[10] (current energy allocation
    per vehicle), v[10] (velocity), and best[10] (personal best
    pBest), along with fitness and bestFitness.

Q2. How are battery capacity and demand constraints handled in
    fitness()?
A2. Through penalty terms added to the weighted energy cost: +1000
    if any vehicle's energy exceeds the battery limit (40), and
    100 * abs(total - demand) if the sum across all 10 vehicles
    differs from 300.

Q3. How are the minimum and maximum energy limits enforced on a
    vehicle?
A3. After adding velocity v[j] to position x[j], we clamp it using
    "max(0.0, min(40.0, p[i].x[j]))" so it stays between 0 and 40
    units.

Q4. What do pBest and gBest do during the 100 PSO iterations?
A4. pBest tracks the best allocation and lowest fitness seen by an
    individual particle, while gBest tracks the best allocation and
    lowest fitness across the whole swarm, guiding particles toward
    lower-cost, valid allocations.

Q5. Why does the cost formula multiply x[i] by "(1 + 0.01 * i)"?
A5. It models differences in energy cost across vehicles in the
    fleet, encouraging the optimizer to shift load toward lower-cost
    vehicles when constraints are satisfied.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(T * P * N) and space complexity is
    O(P * N).
*/
