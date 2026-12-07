
#include <bits/stdc++.h>
using namespace std;

const int TASKS = 20;
const int VMS = 10;
const int P = 20;

double cpu[TASKS] = {
    2,3,4,2,5,3,4,2,3,5,
    2,4,3,5,2,3,4,2,5,3
};

struct Particle {
    double x[TASKS], v[TASKS], best[TASKS];
    double fitness, bestFitness;
};

double fitness(double x[]) {
    double load[VMS] = {};

    for(int i = 0; i < TASKS; i++) {
        int vm = max(0, min(VMS-1, (int)round(x[i])));
        load[vm] += cpu[i];
    }

    double total = 0, penalty = 0;

    for(int i = 0; i < VMS; i++) {
        total += load[i];

        if(load[i] > 12)
            penalty += 1000;

        penalty += pow(load[i]-total/10.0, 2);
    }

    return penalty;
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[TASKS], gFitness = 1e18;

    for(int i = 0; i < P; i++) {
        for(int j = 0; j < TASKS; j++) {
            p[i].x[j] = rand()%VMS;
            p[i].v[j] = 0;
            p[i].best[j] = p[i].x[j];
        }

        p[i].fitness = fitness(p[i].x);
        p[i].bestFitness = p[i].fitness;

        if(p[i].fitness < gFitness) {
            gFitness = p[i].fitness;
            copy(p[i].x, p[i].x+TASKS, gBest);
        }
    }

    for(int t = 0; t < 100; t++) {
        for(int i = 0; i < P; i++) {
            for(int j = 0; j < TASKS; j++) {
                double r1 = (rand()%100)/100.0;
                double r2 = (rand()%100)/100.0;

                p[i].v[j] = 0.7*p[i].v[j]
                    + 1.5*r1*(p[i].best[j]-p[i].x[j])
                    + 1.5*r2*(gBest[j]-p[i].x[j]);

                p[i].x[j] += p[i].v[j];
                p[i].x[j] = max(0.0,
                    min(9.0, p[i].x[j]));
            }

            p[i].fitness = fitness(p[i].x);

            if(p[i].fitness < p[i].bestFitness) {
                p[i].bestFitness = p[i].fitness;
                copy(p[i].x, p[i].x+TASKS, p[i].best);
            }

            if(p[i].fitness < gFitness) {
                gFitness = p[i].fitness;
                copy(p[i].x, p[i].x+TASKS, gBest);
            }
        }
    }

    cout << "Task to VM Allocation:\n";

    for(int i = 0; i < TASKS; i++)
        cout << "Task " << i+1 << " -> VM "
             << (int)round(gBest[i])+1 << "\n";

    cout << "Best Fitness: " << gFitness;

    return 0;
}



