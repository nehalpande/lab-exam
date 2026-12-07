
#include <bits/stdc++.h>
using namespace std;

const int N = 5, P = 20;

double demand[N] = {20, 30, 25, 35, 40};
double capacity[N] = {30, 40, 35, 45, 50};
double energy[N] = {2, 3, 2.5, 4, 3.5};

struct Particle {
    double x[N], v[N], best[N];
    double fit, bestFit;
};

double fitness(double x[]) {
    double cost = 0, penalty = 0;

    for(int i = 0; i < N; i++) {
        cost += x[i] * energy[i];

        if(x[i] < demand[i])
            penalty += 1000 * pow(demand[i]-x[i], 2);

        if(x[i] > capacity[i])
            penalty += 1000 * pow(x[i]-capacity[i], 2);
    }

    return cost + penalty;
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[N], gFit = 1e18;

    for(int i = 0; i < P; i++) {
        for(int j = 0; j < N; j++) {
            p[i].x[j] = demand[j] +
                (rand()%100)/100.0 *
                (capacity[j]-demand[j]);

            p[i].v[j] = 0;
            p[i].best[j] = p[i].x[j];
        }

        p[i].fit = fitness(p[i].x);
        p[i].bestFit = p[i].fit;

        if(p[i].fit < gFit) {
            gFit = p[i].fit;
            copy(p[i].x, p[i].x+N, gBest);
        }
    }

    for(int t = 0; t < 100; t++) {
        for(int i = 0; i < P; i++) {
            for(int j = 0; j < N; j++) {
                double r1 = (rand()%100)/100.0;
                double r2 = (rand()%100)/100.0;

                p[i].v[j] = 0.7*p[i].v[j]
                    + 1.5*r1*(p[i].best[j]-p[i].x[j])
                    + 1.5*r2*(gBest[j]-p[i].x[j]);

                p[i].x[j] += p[i].v[j];

                p[i].x[j] = max(demand[j],
                    min(capacity[j], p[i].x[j]));
            }

            p[i].fit = fitness(p[i].x);

            if(p[i].fit < p[i].bestFit) {
                p[i].bestFit = p[i].fit;
                copy(p[i].x, p[i].x+N, p[i].best);
            }

            if(p[i].fit < gFit) {
                gFit = p[i].fit;
                copy(p[i].x, p[i].x+N, gBest);
            }
        }
    }

    cout << "Optimized Water Distribution:\n";

    for(int i = 0; i < N; i++)
        cout << "Area " << i+1 << ": "
             << gBest[i] << " units\n";

    cout << "Total Pumping Energy: " << gFit;

    return 0;
}




