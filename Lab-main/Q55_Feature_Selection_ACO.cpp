#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N=20, ants=30, iterations=100;
    double relevance[N]={
        0.9,0.8,0.2,0.7,0.3,0.95,0.4,0.6,0.1,0.85,
        0.5,0.2,0.75,0.3,0.9,0.4,0.65,0.15,0.8,0.25
    };
    double pher[N];
    fill(pher,pher+N,1.0);

    vector<int> best;
    double bestFit=-1;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            vector<int> selected;
            double quality=0;

            for(int i=0;i<N;i++) {
                double probability=pher[i]/(pher[i]+1.0);
                double randomValue=(double)rand()/RAND_MAX;
                if(randomValue<probability) {
                    selected.push_back(i);
                    quality+=relevance[i];
                }
            }

            if(selected.empty()) continue;

            // Illustrative fitness; actual accuracy needs a classifier and dataset.
            double accuracy=quality/selected.size();
            double fitness=accuracy-0.01*selected.size();

            if(fitness>bestFit) {
                bestFit=fitness;
                best=selected;
            }

            for(int i=0;i<N;i++) pher[i]*=0.8;
            for(int i:selected) pher[i]+=fitness;
        }
    }

    cout<<"Selected Features: ";
    for(int i:best) cout<<i+1<<" ";
    cout<<"\nNumber of Selected Features: "<<best.size();
    cout<<"\nIllustrative Fitness: "<<bestFit;
    cout<<"\nNote: Train and evaluate a classifier to obtain real accuracy.";
}

