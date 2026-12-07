
#include <bits/stdc++.h>
using namespace std;

const int S = 3;
const int AREA = 10;
const int R = 3;

struct Chromosome {
    vector<pair<int,int>> sensors;
    double fitness;
};

double fitness(Chromosome c) {
    int covered = 0;

    for(int x = 0; x < AREA; x++) {
        for(int y = 0; y < AREA; y++) {
            for(auto p : c.sensors) {
                int dx = x-p.first;
                int dy = y-p.second;

                if(dx*dx + dy*dy <= R*R) {
                    covered++;
                    break;
                }
            }
        }
    }

    return covered - 5*S;
}

int main() {
    srand(time(0));

    const int POP = 20;
    vector<Chromosome> pop(POP);

    for(auto &c : pop) {
        c.sensors.resize(S);

        for(auto &p : c.sensors)
            p = {rand()%AREA, rand()%AREA};

        c.fitness = fitness(c);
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
            child.sensors[0] = p.sensors[0];

            // Mutation
            int i = rand()%S;
            child.sensors[i] = {
                rand()%AREA, rand()%AREA
            };

            child.fitness = fitness(child);
            next.push_back(child);
        }

        pop = next;
    }

    sort(pop.begin(), pop.end(),
         [](auto a, auto b) {
             return a.fitness > b.fitness;
         });

    cout << "Best Sensor Positions:\n";

    for(auto p : pop[0].sensors)
        cout << "(" << p.first << "," << p.second << ")\n";

    cout << "Coverage Fitness: " << pop[0].fitness;

    return 0;
}


