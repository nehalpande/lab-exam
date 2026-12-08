#include <bits/stdc++.h>
using namespace std;

int main() {
    const int T=5, A=8, ants=30, iterations=100;
    int coverage[T][A]={
        {1,1,1,0,0,0,0,0},
        {0,1,1,1,0,0,0,0},
        {0,0,1,1,1,1,0,0},
        {0,0,0,0,1,1,1,0},
        {0,0,0,0,0,1,1,1}
    };
    int cost[T]={5,4,6,3,5};
    double pher[T];
    fill(pher,pher+T,1.0);

    vector<int> best;
    double bestFit=-1;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            vector<int> selected;
            bool covered[A]={};

            for(int i=0;i<T;i++) {
                double p=pher[i]/(pher[i]+1.0);
                if((double)rand()/RAND_MAX<p) {
                    selected.push_back(i);
                    for(int j=0;j<A;j++)
                        covered[j]|=coverage[i][j];
                }
            }

            int count=0,totalCost=0;
            for(bool x:covered) count+=x;
            for(int i:selected) totalCost+=cost[i];
            if(selected.empty()) continue;

            double fitness=(double)count/(1+totalCost);

            if(fitness>bestFit) {
                bestFit=fitness;
                best=selected;
            }

            for(int i=0;i<T;i++) pher[i]*=0.8;
            for(int i:selected) pher[i]+=fitness;
        }
    }

    bool covered[A]={};
    int totalCost=0;
    cout<<"Selected Tower Locations: ";
    for(int i:best) {
        cout<<i+1<<" ";
        totalCost+=cost[i];
        for(int j=0;j<A;j++) covered[j]|=coverage[i][j];
    }

    int count=0;
    for(bool x:covered) count+=x;

    cout<<"\nCoverage: "<<count*100/A<<"%";
    cout<<"\nInstallation Cost: "<<totalCost;
}