/*
=====================================================================
PROBLEM 55: MACHINE LEARNING FEATURE SELECTION USING ANT COLONY
            OPTIMIZATION (ACO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A machine learning dataset has N = 20 features (Feature 1 to 20).
- Some features are highly informative (relevance 0.95, 0.90),
  while others are noisy or irrelevant (relevance 0.10, 0.15).
- Including irrelevant features slows down training and hurts model
  efficiency.
- We use ANT COLONY OPTIMIZATION (ACO) with 30 ants over 100
  iterations to select the best SUBSET of features that MAXIMIZES
  accuracy while MINIMIZING the number of selected features.

HOW DOES ACO WORK FOR FEATURE SELECTION?
1. 1D PHEROMONE ARRAY (pher[20]):
   - Unlike routing problems (which care about the ORDER of nodes
     and use a 2D matrix pher[i][j]), feature selection only cares
     about WHETHER feature i is included or excluded.
   - So we use a simple 1D array pher[20], where pher[i] stores the
     desirability of selecting Feature i (all initialized to 1.0).
2. ANT SUBSET CONSTRUCTION (Probabilistic Inclusion):
   - For each of the 20 features, an ant calculates the probability
     of selecting Feature i:
         probability = pher[i] / (pher[i] + 1.0)
   - Notice how this works:
       * Initially pher[i] = 1.0 -> probability = 1 / 2 = 0.5 (50%).
       * As pher[i] grows larger -> probability approaches 1.0 (very
         likely to be selected).
       * As pher[i] evaporates toward 0 -> probability approaches 0
         (very likely to be excluded).
   - If a random number in [0, 1] is less than probability, the ant
     adds Feature i to its "selected" subset.
3. FITNESS FUNCTION (Maximization):
   - Formula:
         accuracy = quality / selected.size()
         fitness  = accuracy - 0.01 * selected.size()
   - "accuracy" is the average relevance of the selected features.
   - "- 0.01 * selected.size()" penalizes picking too many features.
   - HIGHER fitness = BETTER feature subset!
4. PHEROMONE EVAPORATION & DEPOSITION:
   - Evaporation: multiplies every pher[i] by 0.8 (20% decay) so
     unused/weak features fade out.
   - Deposition: adds "fitness" directly to pher[i] for every
     feature i that was selected in the ant's subset. High-fitness
     subsets leave stronger pheromone on their chosen features!


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, vector, fill, rand,
  RAND_MAX) and skips writing std::.

SECTION 1: PROBLEM DATA & INITIALIZATION
- const int N = 20, ants = 30, iterations = 100;
  20 features, 30 ants per iteration, 100 iterations.
- double relevance[N]: simulated relevance/quality score for each
  of the 20 features (ranging from 0.10 to 0.95).
- double pher[N]; 1D pheromone array initialized to 1.0 using
  fill(pher, pher + N, 1.0).
- vector<int> best; and double bestFit = -1; track the highest-
  fitness feature subset found.

SECTION 2: MAIN ACO LOOP (100 ITERATIONS x 30 ANTS)
- For each iteration (it = 0..99) and each ant (a = 0..29):
    1. SUBSET CONSTRUCTION:
       - Loops through all 20 features (i = 0..19):
           * Computes probability = pher[i] / (pher[i] + 1.0).
           * Generates randomValue = (double)rand() / RAND_MAX.
           * If randomValue < probability, adds i to "selected" and
             adds relevance[i] to "quality".
       - If selected.empty() (0 features picked), uses "continue"
         to skip this ant and avoid division by zero.
    2. FITNESS EVALUATION & BEST UPDATE:
       - Computes accuracy = quality / selected.size().
       - Computes fitness = accuracy - 0.01 * selected.size().
       - If fitness > bestFit, updates bestFit and best = selected.
    3. PHEROMONE EVAPORATION & DEPOSITION:
       - Evaporates all 20 pheromones: pher[i] *= 0.8 (20% decay).
       - Deposits "fitness" onto pher[i] for each feature i in
         selected.

SECTION 3: DISPLAY OUTPUT
- Prints "Selected Features:" as 1-based indices (i + 1),
  "Number of Selected Features:", "Illustrative Fitness:", and a
  note reminding that real accuracy comes from training a
  classifier on a dataset.


=====================================================================
PART 3: DRY RUN (comparing all features vs selected features)
=====================================================================

1. USING ALL 20 FEATURES (Baseline):
   - Sum of relevance = 10.7, count = 20.
   - Average relevance (accuracy) = 10.7 / 20 = 0.535.
   - Fitness = 0.535 - (0.01 * 20) = 0.335 (low!).

2. DURING 100 ACO ITERATIONS:
   - Ants that select high-relevance features—like Feature 6 (0.95),
     Feature 1 (0.90), Feature 15 (0.90), Feature 10 (0.85)—and
     drop low-relevance features (0.10, 0.15, 0.20) achieve much
     higher fitness (around 0.88 to 0.94).
   - High-relevance features accumulate strong pheromone (raising
     pher[i] / (pher[i] + 1) closer to 1), while weak features
     evaporate toward 0.
   - Final selected subset beats the all-features baseline (0.335)
     by a wide margin!

EXAMPLE OUTPUT:
  Selected Features: 1 6 15
  Number of Selected Features: 3
  Illustrative Fitness: 0.886667
  Note: Train and evaluate a classifier to obtain real accuracy.


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented Ant Colony Optimization for
feature selection on a 20-feature dataset. Because feature order
does not matter, pheromones are stored in a 1D array of size 20,
all initialized to 1.0. Over 100 iterations, 30 ants each construct
a candidate feature subset by including each feature i with
probability pher[i] divided by (pher[i] + 1). The fitness function
computes the average relevance of selected features minus a 0.01
penalty per selected feature, skipping empty subsets. After each
ant finishes, all pheromones evaporate by 20% and the subset's
fitness is deposited onto the selected features. Compared to using
all 20 features—which gives a fitness of 0.335—ACO selects only the
most relevant features and achieves a much higher fitness."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(ITER = 100 iterations, ANTS = 30 ants, N = 20 features)

TIME COMPLEXITY: O(ITER * ANTS * N)
- In each iteration, each ant loops over all N features to build
  its subset, evaporate pheromones, and deposit pheromones, taking
  O(N) time per ant.

SPACE COMPLEXITY: O(N)
- Storing the relevance[N], pher[N], selected, and best arrays
  takes O(N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. Why did you use a 1D pheromone array "pher[N]" here instead of
    a 2D matrix "pher[N][N]" like in Problems 47–51?
A1. In routing or scheduling, the ORDER of nodes matters (edge
    from i to j). In feature selection, only the presence or
    absence of each feature matters, so a 1D array storing one
    pheromone value per feature is simpler and faster.

Q2. Explain the selection probability formula
    "pher[i] / (pher[i] + 1.0)".
A2. It smoothly converts any non-negative pheromone value into a
    probability strictly between 0 and 1. When pher[i] = 1, the
    probability is 0.5; as pher[i] grows, it approaches 1; as
    pher[i] shrinks toward 0, it approaches 0.

Q3. Why is "if (selected.empty()) continue;" necessary?
A3. If an ant randomly selects 0 features, dividing "quality" by
    "selected.size()" would cause a division-by-zero error.
    Skipping empty subsets prevents crashes and avoids useless
    pheromone updates.

Q4. Why does the fitness formula subtract "0.01 * selected.size()"?
A4. It acts as a parsimony (complexity) penalty—encouraging the
    colony to pick fewer features when adding extra features does
    not significantly improve accuracy.

Q5. How does ACO feature selection (Problem 55) compare to Binary
    PSO (Problem 44) and Genetic Algorithm (Problem 32)?
A5. GA evolves binary chromosomes via crossover and mutation,
    Binary PSO updates bits using continuous velocities and a
    sigmoid function, and ACO builds subsets probabilistically
    using shared pheromone trails with evaporation and deposition.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(ITER * ANTS * N) and space complexity is
    O(N).
*/
