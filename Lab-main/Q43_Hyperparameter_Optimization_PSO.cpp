
#include <bits/stdc++.h>
using namespace std;

const int N = 4, P = 20;

struct Particle {
    double x[N], v[N], best[N];
    double fit, bestFit;
};

// Demonstration validation accuracy
double fitness(double x[]) {
    double error =
        abs(x[0]-0.01)*10 +
        abs(x[1]-64)*0.002 +
        abs(x[2]-32)*0.001 +
        abs(x[3]-2)*0.1;

    return 100.0/(1.0+error);
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[N], gFit = -1e18;

    double low[N] = {0.001, 16, 16, 1};
    double high[N] = {0.1, 128, 128, 5};

    for(int i = 0; i < P; i++) {
        for(int j = 0; j < N; j++) {
            p[i].x[j] = low[j] +
                (rand()%100)/100.0*(high[j]-low[j]);

            p[i].v[j] = 0;
            p[i].best[j] = p[i].x[j];
        }

        p[i].fit = fitness(p[i].x);
        p[i].bestFit = p[i].fit;

        if(p[i].fit > gFit) {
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

                p[i].x[j] = max(low[j],
                    min(high[j], p[i].x[j]));
            }

            p[i].fit = fitness(p[i].x);

            if(p[i].fit > p[i].bestFit) {
                p[i].bestFit = p[i].fit;
                copy(p[i].x, p[i].x+N, p[i].best);
            }

            if(p[i].fit > gFit) {
                gFit = p[i].fit;
                copy(p[i].x, p[i].x+N, gBest);
            }
        }
    }

    cout << "Best Hyperparameters\n";
    cout << "Learning Rate: " << gBest[0];
    cout << "\nHidden Neurons: " << round(gBest[1]);
    cout << "\nBatch Size: " << round(gBest[2]);
    cout << "\nHidden Layers: " << round(gBest[3]);
    cout << "\nValidation Score: " << gFit;

    return 0;
}