/*
=====================================================================
PROBLEM 57: TELECOM TOWER PLACEMENT OPTIMIZATION USING ANT COLONY
            OPTIMIZATION (ACO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A telecom company has T = 5 candidate tower locations (Towers 1
  to 5) to cover A = 8 geographical city areas (Areas 0 to 7).
- Each tower covers a specific set of areas (given by the binary
  matrix coverage[5][8], where 1 = covered, 0 = not covered) and
  has an installation cost:
      cost[] = {5, 4, 6, 3, 5}
- The goal is to select a subset of towers that gives the BEST
  balance between MAXIMUM geographical coverage and MINIMUM
  installation cost (a Set Cover / Facility Location problem).
- We use ANT COLONY OPTIMIZATION (ACO) with 30 ants over 100
  iterations to find the optimal tower placement.

HOW DOES ACO WORK FOR TOWER PLACEMENT?
1. 1D PHEROMONE ARRAY (pher[5]):
   - Because the order of installing towers does not matter—only
     WHETHER each tower is selected or not—we use a 1D pheromone
     array pher[5], initialized to 1.0 for every tower.
2. ANT SOLUTION CONSTRUCTION (Probabilistic Selection):
   - For each tower i (0 to 4), an ant computes its selection
     probability:
         p = pher[i] / (pher[i] + 1.0)
     * Initially pher[i] = 1.0 -> p = 0.5 (50% chance).
     * Stronger pheromone pushes p closer to 1.0; evaporated
       pheromone pushes p closer to 0.0.
   - If a random number in [0, 1] is less than p, the ant selects
     Tower i and updates the covered[] array using bitwise OR
     (covered[j] |= coverage[i][j]).
   - Using OR ensures that if two towers cover the SAME area, it is
     still counted ONLY ONCE (no double-counting overlap!).
3. FITNESS FUNCTION (Coverage-to-Cost Ratio):
   - Formula:
         fitness = (double)count / (1 + totalCost)
   - "count" is the number of unique areas covered (out of 8).
   - "1 + totalCost" is in the denominator so higher cost lowers
     fitness (and +1 prevents division by zero).
   - HIGHER fitness = MORE coverage per unit of installation cost!
4. PHEROMONE EVAPORATION & DEPOSITION:
   - Evaporation: multiplies all 5 pheromones by 0.8 (20% decay).
   - Deposition: adds "fitness" to pher[i] for every tower i in the
     ant's selected subset, reinforcing cost-effective towers.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, vector, fill, rand,
  RAND_MAX) and skips writing std::.

SECTION 1: PROBLEM DATA & PHEROMONE INITIALIZATION
- const int T = 5, A = 8, ants = 30, iterations = 100;
  5 candidate towers, 8 city areas, 30 ants, 100 iterations.
- int coverage[T][A]: 5 x 8 binary matrix showing which areas each
  tower covers.
- int cost[T] = {5, 4, 6, 3, 5}; installation cost of each tower.
- double pher[T]; 1D pheromone array initialized to 1.0 using
  fill(pher, pher + T, 1.0).
- vector<int> best; and double bestFit = -1; track the highest-
  fitness tower subset found.

SECTION 2: MAIN ACO LOOP (100 ITERATIONS x 30 ANTS)
- For each iteration (it = 0..99) and each ant (a = 0..29):
    1. TOWER SELECTION:
       - Starts with empty selected vector and covered[A] = {}
         (all false).
       - Loops through all 5 towers (i = 0..4):
           * Computes p = pher[i] / (pher[i] + 1.0).
           * If (double)rand() / RAND_MAX < p, adds tower i to
             selected and marks its covered areas using
             covered[j] |= coverage[i][j].
    2. FITNESS EVALUATION & BEST UPDATE:
       - Counts total unique covered areas ("count") and sums
         cost[i] into "totalCost".
       - If selected is empty, uses "continue" to skip.
       - Computes fitness = (double)count / (1 + totalCost).
       - If fitness > bestFit, updates bestFit and best = selected.
    3. PHEROMONE EVAPORATION & DEPOSITION:
       - Evaporates all 5 pheromones: pher[i] *= 0.8 (20% decay).
       - Deposits "fitness" onto pher[i] for each selected tower.

SECTION 3: FINAL EVALUATION & DISPLAY OUTPUT
- Loops through the best tower subset, prints 1-based tower IDs
  (i + 1), sums their installation cost, and marks their covered
  areas.
- Prints:
    * Selected Tower Locations
    * Coverage percentage: count * 100 / A
    * Installation Cost: totalCost


=====================================================================
PART 3: DRY RUN (comparing candidate tower subsets)
=====================================================================

Let's check the fitness = count / (1 + totalCost) of key subsets:
1. All 5 towers {1, 2, 3, 4, 5}:
   - Covers 8/8 areas (100%), Cost = 23 -> Fitness = 8 / 24 = 0.333.
2. Full coverage {1, 3, 5}:
   - Covers 8/8 areas (100%), Cost = 5+6+5 = 16 -> Fitness = 8/17 = 0.471.
3. Tower 4 alone {4}:
   - Covers {4, 5, 6} = 3 areas (37%), Cost = 3 -> Fitness = 3 / (1+3) = 0.75!
4. Towers 2 & 4 {2, 4}:
   - Covers {1, 2, 3} U {4, 5, 6} = 6 areas (75%), Cost = 4+3 = 7
   - Fitness = 6 / (1+7) = 0.75!

- Both {4} and {2, 4} achieve the maximum fitness of 0.75 (since
  fitness uses strict ">", whichever of these two is discovered
  first becomes best).

EXAMPLE OUTPUT:
  Selected Tower Locations: 2 4
  Coverage: 75%
  Installation Cost: 7
  (or Selected Tower Locations: 4, Coverage: 37%, Installation Cost: 3)


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented an Ant Colony Optimization
system for telecom tower placement across 5 candidate locations and
8 city areas. Because tower selection is order-independent,
pheromones are stored in a 1D array of size 5, initialized to 1.0.
Over 100 iterations, 30 ants each select towers probabilistically
using pher[i] divided by (pher[i] + 1), and combine their coverage
using bitwise OR so overlapping areas are counted only once. The
fitness function maximizes covered areas divided by (1 plus total
installation cost). After each ant finishes, pheromones evaporate
by 20% and the solution's fitness is deposited on the selected
towers. Finally, the program outputs the optimal tower locations,
coverage percentage, and total installation cost."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(ITER = 100 iterations, ANTS = 30 ants, T = 5 towers, A = 8 areas)

TIME COMPLEXITY: O(ITER * ANTS * T * A)
- In each iteration, each ant loops over T towers, and for each
  selected tower updates A areas in O(A), taking O(T * A) per ant.

SPACE COMPLEXITY: O(T * A)
- Storing the coverage[T][A] matrix takes O(T * A) memory, while
  pher[T], cost[T], selected, best, and covered[A] take O(T + A).


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. Why is a 1D pheromone array "pher[T]" used instead of a 2D
    matrix?
A1. Because tower placement is a subset selection problem—the order
    in which towers are chosen does not matter, only whether each
    tower is included or excluded.

Q2. What does "covered[j] |= coverage[i][j]" do?
A2. It performs a bitwise OR. If area j is covered by Tower i
    (coverage[i][j] == 1), covered[j] becomes true. If two selected
    towers both cover area j, it stays true and is counted only
    once—preventing double-counting of overlapping coverage.

Q3. Explain the fitness formula "(double)count / (1 + totalCost)".
A3. It measures coverage efficiency (areas covered per unit cost).
    Maximizing this ratio rewards covering more areas while keeping
    installation cost low, and adding 1 avoids division by zero.

Q4. Why do we cast "count" to "(double)" in
    "(double)count / (1 + totalCost)"?
A4. Because both count and (1 + totalCost) are integers. Without
    casting to double, C++ would perform integer division and
    truncate the result to 0!

Q5. What is the role of pheromone evaporation (pher[i] *= 0.8)?
A5. Evaporation reduces old pheromone trails by 20% so expensive or
    low-coverage towers fade out, preventing the colony from
    getting stuck on early suboptimal placements.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(ITER * ANTS * T * A) and space complexity
    is O(T * A).
*/
