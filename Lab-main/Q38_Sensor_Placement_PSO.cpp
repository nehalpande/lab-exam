
#include <bits/stdc++.h>
using namespace std;

const int S = 3;
const int P = 20;
const int AREA = 10;
const double R = 3;

struct Particle {
    double x[2*S], v[2*S], best[2*S];
    double fitness, bestFitness;
};

double fitness(double x[]) {
    int covered = 0;

    for(int i = 0; i < AREA; i++) {
        for(int j = 0; j < AREA; j++) {
            for(int k = 0; k < S; k++) {
                double dx = i-x[2*k];
                double dy = j-x[2*k+1];

                if(dx*dx + dy*dy <= R*R) {
                    covered++;
                    break;
                }
            }
        }
    }

    return -covered;
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[2*S], gFitness = 1e9;

    // Initialize particles
    for(int i = 0; i < P; i++) {
        for(int j = 0; j < 2*S; j++) {
            p[i].x[j] = rand()%AREA;
            p[i].v[j] = 0;
            p[i].best[j] = p[i].x[j];
        }

        p[i].fitness = fitness(p[i].x);
        p[i].bestFitness = p[i].fitness;

        if(p[i].fitness < gFitness) {
            gFitness = p[i].fitness;
            copy(p[i].x, p[i].x+2*S, gBest);
        }
    }

    // PSO iterations
    for(int t = 0; t < 100; t++) {
        for(int i = 0; i < P; i++) {
            for(int j = 0; j < 2*S; j++) {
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
                copy(p[i].x, p[i].x+2*S, p[i].best);
            }

            if(p[i].fitness < gFitness) {
                gFitness = p[i].fitness;
                copy(p[i].x, p[i].x+2*S, gBest);
            }
        }
    }

    cout << "Optimized Sensor Positions:\n";

    for(int i = 0; i < S; i++)
        cout << "(" << gBest[2*i] << ","
             << gBest[2*i+1] << ")\n";

    cout << "Covered Area: " << -gFitness << "%";

    return 0;
}