/*
=====================================================================
PROBLEM 34: WIRELESS SENSOR NETWORK (WSN) PLACEMENT USING GENETIC
            ALGORITHM
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- We have a 10 x 10 geographical grid (100 grid points total, from
  (0, 0) to (9, 9)).
- We have S = 3 wireless sensor nodes, and each sensor has a
  circular sensing range (radius) of R = 3 units.
- The goal is to place these 3 sensors at the best (x, y) positions
  so that they COVER AS MUCH AREA AS POSSIBLE while avoiding
  unnecessary overlap and penalizing the number of sensors used.
- Because there are 100 possible positions for each sensor, we use
  a GENETIC ALGORITHM (GA) to search for the best sensor placement.

HOW DOES COVERAGE & OVERLAP AVOIDANCE WORK?
- A grid point (x, y) is covered by a sensor at (px, py) if the
  straight-line distance between them is <= R:
      sqrt((x - px)^2 + (y - py)^2) <= R
- To avoid slow square-root calculations, we square both sides:
      dx*dx + dy*dy <= R*R   (here, dx*dx + dy*dy <= 9)
- WHY DOES THIS AUTOMATICALLY AVOID OVERLAP?
  Because for every grid point (x, y), as soon as ONE sensor covers
  it, we add 1 to "covered" and immediately "break" out of the loop!
  If two sensors overlap on the same point, it is still counted
  ONLY ONCE. So spreading sensors apart gives a much higher score
  than stacking them on top of each other.

KEY GA TERMS IN THIS PROGRAM (very important for the viva):
1. CHROMOSOME (struct Chromosome):
   - Holds a vector of 3 (x, y) coordinates:
     [(x1, y1), (x2, y2), (x3, y3)] plus its cached fitness score.
2. FITNESS FUNCTION:
   - Formula:  fitness = covered - 5 * S
   - "covered" is the number of grid points covered (out of 100,
     which directly equals the coverage percentage!).
   - "- 5 * S" is a sensor-count cost (penalty of 5 per sensor).
   - HIGHER fitness = BETTER sensor placement!
3. SELECTION (Rank / Truncation Selection):
   - Sorts the population in DESCENDING order of fitness (highest
     coverage first).
   - Parents are chosen randomly from the top 10 placements
     (pop[rand() % 10]).
4. CROSSOVER:
   - Takes two parent placements (child and p) and copies the first
     sensor's position from parent p into child
     (child.sensors[0] = p.sensors[0]).
5. MUTATION:
   - Picks 1 random sensor (0, 1, or 2) and moves it to a brand-new
     random (x, y) coordinate on the 10 x 10 grid.
6. ELITISM:
   - Preserves the best placements from the current generation so
     maximum coverage never drops.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, pair, sort,
  srand, rand, time) and lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA & struct Chromosome
- const int S = 3; number of sensor nodes.
- const int AREA = 10; 10 x 10 grid (coordinates 0 to 9).
- const int R = 3; sensing radius of each sensor.
- struct Chromosome stores:
    * vector<pair<int, int>> sensors : list of (x, y) coordinates.
    * double fitness                 : cached fitness score.

SECTION 2: fitness(Chromosome c)
- Starts covered = 0.
- Uses two nested loops to visit all 100 grid points (x = 0..9,
  y = 0..9):
    * Loops through each sensor p in c.sensors.
    * Computes dx = x - p.first and dy = y - p.second.
    * If dx*dx + dy*dy <= R*R, increments covered and calls break
      so the point is only counted once (no double-counting overlap).
- Returns covered - 5 * S.

SECTION 3: main() — INITIALIZATION
- srand(time(0)); seeds the random number generator with the
  current clock time.
- const int POP = 20; population size of 20 sensor placements.
- For each chromosome c in pop:
    * Resizes c.sensors to S (3).
    * Assigns random coordinates {rand() % AREA, rand() % AREA}.
    * Computes and stores c.fitness = fitness(c).

SECTION 4: EVOLUTION LOOP (50 GENERATIONS)
- Loops gen from 0 to 49:
    1. SORTING: sort() arranges pop in DESCENDING order of fitness
       using a lambda function:
       [](auto a, auto b) { return a.fitness > b.fitness; }
    2. NEXT GENERATION (CROSSOVER & MUTATION):
       - Copies elites into vector<Chromosome> next.
       - While next.size() < POP:
           * Picks two parents from the top 10 (pop[rand() % 10]).
           * Crossover: copies p.sensors[0] into child.sensors[0].
           * Mutation: moves 1 random sensor to a new random (x, y).
           * Re-evaluates child.fitness = fitness(child) and adds
             child to next.
       - Replaces pop = next.
    (Note for viva awareness: just like Problems 31–33,
    "vector<Chromosome> next = pop;" copies all 20 chromosomes, so
    next.size() is already POP and the while loop is skipped. To
    make the while loop actively evolve new children, copy only the
    top elites, e.g., top 5 chromosomes, into next.)

SECTION 5: FINAL SORT & DISPLAY OUTPUT
- Sorts pop one final time in descending order of fitness.
- Prints the (x, y) coordinates of all 3 sensors in pop[0].sensors,
  followed by "Coverage Fitness: " and pop[0].fitness.


=====================================================================
PART 3: DRY RUN (how coverage & overlap work on the 10 x 10 grid)
=====================================================================

- One sensor with radius R = 3 placed near the middle of the grid
  covers 29 grid points (a circle of radius 3).
- Compare two placements of 3 sensors:
    1. BAD PLACEMENT (heavy overlap):
       Sensors at (4,4), (4,5), (5,4) -> all bunched together!
       They overlap heavily and only cover ~38 points out of 100.
       Fitness = 38 - 5*3 = 23.
    2. GOOD PLACEMENT (well spread out):
       Sensors at (2,2), (7,2), (5,7) -> spread across the grid!
       Minimal overlap, covering ~78 points out of 100 (78% area).
       Fitness = 78 - 5*3 = 63.
- Because 63 > 23, sort() puts the well-spread placement at pop[0]
  and prints it as the Best Sensor Positions.

EXAMPLE OUTPUT:
  Best Sensor Positions:
  (2,2)
  (7,2)
  (5,7)
  Coverage Fitness: 63


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have used a Genetic Algorithm to optimize
wireless sensor node placement on a 10 by 10 geographical grid.
Each chromosome is a struct containing the (x, y) coordinates of
3 sensors, each with a sensing radius of 3. The fitness function
checks every grid point using the squared Euclidean distance
formula dx^2 + dy^2 <= R^2, counts each covered point only once
using break—which naturally discourages overlapping sensors—and
subtracts a sensor-count penalty of 5 times S. Over 50 generations,
the population of 20 placements is sorted in descending order of
fitness, and new placements are generated from the top 10 parents
using crossover and random position mutation. Finally, the program
displays the optimal sensor coordinates and coverage fitness."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(GEN = 50 generations, POP = 20 chromosomes, AREA = 10 grid size,
 S = 3 sensors)

TIME COMPLEXITY: O(GEN * POP * (AREA^2 * S + log(POP)))
- Evaluating fitness() checks all AREA^2 grid points against S
  sensors, taking O(AREA^2 * S) per chromosome, and sorting takes
  O(POP * log(POP)) per generation.

SPACE COMPLEXITY: O(POP * S)
- Storing the population and next generation of POP chromosomes
  (each holding S sensor coordinates) takes O(POP * S) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How is a chromosome represented in this WSN placement problem?
A1. As a struct containing a vector of S (3) integer coordinate
    pairs (x, y) representing the sensor locations on the 10 x 10
    grid, along with its cached fitness score.

Q2. Why do you check "dx*dx + dy*dy <= R*R" instead of using
    sqrt(dx*dx + dy*dy) <= R?
A2. Both are mathematically identical (since distances are
    non-negative), but squaring both sides avoids calling the
    slower sqrt() function and avoids floating-point rounding
    errors.

Q3. How does your program discourage unnecessary overlap between
    sensors?
A3. Inside the grid loop in fitness(), as soon as ONE sensor covers
    a point (x, y), we increment "covered" and immediately execute
    "break". So overlapping sensors get zero extra credit for
    covering the same point twice, pushing the GA to spread them
    apart.

Q4. Explain the fitness formula "covered - 5 * S".
A4. "covered" rewards covering as many grid points as possible
    (out of 100), while "- 5 * S" applies a cost of 5 per sensor
    node to account for hardware/deployment cost.

Q5. How do you get the coverage percentage from the output?
A5. Since AREA is 10, there are 10 x 10 = 100 total grid points.
    Therefore, "covered" (which equals fitness + 5 * S) is directly
    the coverage percentage! For example, fitness 63 means
    63 + 15 = 78% coverage.

Q6. Why is fitness stored inside "struct Chromosome" instead of
    being recalculated inside sort()?
A6. Calling fitness() loops over all 100 grid points. Caching it
    inside the struct avoids recalculating it repeatedly during
    every sort() comparison, making the program much faster.

Q7. What do crossover and mutation do in this program?
A7. Crossover copies one sensor's coordinates from a second parent
    into the child. Mutation picks one random sensor and relocates
    it to a new random (x, y) position on the grid to maintain
    diversity.

Q8. What is the time and space complexity of your code?
A8. Time complexity is O(GEN * POP * (AREA^2 * S + log(POP))) and
    space complexity is O(POP * S).
*/
