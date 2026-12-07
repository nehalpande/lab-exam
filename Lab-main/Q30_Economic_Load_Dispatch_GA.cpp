#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 5;
const int POP = 50;
const int GEN = 200;

const int DEMAND = 400;

using Chromosome = vector<int>;

vector<Chromosome> population;

int minPower[N] = {20, 30, 20, 40, 20};

int maxPower[N] = {100, 120, 90, 150, 110};

// Cost coefficients
double a[N] = {100, 120, 80, 150, 90};

double b[N] = {5, 4, 6, 3, 5};

double c[N] = {
    0.010, 0.015, 0.020, 0.010, 0.012
};

mt19937 rng(42);

// 2. Fitness function
double fitness(Chromosome ch)
{
    double totalCost = 0;
    int totalPower = 0;

    for (int i = 0; i < N; i++)
    {
        int p = ch[i];

        totalCost += a[i] + b[i]*p + c[i]*p*p;

        totalPower += p;
    }

    // Penalty for power mismatch
    double penalty = 1000 *
                     abs(DEMAND-totalPower);

    return totalCost + penalty;
}

// 3. Repair chromosome to satisfy demand
void repair(Chromosome &ch)
{
    int total = accumulate(ch.begin(),
                           ch.end(), 0);

    while (total != DEMAND)
    {
        vector<int> possible;

        for (int i = 0; i < N; i++)
        {
            if (total < DEMAND &&
                ch[i] < maxPower[i])
                possible.push_back(i);

            if (total > DEMAND &&
                ch[i] > minPower[i])
                possible.push_back(i);
        }

        if (possible.empty())
            break;

        int index = possible[rng() %
                             possible.size()];

        if (total < DEMAND)
        {
            ch[index]++;
            total++;
        }
        else
        {
            ch[index]--;
            total--;
        }
    }
}

// 4. Initialize population
void initializePopulation()
{
    for (int i = 0; i < POP; i++)
    {
        Chromosome ch(N);

        for (int j = 0; j < N; j++)
        {
            ch[j] = minPower[j] +
                    rng() % (maxPower[j]
                             - minPower[j]+1);
        }

        repair(ch);

        population.push_back(ch);
    }
}

// 5. Tournament selection
Chromosome selection()
{
    Chromosome p1 = population[rng() % POP];
    Chromosome p2 = population[rng() % POP];

    return fitness(p1) < fitness(p2) ? p1 : p2;
}

// 6. One-point crossover
Chromosome crossover(Chromosome p1,
                     Chromosome p2)
{
    Chromosome child(N);

    int point = rng() % N;

    for (int i = 0; i < N; i++)
    {
        if (i < point)
            child[i] = p1[i];
        else
            child[i] = p2[i];
    }

    repair(child);

    return child;
}

// 7. Mutation
void mutation(Chromosome &ch)
{
    if (rng() % 100 < 20)
    {
        int index = rng() % N;

        ch[index] = minPower[index] +
                    rng() % (maxPower[index]
                             - minPower[index]+1);

        repair(ch);
    }
}

