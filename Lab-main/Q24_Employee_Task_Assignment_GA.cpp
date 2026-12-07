#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 8;
const int POP = 50;
const int GEN = 100;

using Chromosome = vector<int>;

vector<Chromosome> population;

int compatibility[N][N] = {
    {90, 60, 70, 50, 80, 65, 55, 75},
    {65, 95, 60, 70, 55, 80, 75, 50},
    {50, 70, 90, 65, 75, 60, 80, 55},
    {75, 55, 65, 95, 60, 70, 50, 80},
    {80, 65, 50, 60, 90, 75, 55, 70},
    {55, 80, 70, 50, 65, 95, 60, 75},
    {60, 50, 80, 75, 70, 55, 90, 65},
    {70, 75, 55, 80, 50, 60, 65, 95}
};

mt19937 rng(42);

// 2. Fitness function
double fitness(Chromosome c)
{
    int total = 0;

    for (int i = 0; i < N; i++)
        total += compatibility[i][c[i]];

    return -total;
}

// 3. Initialize population
void initializePopulation()
{
    for (int i = 0; i < POP; i++)
    {
        Chromosome c(N);
        iota(c.begin(), c.end(), 0);

        shuffle(c.begin(), c.end(), rng);

        population.push_back(c);
    }
}

// 4. Tournament selection
Chromosome selection()
{
    Chromosome a = population[rng() % POP];
    Chromosome b = population[rng() % POP];

    return fitness(a) < fitness(b) ? a : b;
}

// 5. Order crossover
Chromosome crossover(Chromosome p1,
                     Chromosome p2)
{
    Chromosome child(N, -1);

    int a = rng() % N;
    int b = rng() % N;

    if (a > b)
        swap(a, b);

    for (int i = a; i <= b; i++)
        child[i] = p1[i];

    int pos = (b+1) % N;

    for (int i = 0; i < N; i++)
    {
        int gene = p2[(b+1+i) % N];

        if (find(child.begin(), child.end(), gene)
            == child.end())
        {
            child[pos] = gene;
            pos = (pos+1) % N;
        }
    }

    return child;
}

// 6. Mutation
void mutation(Chromosome &c)
{
    if (rng() % 100 < 10)
    {
        int a = rng() % N;
        int b = rng() % N;

        swap(c[a], c[b]);
    }
}

// 7. Genetic Algorithm
Chromosome geneticAlgorithm()
{
    initializePopulation();

    Chromosome best = population[0];

    for (int gen = 0; gen < GEN; gen++)
    {
        for (Chromosome c : population)
        {
            if (fitness(c) < fitness(best))
                best = c;
        }

        vector<Chromosome> newPopulation;

        newPopulation.push_back(best);

        while (newPopulation.size() < POP)
        {
            Chromosome p1 = selection();
            Chromosome p2 = selection();

            Chromosome child = crossover(p1, p2);
            mutation(child);

            newPopulation.push_back(child);
        }

        population = newPopulation;
    }

    for (Chromosome c : population)
        if (fitness(c) < fitness(best))
            best = c;

    return best;
}

// 8. Display result
void display(Chromosome best)
{
    cout << "--- Employee Task Allocation ---\n";

    for (int i = 0; i < N; i++)
    {
        cout << "Employee " << i+1
             << " -> Task " << best[i]+1
             << " | Score: "
             << compatibility[i][best[i]]
             << endl;
    }

    cout << "\nBest Productivity Score: "
         << -fitness(best) << endl;
}

// 9. Main function
int main()
{
    Chromosome best = geneticAlgorithm();

    display(best);

    return 0;
}


