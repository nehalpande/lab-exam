
#include <bits/stdc++.h>
using namespace std;

const int N = 5;
const int P = 20;

double demand = 500;
double capacity[N] = {150,150,120,100,100};
double a[N] = {0.01,0.02,0.015,0.03,0.025};
double b[N] = {5,4,6,3,5};

struct Particle {
    double x[N], v[N], best[N];
    double fitness, bestFitness;
};

double fitness(double x[]) {
    double total = 0, cost = 0;

    for(int i = 0; i < N; i++) {
        total += x[i];
        cost += a[i]*x[i]*x[i] + b[i]*x[i];
    }

    double penalty = 10000*pow(total-demand,2);

    return cost + penalty;
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[N], gFitness = 1e18;

    // Initialization
    for(int i = 0; i < P; i++) {
        for(int j = 0; j < N; j++) {
            p[i].x[j] = rand()%(int)(capacity[j]+1);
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
    for(int t = 0; t < 200; t++) {
        for(int i = 0; i < P; i++) {
            for(int j = 0; j < N; j++) {
                double r1 = (rand()%100)/100.0;
                double r2 = (rand()%100)/100.0;

                p[i].v[j] = 0.7*p[i].v[j]
                    + 1.5*r1*(p[i].best[j]-p[i].x[j])
                    + 1.5*r2*(gBest[j]-p[i].x[j]);

                p[i].x[j] += p[i].v[j];

                p[i].x[j] = max(0.0,
                    min(capacity[j], p[i].x[j]));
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

    cout << "Optimal Generator Output:\n";
    double total = 0, cost = 0;

    for(int i = 0; i < N; i++) {
        cout << "Generator " << i+1 << ": "
             << gBest[i] << " MW\n";

        total += gBest[i];
        cost += a[i]*gBest[i]*gBest[i] + b[i]*gBest[i];
    }

    cout << "Total Generation: " << total << " MW";
    cout << "\nTotal Cost: " << cost;

    return 0;
}


/*
=====================================================================
PROBLEM 39: ECONOMIC LOAD DISPATCH USING PARTICLE SWARM
            OPTIMIZATION (PSO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A power generation company operates 5 generators (Generators 1
  to 5) to supply a total electricity demand of 500 MW
  (demand = 500).
- Each generator i has a maximum generation capacity
  capacity[i] = {150, 150, 120, 100, 100} MW (total max = 670 MW,
  minimum clamped to 0.0 MW).
- Each generator also has a quadratic operating cost function:
      Cost_i(x_i) = a[i] * x_i^2 + b[i] * x_i
- We use PARTICLE SWARM OPTIMIZATION (PSO) with 20 particles over
  200 iterations to find power outputs x[0..4] that minimize total
  generation cost while matching the 500 MW demand and staying
  within generator capacity bounds.

KEY PSO CONCEPTS IN THIS PROGRAM (very important for the viva):
1. PARTICLE POSITION (x[j]) & VELOCITY (v[j]):
   - A particle has 5 dimensions (one per generator).
   - Position x[j] is the power output (in MW) of Generator j.
   - Velocity v[j] controls how x[j] changes each iteration.
2. PERSONAL BEST (pBest / best[]) & GLOBAL BEST (gBest[]):
   - pBest stores the best generator schedule and lowest fitness
     found by particle i so far.
   - gBest stores the best generator schedule and lowest fitness
     found across all 20 particles.
3. PSO UPDATE EQUATIONS & CAPACITY CONSTRAINTS:
   - Velocity:
       v = 0.7*v + 1.5*r1*(pBest - x) + 1.5*r2*(gBest - x)
     (0.7 inertia + 1.5 cognitive pull + 1.5 social pull, with
      random r1, r2 in [0.00, 0.99]).
   - Position + Capacity Clamping:
       x = max(0.0, min(capacity[j], x + v))
     keeps every generator output inside [0.0, capacity[j]].
4. FITNESS FUNCTION (Generation Cost + Demand Penalty):
   - Sums "total += x[i]" and quadratic cost
     "cost += a[i]*x[i]*x[i] + b[i]*x[i]" across all 5 generators.
   - Adds a strong penalty: 10000 * pow(total - demand, 2) so any
     mismatch between generated power and 500 MW is heavily
     punished.
   - LOWER fitness = LOWER cost and closer match to 500 MW.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, pow, max, min, copy, srand,
  rand, time) and skips writing std::.

SECTION 1: PROBLEM DATA & struct Particle
- const int N = 5; 5 generators.
- const int P = 20; 20 particles in the swarm.
- double demand = 500; required electricity demand in MW.
- double capacity[N] = {150, 150, 120, 100, 100}; upper MW limits.
- double a[N], b[N]; quadratic and linear cost coefficients for
  each generator.
- struct Particle stores:
    * x[N], v[N], best[N] : current MW outputs, velocity, and
      personal best MW outputs.
    * fitness, bestFitness: current fitness and personal best
      fitness.

SECTION 2: fitness(double x[])
- Loops i from 0 to N - 1:
    * Adds x[i] to total power generated.
    * Adds a[i]*x[i]*x[i] + b[i]*x[i] to cost.
- Computes penalty = 10000 * pow(total - demand, 2).
- Returns cost + penalty.

SECTION 3: INITIALIZATION
- srand(time(0)); seeds the random number generator.
- Creates p[P] (20 particles), gBest[N], and sets gFitness = 1e18.
- For each particle i (0..19):
    * Initializes x[j] randomly in [0, capacity[j]], sets v[j] = 0,
      and copies x into best[].
    * Evaluates fitness and bestFitness; updates gBest and gFitness
      if particle i has a lower fitness than gFitness.

SECTION 4: PSO ITERATIONS (200 ITERATIONS)
- Loops t from 0 to 199:
    * For each particle i and generator j (0..4):
        - Generates r1, r2 in [0, 0.99].
        - Updates v[j] using inertia (0.7), cognitive pull (1.5*r1),
          and social pull (1.5*r2).
        - Updates x[j] += v[j] and clamps to [0.0, capacity[j]].
    * Recomputes p[i].fitness.
    * Updates pBest if p[i].fitness < p[i].bestFitness.
    * Updates gBest if p[i].fitness < gFitness.

SECTION 5: DISPLAY OUTPUT
- Loops through Generators 1 to 5 and prints gBest[i] in MW while
  summing total power and pure generation cost (without penalty).
- Prints Total Generation (in MW) and Total Cost.


=====================================================================
PART 3: DRY RUN (what happens during initialization & PSO)
=====================================================================

- Total generator capacity = 150 + 150 + 120 + 100 + 100 = 670 MW,
  which can supply the 500 MW demand.
- Iteration 0 (Initialization):
    * Suppose a particle starts with outputs summing to 460 MW.
    * Demand mismatch is 460 - 500 = -40 MW, giving a penalty of
      10000 * (-40)^2 = 16,000,000!
- Iterations 1 to 200:
    * Particles whose total output is closer to 500 MW have much
      lower fitness and become pBest and gBest.
    * Velocity and position updates (clamped to [0.0, capacity[j]])
      pull particles toward ~500 MW total generation while
      shifting load toward lower-cost generators.
    * Over 200 iterations, penalty shrinks toward 0 and Total Cost
      is minimized.

EXAMPLE OUTPUT:
  Optimal Generator Output:
  Generator 1: ... MW
  Generator 2: ... MW
  Generator 3: ... MW
  Generator 4: ... MW
  Generator 5: ... MW
  Total Generation: 500 MW
  Total Cost: ...


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have solved the Economic Load Dispatch problem
for 5 power generators to meet a 500 MW demand using Particle
Swarm Optimization. Each of the 20 particles has a 5-element
position vector representing each generator's MW output, updated
over 200 iterations using inertia 0.7, cognitive weight 1.5
toward pBest, and social weight 1.5 toward gBest, with clamping
between 0.0 and each generator's maximum capacity. The fitness
function calculates the quadratic cost a*x^2 + b*x for each
generator plus a squared demand-mismatch penalty of 10000 *
(total - 500)^2. Finally, it displays the optimal MW output per
generator, total generation, and total cost."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(T = 200 iterations, P = 20 particles, N = 5 generators)

TIME COMPLEXITY: O(T * P * N)
- Each of the T iterations loops over all P particles and N
  generators to update velocity, position, and fitness in O(N) time
  per particle.

SPACE COMPLEXITY: O(P * N)
- Storing P particles (each with x, v, and best arrays of size N)
  plus gBest of size N takes O(P * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How is a particle represented in this Economic Load Dispatch
    PSO?
A1. As a struct containing arrays x[5] (current MW output of each
    generator), v[5] (velocity), and best[5] (personal best pBest),
    along with fitness and bestFitness.

Q2. How are generator capacity limits enforced in this code?
A2. After updating x[j] += v[j], we clamp it using
    "max(0.0, min(capacity[j], p[i].x[j]))" so no generator's
    output falls below 0.0 MW or exceeds capacity[j].

Q3. Why does fitness() include "10000 * pow(total - demand, 2)"?
A3. It penalizes any difference between total generated power and
    the required 500 MW demand. Squaring the error and multiplying
    by 10000 strongly drives the swarm to match the demand.

Q4. Why does display() recompute "cost" using a[i]*x^2 + b[i]*x
    instead of printing gFitness directly?
A4. Because gFitness equals cost + penalty. If there is even a
    tiny floating-point demand difference (like 499.98 instead of
    500), gFitness would include a penalty term, whereas computing
    cost directly shows the actual operating cost.

Q5. How do pBest and gBest guide the search?
A5. pBest tracks the best schedule and lowest fitness found by an
    individual particle, while gBest tracks the best schedule and
    lowest fitness across all 20 particles, pulling other
    particles toward promising regions.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(T * P * N) and space complexity is
    O(P * N).
*/