// 8. Genetic Algorithm
Chromosome geneticAlgorithm()
{
    initializePopulation();

    Chromosome best = population[0];

    for (int gen = 0; gen < GEN; gen++)
    {
        for (Chromosome ch : population)
        {
            if (fitness(ch) < fitness(best))
                best = ch;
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

    for (Chromosome ch : population)
        if (fitness(ch) < fitness(best))
            best = ch;

    return best;
}

// 9. Display result
void display(Chromosome best)
{
    int totalPower = 0;

    cout << "--- Economic Load Dispatch ---\n";

    for (int i = 0; i < N; i++)
    {
        cout << "Generator " << i+1
             << " -> " << best[i]
             << " MW" << endl;

        totalPower += best[i];
    }

    cout << fixed << setprecision(2);

    cout << "\nRequired Demand: "
         << DEMAND << " MW\n";

    cout << "Total Power Generated: "
         << totalPower << " MW\n";

    cout << "Best Generation Cost: "
         << fitness(best) << endl;

    if (totalPower == DEMAND)
        cout << "Demand satisfied successfully!\n";
}

// 10. Main function
int main()
{
    int minimum = accumulate(minPower,
                             minPower+N, 0);

    int maximum = accumulate(maxPower,
                             maxPower+N, 0);

    if (DEMAND < minimum || DEMAND > maximum)
    {
        cout << "Demand cannot be satisfied!\n";
        return 0;
    }

    Chromosome best = geneticAlgorithm();

    display(best);

    return 0;
}



/*
=====================================================================
PROBLEM 30: ECONOMIC LOAD DISPATCH USING GENETIC ALGORITHM
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A power generation company operates 5 generators (Generator 1 to 5).
- Together, the 5 generators must produce an EXACT total electricity
  demand of 400 MW (DEMAND = 400).
- Each generator has:
    1. A MINIMUM and MAXIMUM power limit (minPower[i] to maxPower[i]).
    2. A QUADRATIC OPERATING COST function:
           Cost(p) = a[i] + b[i] * p + c[i] * p^2
       (where p is the power output in MW, and a, b, c are cost
       coefficients—some generators are cheaper to run than others).
- The goal is to decide how many MW each generator should produce so
  that total power equals 400 MW and the TOTAL GENERATION COST is
  MINIMIZED.
- This classic power-engineering problem is called ECONOMIC LOAD
  DISPATCH (ELD), solved here using a GENETIC ALGORITHM (GA).

KEY GA TERMS IN THIS PROGRAM (very important for the viva):
1. CHROMOSOME:
   - A vector of 5 integers: [p1, p2, p3, p4, p5], where each number
     is the power output (in MW) of Generator 1 to Generator 5.
   - Example: [70, 90, 50, 120, 70] -> Sum = 400 MW.
2. FITNESS FUNCTION (Cost + Penalty):
   - Computes the quadratic cost a[i] + b[i]*p + c[i]*p^2 for each
     generator and sums them up into totalCost.
   - Adds a heavy penalty: 1000 * abs(DEMAND - totalPower) if the
     sum doesn't match 400 MW.
   - LOWER fitness = CHEAPER generation schedule.
3. REPAIR OPERATOR (special feature in this code!):
   - After random initialization, crossover, or mutation, the sum of
     the 5 generator outputs will almost never equal exactly 400 MW.
   - Instead of relying only on penalties, the repair() function
     automatically adjusts eligible generators up (+1 MW) or down
     (-1 MW) until total power equals EXACTLY 400 MW while staying
     strictly within [minPower, maxPower].
4. SELECTION (Tournament Selection):
   - Picks 2 random schedules from the population and chooses the
     cheaper one (lower fitness) to be a parent.
5. CROSSOVER (One-Point Crossover + Repair):
   - Picks a random cut point (0 to 4), combines the first part of
     Parent 1 with the second part of Parent 2, and calls repair()
     so the child still sums to 400 MW.
6. MUTATION (Random Reset Mutation + Repair):
   - With a 20% chance, picks 1 random generator, sets it to a new
     random output within its [minPower, maxPower] range, and calls
     repair() to rebalance the total back to 400 MW.
7. ELITISM:
   - Copies the single BEST (cheapest) schedule directly into the
     next generation unchanged so the best cost never gets worse.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, accumulate, abs,
  fixed, setprecision, mt19937) and skips writing std::.

SECTION 1: PROBLEM DATA
- const int N = 5; 5 generators.
- const int POP = 50; 50 chromosomes per generation.
- const int GEN = 200; evolve for 200 generations.
- const int DEMAND = 400; required total power in MW.
- int minPower[N] = {20, 30, 20, 40, 20}; (total min = 130 MW).
- int maxPower[N] = {100, 120, 90, 150, 110}; (total max = 570 MW).
- double a[N], b[N], c[N]; quadratic fuel-cost coefficients for each
  generator. (Notice Generator 4 has the lowest b=3 and c=0.010, so
  it is the cheapest per MW!)
- mt19937 rng(42); random number generator with fixed seed 42 for
  reproducible results.

SECTION 2: fitness(Chromosome ch)
- Loops through all 5 generators:
    * Adds a[i] + b[i]*p + c[i]*p*p to totalCost.
    * Adds p to totalPower.
- Calculates penalty = 1000 * abs(DEMAND - totalPower).
- Returns totalCost + penalty.

SECTION 3: repair(Chromosome &ch)
- Uses accumulate(ch.begin(), ch.end(), 0) to get the current total
  power.
- While total != DEMAND:
    1. Builds a list "possible" of generators that can still be
       adjusted without breaking their capacity limits:
         - If total < DEMAND, include generators with ch[i] < maxPower[i].
         - If total > DEMAND, include generators with ch[i] > minPower[i].
    2. Picks one random generator from "possible" and increases it
       by 1 MW (if total < DEMAND) or decreases it by 1 MW (if
       total > DEMAND).
- Stops as soon as total == DEMAND.

SECTION 4: initializePopulation()
- Creates POP (50) random schedules where each generator starts
  between minPower[j] and maxPower[j], then calls repair(ch) so
  every starting chromosome satisfies DEMAND = 400 MW.

SECTION 5: selection()
- Binary Tournament Selection: picks 2 random chromosomes (p1, p2)
  and returns whichever has the lower fitness (lower cost).

SECTION 6: crossover(Chromosome p1, Chromosome p2)
- One-Point Crossover: picks a random split index "point" (0 to 4),
  combines p1[0 .. point-1] with p2[point .. 4], calls repair(child),
  and returns child.

SECTION 7: mutation(Chromosome &ch)
- With 20% probability (rng() % 100 < 20), picks a random generator,
  resets its output to a random value in [minPower, maxPower], and
  calls repair(ch) so the sum stays 400 MW.

SECTION 8: geneticAlgorithm()
1. Calls initializePopulation() and sets best = population[0].
2. Loops for GEN (200) generations:
     a. Updates best if any chromosome has a lower generation cost.
     b. Creates newPopulation and adds best first (ELITISM).
     c. Fills the remaining 49 spots using selection(), crossover(),
        and mutation().
     d. Replaces population with newPopulation.
3. Does one final scan to update best and returns it.

SECTION 9: display(Chromosome best)
- Prints each Generator's optimal output in MW and sums totalPower.
- Uses "fixed << setprecision(2)" to print Required Demand (400 MW),
  Total Power Generated, Best Generation Cost, and confirms
  "Demand satisfied successfully!".

SECTION 10: main()
- First performs a FEASIBILITY CHECK using accumulate():
    * minimum = sum of minPower = 130 MW.
    * maximum = sum of maxPower = 570 MW.
    * If DEMAND < minimum or DEMAND > maximum, prints "Demand
      cannot be satisfied!" and exits immediately.
- Otherwise runs geneticAlgorithm() and calls display(best).


=====================================================================
PART 3: DRY RUN (how optimization works in this program)
=====================================================================

- Feasibility Check: 130 <= 400 <= 570 -> Valid!
- Generation 1: 50 random schedules that each sum to 400 MW (thanks
  to repair()). Expensive generators (like Generator 3 with b=6,
  c=0.020) might be given high loads, causing a higher total cost.
- Over 200 generations of GA:
    * Tournament selection favors schedules that push more load onto
      cheaper generators (especially Generator 4 with b=3, c=0.010,
      and Generator 2 with b=4) and less load onto expensive ones
      (like Generator 3).
    * Crossover and 20% mutation (both followed by repair()) fine-
      tune the exact MW split while keeping total power = 400 MW.
    * Elitism preserves the lowest-cost schedule found.
- Final Output: Prints the optimal MW output for Generators 1 to 5
  (summing to exactly 400 MW), the minimum Best Generation Cost,
  and "Demand satisfied successfully!".


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have solved the Economic Load Dispatch problem
for 5 power generators using a Genetic Algorithm to minimize total
generation cost while meeting a 400 MW demand. Each chromosome is a
vector of 5 integers representing each generator's output in MW.
The fitness function calculates the quadratic operating cost
a + b*p + c*p^2 for each generator plus a 1000x penalty for any
demand mismatch. Because random initialization, crossover, and
mutation can break the 400 MW sum, I implemented a repair function
that adjusts eligible generators by 1 MW until total power equals
400 MW within each generator's min and max limits. Starting with 50
schedules evolved over 200 generations using tournament selection,
one-point crossover, 20% mutation, and elitism, the program finds
the minimum-cost generation schedule."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(GEN = 200 generations, POP = 50 schedules, N = 5 generators,
 R = average number of 1 MW steps in repair(), worst case O(DEMAND))

TIME COMPLEXITY: O(GEN * POP * N * R)
- In each generation, we create POP children. Fitness and one-point
  crossover take O(N), while repair() loops up to R times scanning
  N generators to find eligible ones, taking O(N * R) per child.

SPACE COMPLEXITY: O(POP * N)
- Storing the population and newPopulation of POP chromosomes (each
  of length N) takes O(POP * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is Economic Load Dispatch (ELD)?
A1. It is the problem of deciding how much power each generator in a
    power plant should produce so that total electricity demand is
    met at the lowest possible operating cost, without exceeding any
    generator's capacity limits.

Q2. What is the quadratic cost formula used in your fitness function?
A2. Cost(p) = a[i] + b[i] * p + c[i] * p^2, where p is the power
    output in MW, a[i] is the fixed cost, and b[i], c[i] model the
    linear and quadratic fuel cost as output increases.

Q3. Why do you need a repair() function in addition to the penalty
    in fitness()?
A3. Meeting the exact equality constraint (sum == 400 MW) by pure
    random chance is very hard for a GA. The repair() function
    guarantees every chromosome stays feasible (total == 400 MW and
    within min/max limits), allowing the GA to focus entirely on
    minimizing cost.

Q4. How does repair() ensure generator capacity limits are never
    violated?
A4. When increasing total power, it only picks generators with
    ch[i] < maxPower[i]. When decreasing total power, it only picks
    generators with ch[i] > minPower[i].

Q5. Why does main() check "DEMAND < minimum || DEMAND > maximum"
    before running the Genetic Algorithm?
A5. If the required demand is below the sum of all minPower (130 MW)
    or above the sum of all maxPower (570 MW), no valid schedule is
    mathematically possible, so the program detects it immediately.

Q6. Why did you use One-Point Crossover instead of Order Crossover?
A6. Because generator outputs are independent integer values (not a
    permutation), so One-Point Crossover followed by repair() is
    simple and effective.

Q7. What is Elitism and why is it used here?
A7. Elitism copies the lowest-cost schedule directly into the next
    generation unchanged, ensuring the best generation cost found
    so far is never lost.

Q8. What is the time and space complexity of your code?
A8. Time complexity is O(GEN * POP * N * R) (where R is the number
    of repair steps, bounded by DEMAND) and space complexity is
    O(POP * N).
*/