/*
=====================================================================
PROBLEM 41: MUNICIPAL WATER DISTRIBUTION OPTIMIZATION USING
            PARTICLE SWARM OPTIMIZATION (PSO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A municipality supplies water to 5 residential areas (Area 1 to
  Area 5) using pipelines and pumps.
- Each area has:
    1. A MINIMUM water demand    : {20, 30, 25, 35, 40} units.
    2. A MAXIMUM pipeline capacity: {30, 40, 35, 45, 50} units.
    3. A pumping ENERGY cost/unit : {2, 3, 2.5, 4, 3.5}.
- The goal is to decide how much water x[0..4] to pump to each
  residential area so that:
    * Every area gets AT LEAST its minimum demand (x[i] >= demand[i]).
    * No pipeline exceeds its maximum capacity (x[i] <= capacity[i]).
    * Total pumping energy is MINIMIZED.
- We use PARTICLE SWARM OPTIMIZATION (PSO) with 20 particles
  moving through a 5-dimensional space (one dimension per area)
  over 100 iterations.

KEY PSO CONCEPTS IN THIS PROGRAM (very important for the viva):
1. PARTICLE POSITION (x[j]) & VELOCITY (v[j]):
   - Position x[j] is the water flow (in units) supplied to Area j.
   - Velocity v[j] controls how x[j] changes each iteration.
2. PERSONAL BEST (pBest / best[]) & GLOBAL BEST (gBest[]):
   - pBest stores the best water distribution and lowest fitness
     found by particle i so far.
   - gBest stores the best water distribution and lowest fitness
     found across all 20 particles.
3. PSO UPDATE EQUATIONS & BOUNDARY CLAMPING:
   - Velocity:
       v = 0.7*v + 1.5*r1*(pBest - x) + 1.5*r2*(gBest - x)
     (0.7 inertia + 1.5 cognitive pull + 1.5 social pull, with
      random r1, r2 in [0.00, 0.99]).
   - Position + Clamping:
       x = max(demand[j], min(capacity[j], x + v))
     strictly keeps every area's water flow between its minimum
     demand and maximum pipeline capacity!
4. FITNESS FUNCTION (Pumping Energy + Safety Penalties):
   - Computes total pumping energy: sum of (x[i] * energy[i]).
   - Also includes safety penalties of 1000 * squared violation if
     x[i] < demand[i] or x[i] > capacity[i].
   - LOWER fitness = LOWER pumping energy cost.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, pow, max, min, copy, srand,
  rand, time) and skips writing std::.

SECTION 1: PROBLEM DATA & struct Particle
- const int N = 5; 5 residential areas.
- const int P = 20; 20 particles in the swarm.
- double demand[N], capacity[N], energy[N]; minimum demand,
  maximum pipeline capacity, and pumping energy per unit for each
  of the 5 areas.
- struct Particle stores:
    * x[N], v[N], best[N] : current water flow, velocity, and
      personal best flow.
    * fit, bestFit        : current fitness and personal best
      fitness.

SECTION 2: fitness(double x[])
- Loops i from 0 to N - 1:
    * Adds x[i] * energy[i] to cost.
    * If x[i] < demand[i], adds 1000 * pow(demand[i] - x[i], 2)
      to penalty.
    * If x[i] > capacity[i], adds 1000 * pow(x[i] - capacity[i], 2)
      to penalty.
- Returns cost + penalty.

SECTION 3: INITIALIZATION
- srand(time(0)); seeds the random number generator.
- Creates p[P] (20 particles), gBest[N], and sets gFit = 1e18.
- For each particle i (0..19):
    * Initializes x[j] randomly inside the valid range
      [demand[j], capacity[j]] using:
      demand[j] + (rand()%100)/100.0 * (capacity[j] - demand[j]).
    * Sets initial velocity v[j] = 0 and copies x into best[].
    * Evaluates fit and bestFit; updates gBest and gFit if
      particle i beats the global best so far.

SECTION 4: PSO ITERATIONS (100 ITERATIONS)
- Loops t from 0 to 99:
    * For each particle i and area j (0..4):
        - Generates r1, r2 in [0, 0.99].
        - Updates v[j] using inertia (0.7), cognitive pull (1.5*r1),
          and social pull (1.5*r2).
        - Updates x[j] += v[j] and clamps to [demand[j], capacity[j]].
    * Recomputes p[i].fit.
    * Updates pBest if p[i].fit < p[i].bestFit.
    * Updates gBest if p[i].fit < gFit.

SECTION 5: DISPLAY OUTPUT
- Prints "Optimized Water Distribution:" for Areas 1 to 5 from
  gBest[], followed by "Total Pumping Energy: " and gFit.


=====================================================================
PART 3: DRY RUN (what happens during PSO iterations)
=====================================================================

- Ideal mathematical minimum (supplying exact demand to every area
  so zero extra water is wasted):
    * Area 1: 20 * 2.0 =  40.0
    * Area 2: 30 * 3.0 =  90.0
    * Area 3: 25 * 2.5 =  62.5
    * Area 4: 35 * 4.0 = 140.0
    * Area 5: 40 * 3.5 = 140.0
    Total Minimum Pumping Energy = 472.5 units!
- Iteration 0 (Initialization):
    * Random flows between demand and capacity (e.g., {25, 35, 30,
      40, 45}) waste extra pumping energy (around 550–600).
- Iterations 1 to 100:
    * Particles with smaller flows (closer to demand[]) have lower
      pumping energy and become pBest and gBest.
    * Clamping "max(demand[j], min(capacity[j], ...))" ensures no
      area ever drops below its minimum demand.
    * Over 100 iterations, gBest converges right to the exact
      demands {20, 30, 25, 35, 40} and gFit converges to 472.5!

EXAMPLE OUTPUT:
  Optimized Water Distribution:
  Area 1: 20 units
  Area 2: 30 units
  Area 3: 25 units
  Area 4: 35 units
  Area 5: 40 units
  Total Pumping Energy: 472.5


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have used Particle Swarm Optimization to
minimize municipal water pumping energy across 5 residential areas.
Each of the 20 particles has a 5-element position vector
representing the water flow allocated to each area. Particles are
initialized within each area's valid [demand, capacity] range and
updated over 100 iterations using inertia 0.7, cognitive weight 1.5
toward pBest, and social weight 1.5 toward gBest, with boundary
clamping between demand[j] and capacity[j]. The fitness function
computes total pumping energy plus squared penalties for any
constraint violation. Over 100 iterations, the swarm converges to
the minimum-energy water distribution of 472.5 units while
satisfying every area's demand and pipeline capacity."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(T = 100 iterations, P = 20 particles, N = 5 residential areas)

TIME COMPLEXITY: O(T * P * N)
- Each of the T iterations loops over all P particles and N areas
  to update velocity, position, and fitness in O(N) time per
  particle.

SPACE COMPLEXITY: O(P * N)
- Storing P particles (each with x, v, and best arrays of size N)
  plus gBest of size N takes O(P * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How is a particle represented in this water distribution PSO?
A1. As a struct containing arrays x[5] (water flow per area), v[5]
    (velocity), and best[5] (personal best pBest), along with fit
    and bestFit.

Q2. How are both minimum water demand and maximum pipeline capacity
    enforced?
A2. In two ways: first, positions are strictly clamped inside
    [demand[j], capacity[j]] using
    "max(demand[j], min(capacity[j], p[i].x[j]))" after every
    update; second, fitness() also includes 1000x squared penalties
    for any demand or capacity violation.

Q3. Why does the optimal solution converge to exact demand values
    {20, 30, 25, 35, 40}?
A3. Because every unit of water pumped costs positive energy
    (energy[i] > 0). Pumping more than demand[i] only increases
    energy cost without any benefit, so PSO drives every area's
    flow down to its minimum allowed value, demand[i].

Q4. Why is the initial position generated using
    "demand[j] + (rand()%100)/100.0 * (capacity[j] - demand[j])"?
A4. (rand() % 100) / 100.0 produces a random decimal in [0.00, 0.99].
    Scaling by (capacity[j] - demand[j]) and adding demand[j]
    guarantees every particle starts inside the feasible range.

Q5. What is the role of pBest and gBest in PSO?
A5. pBest remembers the lowest-energy distribution found by an
    individual particle, while gBest remembers the lowest-energy
    distribution found by the entire swarm. Together they guide
    particle velocities toward the global minimum.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(T * P * N) and space complexity is
    O(P * N).
*/