/*
=====================================================================
PROBLEM 43: NEURAL NETWORK HYPERPARAMETER OPTIMIZATION USING
            PARTICLE SWARM OPTIMIZATION (PSO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A researcher wants to maximize a neural network's classification
  accuracy by tuning 4 key HYPERPARAMETERS:
    1. x[0] = Learning Rate  (range: 0.001 to 0.1)
    2. x[1] = Hidden Neurons (range: 16 to 128)
    3. x[2] = Batch Size     (range: 16 to 128)
    4. x[3] = Hidden Layers  (range: 1 to 5)
- Instead of using a Genetic Algorithm (Problem 33) or slow Grid
  Search, we use PARTICLE SWARM OPTIMIZATION (PSO) with 20 particles
  moving through a 4-dimensional continuous search space over 100
  iterations.

KEY PSO CONCEPTS IN THIS PROGRAM (very important for the viva):
1. PARTICLE POSITION (x[0..3]) & VELOCITY (v[0..3]):
   - Each particle represents one complete hyperparameter combination
     stored as 4 doubles.
   - Velocity v[j] controls how each hyperparameter shifts in every
     iteration.
   - Because neurons, batch size, and layers must be whole numbers
     in practice, we print them using round() at the end.
2. MAXIMIZATION PSO (note the ">" sign!):
   - We want to MAXIMIZE validation accuracy (up to 100%).
   - Therefore, gFit starts at -1e18 (a huge negative number) and
     updates whenever fit > bestFit or fit > gFit!
3. FITNESS FUNCTION (Validation Accuracy):
   - Computes weighted absolute error from an ideal target
     (lr = 0.01, neurons = 64, batch = 32, layers = 2):
         error = |x[0]-0.01|*10 + |x[1]-64|*0.002
               + |x[2]-32|*0.001 + |x[3]-2|*0.1
         fitness = 100.0 / (1.0 + error)
   - When error == 0, validation score = 100.0 (100% accuracy).
   - Larger error gives a lower score.
4. PSO UPDATE EQUATIONS & PER-PARAMETER BOUNDS:
   - Velocity:
       v = 0.7*v + 1.5*r1*(pBest - x) + 1.5*r2*(gBest - x)
     (0.7 inertia + 1.5 cognitive pull + 1.5 social pull, with
      random r1, r2 in [0.00, 0.99]).
   - Position + Clamping:
       x[j] = max(low[j], min(high[j], x[j] + v[j]))
     keeps every hyperparameter strictly within its own [low, high]
     bounds.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, abs, max, min, round, copy,
  srand, rand, time) and skips writing std::.

SECTION 1: PROBLEM DATA & struct Particle
- const int N = 4; 4 hyperparameters (dimensions).
- const int P = 20; 20 particles in the swarm.
- struct Particle stores:
    * x[N], v[N], best[N] : current hyperparameters, velocity, and
      personal best (pBest).
    * fit, bestFit        : current validation score and personal
      best score.

SECTION 2: fitness(double x[])
- Calculates weighted error from the ideal hyperparameter values
  (0.01, 64, 32, 2).
- Returns 100.0 / (1.0 + error) as a percentage-like validation
  score in (0, 100]. Adding 1.0 prevents division by zero.

SECTION 3: INITIALIZATION
- srand(time(0)); seeds the random number generator.
- Declares p[P] (20 particles), gBest[N], and gFit = -1e18.
- Defines lower and upper bounds for all 4 hyperparameters:
    * low[N]  = {0.001, 16, 16, 1}
    * high[N] = {0.1, 128, 128, 5}
- For each particle i (0..19):
    * Initializes each hyperparameter x[j] randomly within
      [low[j], high[j]], sets v[j] = 0, and copies x into best[].
    * Evaluates fit and bestFit; updates gBest and gFit if
      particle i beats the global best so far (fit > gFit).

SECTION 4: PSO ITERATIONS (100 ITERATIONS)
- Loops t from 0 to 99:
    * For each particle i and hyperparameter j (0..3):
        - Generates random r1, r2 in [0.00, 0.99].
        - Updates v[j] using inertia (0.7), cognitive pull (1.5*r1),
          and social pull (1.5*r2).
        - Updates x[j] += v[j] and clamps to [low[j], high[j]].
    * Re-evaluates p[i].fit.
    * Updates pBest if p[i].fit > p[i].bestFit.
    * Updates gBest if p[i].fit > gFit.

SECTION 5: DISPLAY OUTPUT
- Prints "Best Hyperparameters":
    * Learning Rate  : gBest[0] (kept as decimal)
    * Hidden Neurons : round(gBest[1]) (rounded to integer)
    * Batch Size     : round(gBest[2]) (rounded to integer)
    * Hidden Layers  : round(gBest[3]) (rounded to integer)
    * Validation Score: gFit


=====================================================================
PART 3: DRY RUN (what happens during PSO iterations)
=====================================================================

- Iteration 0 (Initialization):
    * Suppose a random particle starts at
      {lr = 0.08, neurons = 110, batch = 90, layers = 4}.
    * error = |0.08-0.01|*10 + |110-64|*0.002 + |90-32|*0.001
            + |4-2|*0.1 = 0.70 + 0.092 + 0.058 + 0.20 = 1.05.
    * Validation Score = 100.0 / (1.0 + 1.05) = 48.78%.
- Iterations 1 to 100:
    * Particles closer to {0.01, 64, 32, 2} achieve much higher
      validation scores (e.g., 85%–95%) and become pBest and gBest.
    * Velocity and position updates (clamped to [low[j], high[j]])
      pull the entire swarm smoothly toward the optimum.
    * Over 100 iterations, gBest converges very close to
      {0.01, 64, 32, 2} and Validation Score approaches ~100!

EXAMPLE OUTPUT:
  Best Hyperparameters
  Learning Rate: 0.01
  Hidden Neurons: 64
  Batch Size: 32
  Hidden Layers: 2
  Validation Score: 100


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have used Particle Swarm Optimization to tune
four neural network hyperparameters: learning rate, hidden neurons,
batch size, and hidden layers. Each of the 20 particles has a
4-element position vector initialized within parameter-specific
low and high bounds. The fitness function computes a simulated
validation accuracy score using 100 divided by (1 plus weighted
error), so we maximize fitness starting gFit at -1e18. Over 100
iterations, particles update velocity and position using inertia
0.7 and cognitive/social weights of 1.5, with clamping to each
hyperparameter's valid range. Finally, the program displays the
optimized hyperparameters—rounding integer parameters—and the
maximum validation score."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(T = 100 iterations, P = 20 particles, N = 4 hyperparameters)

TIME COMPLEXITY: O(T * P * N)
- In each of the T iterations, we update velocity, position, and
  fitness across all P particles and N hyperparameters in O(N) time
  per particle.

SPACE COMPLEXITY: O(P * N)
- Storing P particles (each with x, v, and best arrays of size N)
  plus gBest, low, and high arrays of size N takes O(P * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How is a particle represented in this hyperparameter PSO?
A1. As a struct containing arrays x[4] (learning rate, neurons,
    batch size, layers), v[4] (velocity), and best[4] (personal
    best pBest), along with fit and bestFit.

Q2. Why do we use separate "low[N]" and "high[N]" arrays instead
    of one single bound?
A2. Because each hyperparameter has a completely different valid
    range: learning rate is [0.001, 0.1], neurons and batch size
    are [16, 128], and hidden layers is [1, 5]. Separate arrays
    let us initialize and clamp each dimension accurately.

Q3. Why do we use "round()" when printing neurons, batch size, and
    layers, but NOT for learning rate?
A3. PSO operates on continuous floating-point numbers (double).
    Learning rate is naturally a decimal, whereas hidden neurons,
    batch size, and hidden layers must be whole integers.

Q4. Why is gFit initialized to -1e18 and compared with ">"?
A4. Because we are MAXIMIZING validation accuracy (higher is
    better), so gFit starts at a huge negative number and updates
    whenever a particle achieves a higher validation score.

Q5. How does PSO hyperparameter tuning (Problem 43) compare to GA
    hyperparameter tuning (Problem 33)?
A5. GA uses discrete selection, crossover, and mutation on
    chromosomes, whereas PSO moves particles smoothly through
    continuous space using velocity, pBest, and gBest—making PSO
    naturally well-suited for continuous parameters like learning
    rate.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(T * P * N) and space complexity is
    O(P * N).
*/
