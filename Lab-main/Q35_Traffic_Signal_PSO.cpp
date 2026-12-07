
#include <bits/stdc++.h>
using namespace std;

const int N = 4;
const int P = 20;

double target[N] = {30, 40, 35, 45};

struct Particle {
    double x[N], v[N], best[N];
    double fitness, bestFitness;
};

double fitness(double x[]) {
    double wait = 0;

    for(int i = 0; i < N; i++)
        wait += pow(x[i] - target[i], 2);

    return wait;
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[N];
    double gFitness = 1e9;

    // Initialize particles
    for(int i = 0; i < P; i++) {
        for(int j = 0; j < N; j++) {
            p[i].x[j] = 10 + rand()%51;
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

                p[i].v[j] =
                    0.7*p[i].v[j]
                    + 1.5*r1*(p[i].best[j]-p[i].x[j])
                    + 1.5*r2*(gBest[j]-p[i].x[j]);

                p[i].x[j] += p[i].v[j];

                p[i].x[j] = max(10.0,
                            min(60.0, p[i].x[j]));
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

    cout << "Optimized Green Signal Durations:\n";

    for(int i = 0; i < N; i++)
        cout << "Signal " << i+1 << ": "
             << gBest[i] << " seconds\n";

    cout << "Minimum Waiting Fitness: " << gFitness;

    return 0;
}



/*
=====================================================================
PROBLEM 35: TRAFFIC SIGNAL TIMING OPTIMIZATION USING PARTICLE SWARM
            OPTIMIZATION (PSO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A smart city has 4 interconnected traffic signals (Signal 1 to 4).
- Depending on traffic volume throughout the day, each signal has
  an ideal target green duration (target[] = {30, 40, 35, 45} sec).
- Each signal's green duration must stay within [10, 60] seconds.
- We use PARTICLE SWARM OPTIMIZATION (PSO) to find green timings
  that minimize vehicle waiting loss.

WHAT IS PARTICLE SWARM OPTIMIZATION (PSO)?
- PSO is a swarm intelligence algorithm inspired by bird flocks
  and fish schools searching for food.
- Instead of evolving chromosomes with crossover/mutation like a GA,
  PSO uses a SWARM of 20 PARTICLES moving through a 4-dimensional
  search space (one dimension per traffic signal).
- Each particle has:
    * POSITION (x[j])      : current green time (in sec) for signal j.
    * VELOCITY (v[j])      : how fast and in what direction x[j]
                             changes each iteration.
    * PERSONAL BEST (best[]): the best position THIS particle has
                             visited so far (lowest fitness).
    * GLOBAL BEST (gBest[]) : the best position found by ANY
                             particle in the entire swarm.

THE PSO UPDATE EQUATIONS (very important for the viva):
- At every iteration, for each particle i and signal j:
    1. Random numbers r1 and r2 in [0.00, 0.99].
    2. VELOCITY UPDATE:
         v = w*v + c1*r1*(pBest - x) + c2*r2*(gBest - x)
       where:
         * w  = 0.7 (inertia weight: keeps momentum from earlier v)
         * c1 = 1.5 (cognitive factor: pulls toward personal best)
         * c2 = 1.5 (social factor: pulls toward global best)
    3. POSITION UPDATE:
         x = x + v
    4. BOUNDARY CLAMPING:
         x = max(10.0, min(60.0, x))
       keeps every green duration strictly between 10 and 60 sec.

FITNESS FUNCTION:
- fitness(x) = sum of (x[i] - target[i])^2 for i = 0..3.
- Squaring the difference penalizes large timing mismatches and
  reaches 0 when x matches target[] exactly. LOWER is better.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, pow, max, min, copy, srand,
  rand, time) and skips writing std::.

SECTION 1: PROBLEM DATA & struct Particle
- const int N = 4; 4 traffic signals (dimensions).
- const int P = 20; 20 particles in the swarm.
- double target[N] = {30, 40, 35, 45}; ideal green durations.
- struct Particle stores:
    * x[N], v[N], best[N] : position, velocity, and personal best.
    * fitness, bestFitness: current fitness and best fitness seen
      by this particle.

SECTION 2: fitness(double x[])
- Sums pow(x[i] - target[i], 2) across all 4 signals and returns
  the total waiting error score.

SECTION 3: INITIALIZATION
- srand(time(0)); seeds the random generator.
- Declares swarm array p[P], global best array gBest[N], and
  gFitness = 1e9 (very large starting value for minimization).
- For each particle i (0..19):
    * Sets x[j] to a random integer in [10, 60] (10 + rand()%51).
    * Sets initial velocity v[j] = 0 and personal best[j] = x[j].
    * Evaluates fitness and bestFitness; updates gBest and gFitness
      if particle i beats the global best so far.

SECTION 4: PSO ITERATIONS (100 ITERATIONS)
- Loops t from 0 to 99:
    * For each particle i and signal j:
        - Generates r1, r2 in [0, 0.99].
        - Updates v[j] using inertia (0.7), cognitive pull (1.5*r1),
          and social pull (1.5*r2).
        - Updates x[j] += v[j] and clamps to [10.0, 60.0].
    * Recalculates p[i].fitness.
    * Updates personal best (p[i].best) if p[i].fitness <
      p[i].bestFitness.
    * Updates global best (gBest) if p[i].fitness < gFitness.

SECTION 5: DISPLAY OUTPUT
- Prints "Optimized Green Signal Durations:" for Signals 1 to 4
  from gBest[], followed by "Minimum Waiting Fitness: " and
  gFitness.


=====================================================================
PART 3: DRY RUN (what happens during PSO iterations)
=====================================================================

- Target timings: Signal 1 = 30s, Signal 2 = 40s, Signal 3 = 35s,
  Signal 4 = 45s.
- Iteration 0 (Initialization):
    * Suppose a particle starts at x = {15, 50, 20, 55}.
    * fitness = (15-30)^2 + (50-40)^2 + (20-35)^2 + (55-45)^2
              = 225 + 100 + 225 + 100 = 650.
- Iterations 1 to 100:
    * Particles with lower error pull others via gBest, while each
      particle also remembers its own best timing (pBest).
    * Inertia (0.7) smooths movement so particles don't overshoot
      wildly, and max(10.0, min(60.0, ...)) keeps all times in
      [10, 60] seconds.
    * Over 100 iterations, gFitness drops rapidly from hundreds
      down toward ~0, and gBest approaches {30, 40, 35, 45}.

EXAMPLE OUTPUT:
  Optimized Green Signal Durations:
  Signal 1: 30 seconds
  Signal 2: 40 seconds
  Signal 3: 35 seconds
  Signal 4: 45 seconds
  Minimum Waiting Fitness: 0


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have used Particle Swarm Optimization to find
optimal green signal durations for four traffic signals. Each of
the 20 particles represents a 4-signal timing vector, moving with a
velocity updated using inertia 0.7, cognitive weight 1.5 toward its
personal best, and social weight 1.5 toward the global best. After
each position update, values are clamped between 10 and 60 seconds,
and both pBest and gBest are updated whenever a lower fitness
(squared deviation from target timings) is found. Over 100
iterations, the swarm converges toward the optimal timings and
minimizes the waiting fitness score."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(T = 100 iterations, P = 20 particles, N = 4 traffic signals)

TIME COMPLEXITY: O(T * P * N)
- In each of the T iterations, we update position, velocity, and
  fitness across all P particles and N signals, taking O(N) per
  particle.

SPACE COMPLEXITY: O(P * N)
- The swarm array of P particles (each storing x, v, and best of
  size N) plus gBest of size N takes O(P * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is Particle Swarm Optimization (PSO)?
A1. It is a population-based metaheuristic optimization algorithm
    where candidate solutions (particles) move through the search
    space by adjusting their velocity toward their own personal best
    position (pBest) and the swarm's global best position (gBest).

Q2. What do "pBest" and "gBest" mean in your program?
A2. pBest (best[] and bestFitness) is the best timing vector and
    lowest fitness found by an individual particle so far. gBest and
    gFitness are the best timing vector and lowest fitness found by
    any particle in the entire swarm.

Q3. Explain the three terms in the velocity update equation.
A3. 0.7 * v[j] is the inertia term (keeps current momentum),
    1.5 * r1 * (best[j] - x[j]) is the cognitive component (pulls
    toward personal best), and 1.5 * r2 * (gBest[j] - x[j]) is the
    social component (pulls toward global best).

Q4. How are the minimum (10s) and maximum (60s) green duration
    limits enforced?
A4. Using "max(10.0, min(60.0, p[i].x[j]))" after every position
    update so no green duration can go below 10 or above 60.

Q5. Why is gFitness initialized to 1e9?
A5. Because we are minimizing fitness, starting with a very large
    number (1e9) ensures the very first particle's fitness is
    smaller and becomes the initial gFitness.

Q6. How does PSO differ from a Genetic Algorithm (like Problem 29)?
A6. PSO has no crossover or mutation operators; instead, particles
    adjust continuous velocities and positions using pBest and
    gBest memory.

Q7. What is the time and space complexity of your code?
A7. Time complexity is O(T * P * N) and space complexity is
    O(P * N).
*/