/*
=====================================================================
PROBLEM 37: CLOUD VIRTUAL MACHINE TASK ALLOCATION USING PARTICLE
            SWARM OPTIMIZATION (PSO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A cloud service provider has 10 Virtual Machines (VMs 1 to 10)
  and 20 incoming tasks (Tasks 1 to 20).
- Each task has a resource requirement (here cpu[TASKS]), and each
  VM has a maximum capacity limit (here 12 units).
- The goal is to assign each of the 20 tasks to a VM so that:
    1. No VM exceeds its capacity of 12.
    2. Load is balanced evenly across all 10 VMs (minimizing
       variance/imbalance around the average load).
- Because VM indices are discrete (0 to 9) while PSO naturally
  moves particles in continuous real numbers, we round continuous
  positions to the nearest valid VM index using round() and clamp
  them to [0.0, 9.0].

KEY PSO CONCEPTS IN THIS PROGRAM (very important for the viva):
1. PARTICLE POSITION (x[j]) & VELOCITY (v[j]):
   - A particle has 20 dimensions (one per task).
   - Position x[j] is a continuous value in [0.0, 9.0] that maps
     to VM index max(0, min(VMS-1, (int)round(x[j]))).
   - Velocity v[j] controls how x[j] updates each iteration.
2. PERSONAL BEST (pBest / best[]) & GLOBAL BEST (gBest[]):
   - pBest stores the best task-to-VM position and lowest fitness
     found by particle i so far.
   - gBest stores the best task-to-VM position and lowest fitness
     found across all 20 particles.
3. PSO UPDATE EQUATIONS:
   - Velocity:
       v = 0.7*v + 1.5*r1*(pBest - x) + 1.5*r2*(gBest - x)
     (0.7 inertia + 1.5 cognitive pull + 1.5 social pull, with
      random r1, r2 in [0.00, 0.99]).
   - Position + Boundary Clamp:
       x = max(0.0, min(9.0, x + v))
     keeps every task's continuous VM index inside [0, 9].
4. FITNESS FUNCTION (Capacity Penalty + Load Imbalance):
   - Sums cpu[i] on each VM into load[0..9] and computes total
     load across all 10 VMs.
   - For each VM:
       * Adds +1000 penalty if load[i] > 12 (capacity violation).
       * Adds (load[i] - total / 10.0)^2 (squared deviation from
         mean load, measuring load imbalance).
   - LOWER fitness = BETTER (more balanced, overload-free)
     allocation.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, pow, max, min, round, copy,
  srand, rand, time) and skips writing std::.

SECTION 1: PROBLEM DATA & struct Particle
- const int TASKS = 20; 20 tasks (dimensions).
- const int VMS = 10; 10 virtual machines (indices 0 to 9).
- const int P = 20; 20 particles in the swarm.
- double cpu[TASKS]; CPU/resource demand for each of the 20 tasks
  (total sum = 67 units, so ideal average per VM is 67 / 10 = 6.7).
- struct Particle stores:
    * x[TASKS], v[TASKS], best[TASKS] : position, velocity, and
      personal best position.
    * fitness, bestFitness: current fitness and personal best
      fitness.

SECTION 2: fitness(double x[])
- Initializes load[VMS] = {} (all zeros).
- For each task i (0..19):
    * Converts continuous x[i] to a valid VM index in [0, 9] using
      max(0, min(VMS-1, (int)round(x[i]))).
    * Adds cpu[i] to load[vm].
- Sums all VM loads into "total".
- For each VM i (0..9):
    * If load[i] > 12, adds 1000 to penalty.
    * Adds pow(load[i] - total / 10.0, 2) to penalty.
- Returns total penalty (capacity violations + load imbalance).

SECTION 3: INITIALIZATION
- srand(time(0)); seeds the random number generator.
- Creates p[P] (20 particles), gBest[TASKS], and gFitness = 1e18.
- For each particle i (0..19):
    * Sets x[j] to a random integer in [0, 9] (rand() % VMS),
      sets v[j] = 0, and copies x into best[].
    * Evaluates fitness and bestFitness; updates gBest and gFitness
      if particle i has a lower fitness than gFitness.

SECTION 4: PSO ITERATIONS (100 ITERATIONS)
- Loops t from 0 to 99:
    * For each particle i and task j:
        - Generates r1, r2 in [0, 0.99].
        - Updates v[j] using inertia (0.7), cognitive pull (1.5*r1),
          and social pull (1.5*r2).
        - Updates x[j] += v[j] and clamps to [0.0, 9.0].
    * Recalculates p[i].fitness.
    * Updates pBest if p[i].fitness < p[i].bestFitness.
    * Updates gBest if p[i].fitness < gFitness.

SECTION 5: DISPLAY OUTPUT
- Loops through Tasks 1 to 20 and prints each task's assigned VM
  ((int)round(gBest[i]) + 1), followed by Best Fitness.


=====================================================================
PART 3: DRY RUN (what happens during initialization & PSO)
=====================================================================

- Total task load across all 20 tasks:
  2+3+4+2+5+3+4+2+3+5+2+4+3+5+2+3+4+2+5+3 = 67 units.
  Average load per VM = 67 / 10 = 6.7 units (well below capacity 12).
- Initial random state:
    * Some VMs may receive 10 or 14 units (> 12 -> +1000 penalty),
      while other VMs receive only 2 or 3 units, causing high
      squared load imbalance.
- Iterations 1 to 100:
    * Particles move toward pBest and gBest while clamped to
      [0.0, 9.0].
    * Allocations that keep every VM <= 12 and spread the 67 units
      evenly (around 6 to 7 units per VM) have much lower
      fitness and are selected as pBest and gBest.
    * Over 100 iterations, Best Fitness decreases toward a low
      balanced value.

EXAMPLE OUTPUT:
  Task to VM Allocation:
  Task 1 -> VM ...
  ...
  Task 20 -> VM ...
  Best Fitness: ...


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have used Particle Swarm Optimization to
allocate 20 tasks across 10 virtual machines while minimizing load
imbalance and avoiding capacity overloads. Each of the 20
particles has a 20-dimensional continuous position vector that
maps to VM indices 0 through 9 using rounding and clamping to
[0.0, 9.0]. Each iteration updates velocity using inertia 0.7,
cognitive weight 1.5 toward pBest, and social weight 1.5 toward
gBest, then updates position and pBest/gBest. The fitness
function sums task loads per VM, adds a 1000 penalty if any VM
exceeds capacity 12, and adds the squared deviation from the
average load to measure imbalance. After 100 iterations, it prints
the best task-to-VM allocation and fitness score."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(T = 100 iterations, P = 20 particles, TASKS = 20, VMS = 10)

TIME COMPLEXITY: O(T * P * (TASKS + VMS))
- Each of the T iterations loops over all P particles and TASKS
  dimensions to update velocity and position in O(TASKS), and
  evaluates fitness in O(TASKS + VMS).

SPACE COMPLEXITY: O(P * TASKS + VMS)
- Storing P particles (each with x, v, and best arrays of size
  TASKS) plus gBest of size TASKS and VM load array takes
  O(P * TASKS + VMS) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How is a particle represented in this cloud VM PSO?
A1. As a struct containing arrays x[20] (continuous VM position
    per task), v[20] (velocity), and best[20] (personal best pBest),
    along with fitness and bestFitness.

Q2. How do you convert continuous particle positions into discrete
    VM numbers (1 to 10)?
A2. Inside fitness(), we round x[i] to the nearest integer and
    clamp it to [0, 9] using "max(0, min(VMS-1, (int)round(x[i])))",
    and when displaying, we add 1 so VMs print as 1 to 10.

Q3. How does your fitness function handle capacity limits and load
    imbalance?
A3. If a VM's load exceeds 12, it adds a 1000 penalty; it also
    adds "pow(load[i] - total / 10.0, 2)" for each VM, which is
    the squared difference from the mean load (load imbalance).

Q4. Why do we clamp positions between 0.0 and 9.0 after updating
    x[j] += v[j]?
A4. Velocity updates can push x[j] below 0 or above 9. Clamping with
    "max(0.0, min(9.0, p[i].x[j]))" keeps every particle inside
    the valid 10-VM index range.

Q5. What is the difference between pBest and gBest in this code?
A5. pBest (best[] and bestFitness) is the best allocation and
    lowest fitness achieved by a single particle so far, while
    gBest and gFitness are the best allocation and lowest fitness
    found across the entire swarm of 20 particles.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(T * P * (TASKS + VMS)) and space
    complexity is O(P * TASKS + VMS).
*/
