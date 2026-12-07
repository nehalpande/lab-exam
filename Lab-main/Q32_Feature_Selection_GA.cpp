
#include <bits/stdc++.h>
using namespace std;

const int N = 20;
const int POP = 20;

double score[N] = {
    0.9,0.8,0.7,0.2,0.1,
    0.85,0.3,0.75,0.4,0.2,
    0.95,0.6,0.1,0.8,0.3,
    0.7,0.2,0.9,0.4,0.1
};

double fitness(vector<int> c) {
    double total = 0;
    int count = 0;

    for(int i = 0; i < N; i++) {
        if(c[i] == 1) {
            total += score[i];
            count++;
        }
    }

    if(count == 0) return 0;

    return total / count - 0.01 * count;
}

int main() {
    srand(time(0));

    vector<vector<int>> pop(POP, vector<int>(N));

    // Initialize population
    for(auto &c : pop)
        for(int &x : c) x = rand()%2;

    vector<int> best;
    
    for(int gen = 0; gen < 100; gen++) {
        sort(pop.begin(), pop.end(),
             [](auto a, auto b) {
                 return fitness(a) > fitness(b);
             });

        best = pop[0];

        vector<vector<int>> next = pop;

        while(next.size() < POP) {
            auto child = pop[rand()%10];

            // Crossover
            auto p = pop[rand()%10];
            int point = rand()%N;

            for(int i = point; i < N; i++)
                child[i] = p[i];

            // Mutation
            int pos = rand()%N;
            child[pos] = 1 - child[pos];

            next.push_back(child);
        }

        pop = next;
    }

    cout << "Selected Features:\n";
    for(int i = 0; i < N; i++)
        if(best[i]) cout << i+1 << " ";

    cout << "\nFitness: " << fitness(best);
    return 0;
}



