
#include <bits/stdc++.h>
using namespace std;

const int N = 20, P = 20;

double relevance[N] = {
    0.9,0.8,0.7,0.2,0.1,
    0.85,0.3,0.75,0.4,0.2,
    0.95,0.6,0.1,0.8,0.3,
    0.7,0.2,0.9,0.4,0.1
};

struct Particle {
    int x[N], best[N];
    double v[N];
    double fit, bestFit;
};

double fitness(int x[]) {
    double score = 0;
    int count = 0;

    for(int i = 0; i < N; i++) {
        if(x[i] == 1) {
            score += relevance[i];
            count++;
        }
    }

    if(count == 0) return -100;

    return score/count - 0.01*count;
}

double sigmoid(double x) {
    return 1.0/(1.0+exp(-x));
}

int main() {
    srand(time(0));

    Particle p[P];
    int gBest[N] = {};
    double gFit = -1e18;

    for(int i = 0; i < P; i++) {
        for(int j = 0; j < N; j++) {
            p[i].x[j] = rand()%2;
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

                p[i].x[j] = (rand()%100)/100.0
                    < sigmoid(p[i].v[j]);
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

    cout << "Selected Features:\n";

    for(int i = 0; i < N; i++)
        if(gBest[i])
            cout << "Feature " << i+1 << " ";

    cout << "\nFitness: " << gFit;

    return 0;
}



/*
=====================================================================
PROBLEM 44: MACHINE LEARNING FEATURE SELECTION USING BINARY PARTICLE
            SWARM OPTIMIZATION (BINARY PSO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A machine learning dataset has 20 features (Feature 1 to 20).
- Some features are very useful (relevance 0.95, 0.90), while others
  are irrelevant or noisy (relevance 0.10, 0.20).
- Using all 20 features wastes computation and lowers model
  efficiency.
- We want to find the best SUBSET of features that MAXIMIZES
  classification accuracy while MINIMIZING the number of selected
  features.
- Standard PSO works with continuous numbers, so here we use
  BINARY PSO (BPSO) where every particle's position is a binary
  vector of 0s and 1s (1 = feature selected, 0 = feature excluded).

HOW DOES BINARY PSO WORK? (very important for the viva)
- In Binary PSO, velocity v[j] is still a continuous decimal number,
  updated with the standard PSO equation:
      v = 0.7*v + 1.5*r1*(pBest - x) + 1.5*r2*(gBest - x)
- Instead of adding v directly to x (x = x + v), Binary PSO passes
  v through the SIGMOID FUNCTION:
      sigmoid(v) = 1.0 / (1.0 + exp(-v))
- The sigmoid function squashes any velocity (from -infinity to
  +infinity) into a PROBABILITY between 0 and 1:
    * High positive velocity -> sigmoid(v) is close to 1 -> high
      chance that feature j is set to 1 (selected).
    * High negative velocity -> sigmoid(v) is close to 0 -> high
      chance that feature j is set to 0 (excluded).
    * Velocity = 0 -> sigmoid(0) = 0.5 -> 50/50 chance.
- We generate a random decimal r in [0.00, 0.99]:
    * If r < sigmoid(v), set x[j] = 1; otherwise set x[j] = 0.

FITNESS FUNCTION (Maximization):
- Formula:
      fitness = (score / count) - 0.01 * count
- (score / count) is the average relevance/accuracy of selected
  features.
- (- 0.01 * count) penalizes picking too many features.
- If count == 0 (no features selected), returns -100 to strongly
  reject empty subsets and avoid division by zero.
- HIGHER fitness = BETTER feature subset (gFit starts at -1e18 and
  updates using ">").


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, exp, copy, srand, rand,
  time) and skips writing std::.

SECTION 1: PROBLEM DATA & struct Particle
- const int N = 20; 20 dataset features.
- const int P = 20; 20 particles in the swarm.
- double relevance[N]: simulated accuracy/relevance score for each
  of the 20 features (ranging from 0.10 to 0.95).
- struct Particle stores:
    * int x[N], best[N] : binary position (0/1) and personal best
      binary subset (pBest).
    * double v[N]       : continuous velocity for each feature.
    * double fit, bestFit: current fitness and personal best fitness.

SECTION 2: fitness(int x[])
- Loops i from 0 to N - 1:
    * If x[i] == 1, adds relevance[i] to score and increments count.
- If count == 0, returns -100 (heavy penalty for empty subset).
- Returns (score / count) - 0.01 * count.

SECTION 3: sigmoid(double x)
- Computes 1.0 / (1.0 + exp(-x)), converting continuous velocity
  into a selection probability in (0, 1).

SECTION 4: INITIALIZATION
- srand(time(0)); seeds the random number generator.
- Declares p[P] (20 particles), gBest[N] = {}, and gFit = -1e18
  (very small starting value for maximization).
- For each particle i (0..19):
    * Randomly sets each bit x[j] to 0 or 1 (rand() % 2), sets
      v[j] = 0, and copies x into best[].
    * Evaluates fit and bestFit; updates gBest and gFit if
      particle i has a higher fitness than gFit.

SECTION 5: BINARY PSO ITERATIONS (100 ITERATIONS)
- Loops t from 0 to 99:
    * For each particle i and feature j (0..19):
        - Generates random r1, r2 in [0.00, 0.99].
        - Updates continuous velocity v[j] using inertia (0.7),
          cognitive pull (1.5*r1), and social pull (1.5*r2).
        - Updates binary position x[j]:
          p[i].x[j] = (rand()%100)/100.0 < sigmoid(p[i].v[j]);
          (C++ converts the true/false comparison directly to 1/0).
    * Recomputes p[i].fit.
    * Updates pBest if p[i].fit > p[i].bestFit.
    * Updates gBest if p[i].fit > gFit.

SECTION 6: DISPLAY OUTPUT
- Loops through all 20 features and prints "Feature i+1" for every
  feature where gBest[i] == 1, followed by "Fitness: " and gFit.


=====================================================================
PART 3: DRY RUN (comparing all features vs selected features)
=====================================================================

1. USING ALL 20 FEATURES (x = all 1s):
   - Sum of relevance = 9.95, count = 20.
   - Average relevance = 9.95 / 20 = 0.4975.
   - Fitness = 0.4975 - (0.01 * 20) = 0.2975 (very low!).

2. DURING 100 BINARY PSO ITERATIONS:
   - Particles that turn OFF low-relevance features (0.1, 0.2) and
     keep high-relevance features (like Feature 11 = 0.95, Feature
     1 = 0.90, Feature 18 = 0.90) get much higher fitness and become
     pBest and gBest.
   - Velocity v[j] becomes positive for good features (pushing
     sigmoid(v) toward 1) and negative for noisy features (pushing
     sigmoid(v) toward 0).
   - Final selected subset achieves a much higher fitness (e.g.,
     0.86 to 0.94) compared to 0.2975 for all 20 features!

EXAMPLE OUTPUT:
  Selected Features:
  Feature 1 Feature 11 Feature 18
  Fitness: 0.886667


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented Binary Particle Swarm
Optimization for feature selection on a 20-feature dataset. Each of
the 20 particles has a 20-bit binary position vector where 1 means
the feature is selected and 0 means it is excluded, along with a
continuous velocity vector. The fitness function maximizes average
feature relevance minus a 0.01 penalty per selected feature,
returning -100 if no features are selected. Over 100 iterations,
velocities update using inertia 0.7 and cognitive/social weights of
1.5 toward pBest and gBest, and the sigmoid function converts each
velocity into a probability to set each feature bit to 0 or 1.
Compared to using all 20 features—which gives a fitness of about
0.30—Binary PSO selects only the most relevant features and
achieves a much higher fitness."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(T = 100 iterations, P = 20 particles, N = 20 features)

TIME COMPLEXITY: O(T * P * N)
- In each of the T iterations, we update velocity, apply sigmoid,
  update binary position, and evaluate fitness across all P
  particles and N features in O(N) time per particle.

SPACE COMPLEXITY: O(P * N)
- Storing P particles (each with x, best, and v arrays of size N)
  plus gBest of size N takes O(P * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is the difference between standard PSO and Binary PSO?
A1. In standard PSO, particle positions are continuous real numbers
    updated by x = x + v. In Binary PSO, positions are binary
    (0 or 1), and velocity v is passed through a sigmoid function
    to give the probability that a bit becomes 1.

Q2. Why do we use the sigmoid function "1.0 / (1.0 + exp(-x))"?
A2. Because velocity v can be any real number (negative or
    positive), whereas a probability must lie strictly between 0
    and 1. Sigmoid smoothly maps any real number into (0, 1).

Q3. Explain the line:
    "p[i].x[j] = (rand()%100)/100.0 < sigmoid(p[i].v[j]);"
A3. It generates a random decimal between 0.00 and 0.99 and
    compares it to sigmoid(v[j]). If the random number is smaller,
    the comparison evaluates to true (stored as 1, selecting the
    feature); otherwise false (stored as 0, excluding the feature).

Q4. Why does fitness() return -100 when count == 0?
A4. If all 20 bits are 0, dividing score by count would cause a
    division-by-zero crash. Returning -100 prevents the crash and
    ensures empty feature subsets are never chosen as pBest/gBest.

Q5. Why is gFit initialized to -1e18 and compared using ">"?
A5. Because we are MAXIMIZING fitness (higher accuracy and fewer
    irrelevant features), so gFit starts at a huge negative number
    and updates whenever a particle achieves a higher fitness.

Q6. How does Binary PSO (Problem 44) compare to Genetic Algorithm
    feature selection (Problem 32)?
A6. GA uses crossover and bit-flip mutation on binary chromosomes,
    while Binary PSO uses continuous velocities, pBest/gBest
    memory, and sigmoid probabilities to flip bits—and runs in
    O(T * P * N) without needing to sort the population each step.

Q7. What is the time and space complexity of your code?
A7. Time complexity is O(T * P * N) and space complexity is
    O(P * N).
*/