/*
=====================================================================
PROBLEM 24: EMPLOYEE-TASK ASSIGNMENT USING GENETIC ALGORITHM
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- An IT company has 8 employees (Employee 1 to 8) and 8 software
  development tasks (Task 1 to 8).
- Every employee has a different compatibility/productivity score
  for each task (given in an 8 x 8 table).
- We must assign EXACTLY ONE task to each employee (no two
  employees can get the same task) so that the TOTAL PRODUCTIVITY
  SCORE is MAXIMIZED.
- With 8 employees and 8 tasks, there are 8! = 40,320 possible
  assignments. We use a GENETIC ALGORITHM (GA) to evolve a
  population of assignments and find the maximum-productivity match.

WHAT IS A GENETIC ALGORITHM (GA)?
- A Genetic Algorithm is an optimization technique inspired by
  natural evolution ("survival of the fittest").
- It starts with a POPULATION of 50 random assignments and evolves
  them over 100 GENERATIONS to find the best one.

KEY GA TERMS IN THIS PROGRAM (very important for the viva):
1. CHROMOSOME:
   - One candidate assignment, represented as a PERMUTATION of
     numbers 0 to 7 (length 8).
   - Index i = Employee i, and value c[i] = Task assigned to Employee i.
   - Example: c = [0, 1, 2, 3, 4, 5, 6, 7] means Employee 1 gets
     Task 1, Employee 2 gets Task 2, and so on.
   - Because it is a permutation, EVERY task is automatically
     assigned to EXACTLY ONE employee!
2. FITNESS FUNCTION (why is it negative?):
   - Our GA framework (selection & best-tracking) is written to
     MINIMIZE fitness ("fitness(a) < fitness(b)").
   - Since we want to MAXIMIZE total productivity, the fitness
     function returns "-total" (negative of total productivity).
   - Minimizing "-total" is mathematically the exact same as
     MAXIMIZING "total"! (e.g., -740 < -600, so 740 wins).
3. SELECTION (Tournament Selection):
   - Picks 2 random assignments from the population and chooses the
     better one (higher productivity / more negative fitness) to be
     a parent.
4. CROSSOVER (Order Crossover - OX):
   - Combines two parent assignments to make a child assignment.
   - Copies a slice from Parent 1 and fills the remaining unique
     tasks in order from Parent 2, ensuring NO task is assigned
     twice and NO task is missed.
5. MUTATION (Swap Mutation):
   - With a 10% chance, swaps the tasks of two random employees in
     the child. This adds variety and prevents getting stuck in a
     sub-optimal assignment.
6. ELITISM:
   - Copies the single BEST assignment directly into the next
     generation unchanged so the best productivity score never drops.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, iota, shuffle,
  find, swap, mt19937) and lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 8; 8 employees and 8 tasks.
- const int POP = 50; 50 chromosomes in each generation.
- const int GEN = 100; evolve for 100 generations.
- using Chromosome = vector<int>; gives vector<int> a clean name.
- int compatibility[N][N]: an 8 x 8 matrix where compatibility[i][j]
  is the productivity score if Employee i+1 does Task j+1.
  (Notice the diagonal has the highest scores: 90, 95, 90, 95, 90,
   95, 90, 95 -> total = 740!)
- mt19937 rng(42); random number generator with fixed seed 42 for
  reproducible results.

SECTION 2: fitness(Chromosome c)
- Loops i from 0 to N - 1 and sums compatibility[i][c[i]].
- Returns "-total" so that a higher productivity score becomes a
  smaller (more negative) fitness value for minimization.

SECTION 3: initializePopulation()
- Creates POP (50) random valid assignments:
    * iota(c.begin(), c.end(), 0) fills c with 0, 1, 2, 3, 4, 5, 6, 7.
    * shuffle(..., rng) randomly scrambles the task order.
    * Adds each chromosome to population.

SECTION 4: selection()
- Binary Tournament Selection: picks 2 random chromosomes (a and b)
  and returns whichever has the smaller fitness (higher productivity).

SECTION 5: crossover(Chromosome p1, Chromosome p2)
- Implements ORDER CROSSOVER (OX):
    1. Creates child filled with -1 (empty).
    2. Picks two random indices a and b (with a <= b) and copies
       p1[a..b] into child[a..b].
    3. Scans p2 circularly starting from (b + 1) % N. Whenever a
       task from p2 is NOT already in child (checked via find()),
       places it into the next empty slot of child.
- Guarantees every task 0..7 appears exactly once.

SECTION 6: mutation(Chromosome &c)
- With 10% probability (rng() % 100 < 10), picks two random
  employees a and b and swaps their assigned tasks: swap(c[a], c[b]).

SECTION 7: geneticAlgorithm()
1. Calls initializePopulation() and sets best = population[0].
2. Loops for GEN (100) generations:
     a. Updates best if any chromosome has better (smaller) fitness.
     b. Creates newPopulation and adds best first (ELITISM).
     c. Repeats until newPopulation has 50 chromosomes:
          - Select two parents p1 and p2 via selection().
          - Create child via crossover(p1, p2).
          - Apply mutation(child).
          - Add child to newPopulation.
     d. Replaces population with newPopulation.
3. Does one final scan to make sure best is updated, and returns it.

SECTION 8 & 9: display() AND main()
- main() runs geneticAlgorithm() and passes best to display().
- display() prints each "Employee i+1 -> Task best[i]+1 | Score: ..."
  and prints "-fitness(best)" to turn the negative fitness back into
  a positive Best Productivity Score.


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

How the GA solves this 8 x 8 compatibility matrix:
- In the matrix, the highest score for each employee happens to be
  on the main diagonal:
    Employee 1 -> Task 1 (90)    Employee 5 -> Task 5 (90)
    Employee 2 -> Task 2 (95)    Employee 6 -> Task 6 (95)
    Employee 3 -> Task 3 (90)    Employee 7 -> Task 7 (90)
    Employee 4 -> Task 4 (95)    Employee 8 -> Task 8 (95)
- Generation 1: Random assignments have total scores around 530-600.
- Over 100 generations: Tournament selection favors assignments
  that match employees to their high-scoring tasks; Order Crossover
  combines good partial matches; Swap Mutation fixes remaining swaps;
  Elitism keeps the highest score found.
- By the end of 100 generations, the GA converges to the optimal
  assignment with the maximum possible productivity score of 740!

FINAL OUTPUT:
  --- Employee Task Allocation ---
  Employee 1 -> Task 1 | Score: 90
  Employee 2 -> Task 2 | Score: 95
  Employee 3 -> Task 3 | Score: 90
  Employee 4 -> Task 4 | Score: 95
  Employee 5 -> Task 5 | Score: 90
  Employee 6 -> Task 6 | Score: 95
  Employee 7 -> Task 7 | Score: 90
  Employee 8 -> Task 8 | Score: 95

  Best Productivity Score: 740


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have solved the employee-task assignment problem
using a Genetic Algorithm to maximize total productivity. Each
chromosome is a permutation of length 8, where index i represents
the employee and the value c[i] represents their assigned task—this
automatically ensures every task is assigned to exactly one
employee. The fitness function sums the employee-task compatibility
scores and returns the negative total so our minimization-based GA
maximizes productivity. Starting with 50 random assignments, the
algorithm evolves for 100 generations using tournament selection,
Order Crossover to preserve valid permutations, 10% swap mutation,
and elitism. It converges to the optimal assignment with a maximum
productivity score of 740."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(GEN = 100 generations, POP = 50 chromosomes, N = 8 employees/tasks)

TIME COMPLEXITY: O(GEN * POP * N^2)
- In each of the GEN generations, we create POP children. Order
  Crossover uses find() inside a loop of N tasks, taking O(N^2) per
  child, which dominates the O(N) fitness calculation.

SPACE COMPLEXITY: O(POP * N + N^2)
- Storing the population of POP chromosomes takes O(POP * N), and
  the compatibility[N][N] matrix takes O(N^2) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How is a chromosome represented in this program?
A1. As a permutation of integers 0 to 7 (vector<int> of size 8),
    where the index represents the employee and the value at that
    index represents the task assigned to them.

Q2. Why does the fitness function return "-total" (a negative
    number)?
A2. Because the GA's selection and comparison logic minimizes
    fitness (fitness(a) < fitness(b)). Minimizing "-total" is
    equivalent to maximizing "total" productivity. When printing at
    the end, we print "-fitness(best)" to show the positive score.

Q3. How do you guarantee that every task is assigned to exactly one
    employee?
A3. By representing each chromosome as a permutation of 0..7 and
    using permutation-safe operators: Order Crossover (OX) and Swap
    Mutation, which never create duplicate or missing tasks.

Q4. Why did you use Order Crossover instead of single-point
    crossover?
A4. Single-point crossover could assign the same task to two
    employees and leave another task unassigned. Order Crossover
    copies a slice from Parent 1 and fills the rest uniquely from
    Parent 2.

Q5. What is Swap Mutation and why is it needed?
A5. With a 10% chance, it swaps the tasks of two random employees.
    It maintains diversity in the population and helps escape local
    optima.

Q6. What is Elitism?
A6. Copying the single best chromosome directly into the next
    generation without crossover or mutation, ensuring the best
    productivity score never decreases.

Q7. What is the difference between this problem (Problem 24) and
    the delivery route problem (Problem 23)?
A7. Both use permutation chromosomes, Order Crossover, and Swap
    Mutation. The difference is the fitness function: Problem 23
    minimizes Euclidean route distance, while Problem 24 maximizes
    the sum of employee-task compatibility scores.

Q8. What is the time and space complexity of your code?
A8. Time complexity is O(GEN * POP * N^2) and space complexity is
    O(POP * N + N^2).
*/