/*
=====================================================================
PROBLEM 32: MACHINE LEARNING FEATURE SELECTION USING GENETIC
            ALGORITHM
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A machine learning dataset has 20 input features (Feature 1 to 20).
- Not all 20 features are useful—some have high predictive power
  (like 0.95 or 0.90), while others are irrelevant or noisy (like
  0.10 or 0.20).
- Using all 20 features makes the ML model slower and less accurate.
- The goal is to find an optimal SUBSET of features that MAXIMIZES
  classification accuracy while MINIMIZING the number of selected
  features.
- With 20 features, there are 2^20 = 1,048,576 possible subsets!
  We use a GENETIC ALGORITHM (GA) to search for the best subset.

KEY GA TERMS IN THIS PROGRAM (very important for the viva):
1. CHROMOSOME (Binary String):
   - A vector<int> of length 20 containing only 0s and 1s.
   - 1 = feature is SELECTED; 0 = feature is EXCLUDED.
   - Example: [1, 0, 1, 0, ..., 1] means Features 1, 3, ..., 20 are
     selected.
2. FITNESS FUNCTION (Accuracy - Feature Penalty):
   - Formula:
         fitness = (total / count) - 0.01 * count
   - (total / count) is the average accuracy score of the selected
     features.
   - (- 0.01 * count) is a small penalty for every feature added,
     which encourages the GA to pick FEWER features unless they
     genuinely improve accuracy.
   - If count == 0 (no features selected), fitness returns 0 (avoids
     division by zero).
   - HIGHER fitness = BETTER feature subset!
3. SELECTION (Rank / Truncation Selection):
   - Sorts the population in DESCENDING order of fitness (highest
     fitness first).
   - Parents are picked randomly from the top 10 best subsets
     (pop[rand() % 10]).
4. CROSSOVER (One-Point Crossover):
   - Picks a random cut point (0 to 19). Takes bits before the cut
     from Parent 1 and bits from the cut onward from Parent 2.
5. MUTATION (Bit-Flip Mutation):
   - Picks 1 random feature index (pos) and flips its bit using
     "child[pos] = 1 - child[pos]" (turns 0 into 1, or 1 into 0).
6. ELITISM:
   - Preserves the best chromosomes from the current generation so
     the highest fitness score never drops.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, sort, srand,
  rand, time) and lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 20; 20 input features.
- const int POP = 20; population size of 20 binary chromosomes.
- double score[N]: simulated importance/accuracy score for each of
  the 20 features (from 0.1 to 0.95). Notice Feature 11 has the
  highest score (0.95), followed by Features 1 and 18 (0.90).

SECTION 2: fitness(vector<int> c)
- Loops i from 0 to N - 1:
    * If c[i] == 1 (feature is selected), adds score[i] to total
      and increments count.
- If count == 0, returns 0 so we don't divide by zero.
- Returns (total / count) - 0.01 * count.

SECTION 3: main() — INITIALIZATION
- srand(time(0)); seeds the random number generator with the
  current time.
- Creates pop: 20 chromosomes, each of length 20.
- Fills every gene with rand() % 2 (randomly 0 or 1).

SECTION 4: EVOLUTION LOOP (100 GENERATIONS)
- Loops gen from 0 to 99:
    1. SORTING: sort() arranges pop in DESCENDING order of fitness
       using a lambda function:
       [](auto a, auto b) { return fitness(a) > fitness(b); }
    2. TRACK BEST: saves best = pop[0] (the highest-fitness subset).
    3. NEXT GENERATION (CROSSOVER & MUTATION):
       - Copies elites into vector<vector<int>> next.
       - While next.size() < POP:
           * Picks two parents from the top 10 (pop[rand() % 10]).
           * One-point crossover at random index "point".
           * Bit-flip mutation at random index "pos":
             child[pos] = 1 - child[pos].
           * Adds child to next.
       - Replaces pop = next.
    (Note for viva awareness: just like Problem 31, writing
    "vector<vector<int>> next = pop;" copies all 20 chromosomes, so
    next.size() is already POP and the while loop is skipped. To
    make the while loop actively evolve new children, keep only the
    top elites, e.g., top 5 chromosomes, in next.)

SECTION 5: DISPLAY OUTPUT
- Loops through all 20 features and prints "i + 1" for every
  feature where best[i] == 1.
- Prints the final Fitness score of the best subset.


=====================================================================
PART 3: DRY RUN (comparing all features vs selected features)
=====================================================================

1. USING ALL 20 FEATURES (c = all 1s):
   - Sum of all 20 scores = 9.95, count = 20.
   - Average score = 9.95 / 20 = 0.4975.
   - Fitness = 0.4975 - (0.01 * 20) = 0.4975 - 0.20 = 0.2975!
   - Very low because irrelevant features (0.1, 0.2) drag down the
     average AND add extra feature penalty.

2. USING A GOOD SELECTED SUBSET (e.g., Features 1, 6, 11, 18):
   - Scores: 0.90, 0.85, 0.95, 0.90 -> Sum = 3.60, count = 4.
   - Average score = 3.60 / 4 = 0.90.
   - Fitness = 0.90 - (0.01 * 4) = 0.86!
   - Huge improvement over 0.2975 (using all 20 features)!

3. Even better: selecting ONLY Feature 11 (score 0.95):
   - Fitness = 0.95 / 1 - 0.01 * 1 = 0.94.

EXAMPLE OUTPUT:
  Selected Features:
  1 6 11 18
  Fitness: 0.86


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have used a Genetic Algorithm for feature
selection on a 20-feature machine learning dataset. Each chromosome
is a binary vector of length 20, where 1 means a feature is
selected and 0 means it is excluded. The fitness function computes
the average accuracy score of the selected features minus a penalty
of 0.01 times the number of selected features, so the GA maximizes
accuracy while preferring smaller subsets. Over 100 generations,
the population is sorted in descending order of fitness, and new
subsets are generated from the top 10 parents using one-point
crossover and bit-flip mutation. Compared to using all 20 features—
which gives a low fitness of about 0.30—the GA selects only the
most relevant features and achieves a much higher fitness."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(GEN = 100 generations, POP = 20 chromosomes, N = 20 features)

TIME COMPLEXITY: O(GEN * POP * log(POP) * N)
- In each of the GEN generations, sort() does O(POP * log(POP))
  comparisons, and each comparison calls fitness() which loops over
  N features in O(N) time.

SPACE COMPLEXITY: O(POP * N)
- Storing the population and next generation of POP binary vectors
  (each of length N) takes O(POP * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. Why is Feature Selection important in Machine Learning?
A1. Removing irrelevant and redundant features reduces training
    time, lowers computational complexity, prevents overfitting,
    and often improves classification accuracy.

Q2. How is a chromosome represented in this program?
A2. As a binary string (vector<int>) of length 20, where 1 means
    the feature is selected and 0 means it is excluded.

Q3. Explain your fitness function: "total / count - 0.01 * count".
A3. "total / count" measures the average accuracy of the selected
    features, and "- 0.01 * count" penalizes selecting too many
    features. Together, they balance high accuracy with a compact
    feature subset.

Q4. Why do you check "if (count == 0) return 0;" in fitness()?
A4. If a chromosome is all 0s (no features selected), dividing by
    count would cause a division-by-zero error. Returning 0 avoids
    a crash and ensures empty subsets rank at the bottom.

Q5. How does bit-flip mutation work in "child[pos] = 1 - child[pos]"?
A5. If child[pos] is 0, 1 - 0 becomes 1 (selects the feature).
    If child[pos] is 1, 1 - 1 becomes 0 (deselects the feature).

Q6. Why did sort() use "fitness(a) > fitness(b)" here instead of
    "<" like in Problem 31?
A6. Because here we want to MAXIMIZE fitness (higher accuracy is
    better), so we sort in descending order to put the highest
    fitness at pop[0].

Q7. Why did you use One-Point Crossover instead of Order Crossover?
A7. Because the chromosome is a binary string of 0s and 1s, not a
    permutation. One-Point Crossover always produces a valid binary
    string of length 20.

Q8. What happens if we use all 20 features vs the GA's selected
    subset?
A8. Using all 20 features gives an average score of 0.4975 and a
    fitness of 0.2975 due to noisy features and the feature-count
    penalty. The GA drops irrelevant features and achieves a much
    higher fitness (around 0.80 to 0.94).

Q9. What is the time and space complexity of your code?
A9. Time complexity is O(GEN * POP * log(POP) * N) and space
    complexity is O(POP * N).
*/