/*
=====================================================================
PROBLEM 38: WIRELESS SENSOR NETWORK (WSN) PLACEMENT USING PARTICLE
            SWARM OPTIMIZATION (PSO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- We have a 10 x 10 geographical area (100 grid cells, from
  (0, 0) to (9, 9)) and S = 3 wireless sensors, each with a
  sensing radius R = 3.
- The goal is to find the best (x, y) coordinates for all 3 sensors
  so that the COVERED AREA (percentage of the 10 x 10 grid) is
  MAXIMIZED while staying inside the grid boundaries [0.0, 9.0].
- Instead of using a Genetic Algorithm (like Problem 34), we use
  PARTICLE SWARM OPTIMIZATION (PSO) with 20 particles moving in a
  6-dimensional continuous space (2 coordinates x and y for each of
  the 3 sensors, so 2 * S = 6 dimensions).

KEY PSO CONCEPTS IN THIS PROGRAM (very important for the viva):
1. PARTICLE POSITION (x[0..5]) & VELOCITY (v[0..5]):
   - Sensor k's coordinates are stored at x[2*k] (x-coordinate) and
     x[2*k + 1] (y-coordinate) for k = 0, 1, 2.
   - Velocity v[j] updates how each coordinate shifts every
     iteration.
2. PERSONAL BEST (pBest / best[]) & GLOBAL BEST (gBest[]):
   - pBest stores the best sensor coordinates and lowest fitness
     found by particle i so far.
   - gBest stores the best sensor coordinates and lowest fitness
     found by any particle in the entire swarm.
3. PSO UPDATE EQUATIONS & BOUNDARY CONSTRAINTS:
   - Velocity:
       v = 0.7*v + 1.5*r1*(pBest - x) + 1.5*r2*(gBest - x)
     (0.7 inertia + 1.5 cognitive pull + 1.5 social pull, with
      random r1, r2 in [0.00, 0.99]).
   - Position + Boundary Clamp:
       x = max(0.0, min(9.0, x + v))
     keeps every coordinate inside the 10 x 10 grid (0.0 to 9.0).
4. FITNESS FUNCTION (Negative Covered Area):
   - Counts how many grid points (i, j) in 0..9 lie within radius R
     of at least one sensor: dx*dx + dy*dy <= R*R.
   - Using "break" once a point is covered avoids double-counting
     overlapping sensor ranges.
   - Because this PSO minimizes fitness, it returns "-covered".
     Since the grid has AREA * AREA = 100 points, "covered" is
     directly the coverage percentage (e.g., -78 means 78% covered),
     and printing "-gFitness" gives the positive percentage!


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, max, min, copy, srand,
  rand, time) and skips writing std::.

SECTION 1: PROBLEM DATA & struct Particle
- const int S = 3; 3 sensors.
- const int P = 20; 20 particles in the swarm.
- const int AREA = 10; 10 x 10 grid (100 total grid cells).
- const double R = 3; sensing radius of 3 units.
- struct Particle stores:
    * x[2*S], v[2*S], best[2*S] : position, velocity, and
      personal best arrays of length 6 (x and y for each sensor).
    * fitness, bestFitness: current fitness and personal best
      fitness.

SECTION 2: fitness(double x[])
- Starts covered = 0.
- Loops i from 0 to AREA-1 and j from 0 to AREA-1 (all 100 cells):
    * Loops k from 0 to S-1 (each of the 3 sensors):
        - Computes dx = i - x[2*k] and dy = j - x[2*k + 1].
        - If dx*dx + dy*dy <= R*R, increments covered and breaks
          out of the sensor loop so overlapping sensors don't
          double-count the same cell.
- Returns -covered (negative so minimizing fitness maximizes
  covered area).

SECTION 3: INITIALIZATION
- srand(time(0)); seeds the random number generator.
- Declares p[P] (20 particles), gBest[2*S], and gFitness = 1e9.
- For each particle i (0..19):
    * Sets x[j] to a random integer in [0, 9] (rand() % AREA),
      sets v[j] = 0, and copies x into best[].
    * Evaluates fitness and bestFitness; updates gBest and gFitness
      if particle i has a lower fitness than gFitness.

SECTION 4: PSO ITERATIONS (100 ITERATIONS)
- Loops t from 0 to 99:
    * For each particle i and coordinate j (0..5):
        - Generates r1, r2 in [0, 0.99].
        - Updates v[j] using inertia (0.7), cognitive pull (1.5*r1),
          and social pull (1.5*r2).
        - Updates x[j] += v[j] and applies boundary clamping
          max(0.0, min(9.0, p[i].x[j])).
    * Re-evaluates p[i].fitness.
    * Updates pBest if p[i].fitness < p[i].bestFitness.
    * Updates gBest if p[i].fitness < gFitness.

SECTION 5: DISPLAY OUTPUT
- Prints "Optimized Sensor Positions:" for each sensor i (0..2)
  using coordinates (gBest[2*i], gBest[2*i + 1]).
- Prints "Covered Area: " followed by "-gFitness" and "%".


=====================================================================
PART 3: DRY RUN (what happens during PSO iterations)
=====================================================================

- Total grid cells = 10 x 10 = 100, so 1 covered cell = 1% area.
- Iteration 0 (Initialization):
    * Suppose a particle starts with sensors bunched near (1,1),
      (1,2), (2,1). Heavy overlap covers only ~35 cells, so
      fitness = -35.
- Iterations 1 to 100:
    * Particles whose sensors are spread apart cover more cells
      (e.g., 75-80 cells -> fitness around -75 to -80) and become
      pBest and gBest.
    * Velocity updates pull other particles toward good placements
      while clamping every coordinate to [0.0, 9.0].
    * Over 100 iterations, gFitness drops further negative (more
      area covered), and "-gFitness" reports the maximum coverage
      percentage.

EXAMPLE OUTPUT:
  Optimized Sensor Positions:
  (2,2)
  (7,2)
  (4.5,7.2)
  Covered Area: 78%


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have used Particle Swarm Optimization to find
optimal positions for 3 wireless sensors on a 10 by 10 grid to
maximize area coverage. Each of the 20 particles has a 6-element
position vector storing the (x, y) coordinates of all 3 sensors,
updated each iteration using inertia 0.7, cognitive weight 1.5
toward pBest, and social weight 1.5 toward gBest, with boundary
clamping between 0.0 and 9.0. The fitness function counts grid
points within radius R = 3 of any sensor using dx^2 + dy^2 <= R^2,
breaks on the first matching sensor to avoid double-counting
overlap, and returns negative covered count so minimizing fitness
maximizes coverage percentage. After 100 iterations, it prints
the best sensor coordinates and total coverage percentage."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(T = 100 iterations, P = 20 particles, AREA = 10 grid size,
 S = 3 sensors)

TIME COMPLEXITY: O(T * P * (AREA^2 * S + S))
- Each of the T iterations loops over all P particles, updates
  2*S coordinates in O(S), and evaluates fitness across all AREA^2
  grid cells and S sensors in O(AREA^2 * S).

SPACE COMPLEXITY: O(P * S)
- Storing P particles (each with x, v, and best arrays of size
  2*S) plus gBest of size 2*S takes O(P * S) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How are sensor coordinates stored inside each particle?
A1. In a 1D array of size 2*S (6 elements for 3 sensors), where
    x[2*k] is the x-coordinate and x[2*k + 1] is the y-coordinate
    of sensor k.

Q2. How are boundary constraints enforced on sensor positions?
A2. After updating x[j] += v[j], we apply clamping using
    "max(0.0, min(9.0, p[i].x[j]))" so sensors stay inside the
    0.0 to 9.0 grid boundaries.

Q3. Why does fitness() return "-covered" and break once a grid
    point is covered?
A3. Returning "-covered" turns coverage maximization into a
    minimization problem that fits the PSO comparison logic
    (< gFitness). Breaking on the first sensor that covers (i, j)
    prevents counting overlapping regions twice, encouraging the
    swarm to spread sensors out.

Q4. Why is "-gFitness" printed as a percentage?
A4. Because the monitoring area is a 10 x 10 grid (100 cells total),
    each covered grid point equals 1% of the total area.

Q5. What is the difference between pBest and gBest in this code?
A5. pBest (best[] and bestFitness) is the best sensor placement
    and lowest fitness found by an individual particle so far,
    while gBest and gFitness are the best sensor placement and
    lowest fitness across the entire swarm.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(T * P * (AREA^2 * S + S)) and space
    complexity is O(P * S).
*/
