#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 10;
const int M = 15;
const int POP = 50;
const int GEN = 100;

using Chromosome = vector<int>;

vector<Chromosome> population;

string subjects[N] = {
    "AI", "CN", "DBMS", "OS", "ML",
    "DAA", "DS", "Maths", "SE", "IoT"
};

// Pairs of subjects having common students
vector<pair<int, int>> conflicts = {
    {0,1}, {0,2}, {1,3}, {2,4},
    {3,5}, {4,6}, {5,7}, {6,8},
    {7,9}, {0,9}, {2,5}, {3,8}
};

mt19937 rng(42);

// 2. Fitness function
double fitness(Chromosome c)
{
    int penalty = 0;

    // Penalize simultaneous conflicting exams
    for (auto p : conflicts)
    {
        if (c[p.first] == c[p.second])
            penalty += 100;
    }

    // Encourage balanced daily distribution
    int dayCount[5] = {0};

    for (int slot : c)
        dayCount[slot / 3]++;

    for (int i = 0; i < 5; i++)
        penalty += abs(dayCount[i] - 2);

    return penalty;
}

// 3. Initialize population
void initializePopulation()
{
    for (int i = 0; i < POP; i++)
    {
        Chromosome c(N);

        for (int j = 0; j < N; j++)
            c[j] = rng() % M;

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

// 5. One-point crossover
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

    return child;
}

// 6. Mutation
void mutation(Chromosome &c)
{
    if (rng() % 100 < 10)
    {
        int index = rng() % N;

        c[index] = rng() % M;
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
    cout << "--- Examination Timetable ---\n";

    for (int i = 0; i < N; i++)
    {
        cout << subjects[i]
             << " -> Day " << best[i]/3 + 1
             << ", Slot " << best[i]%3 + 1
             << endl;
    }

    int count = 0;

    for (auto p : conflicts)
    {
        if (best[p.first] == best[p.second])
            count++;
    }

    cout << "\nTotal Conflicts: " << count << endl;
    cout << "Fitness Score: " << fitness(best) << endl;

    if (count == 0)
        cout << "Conflict-free timetable!\n";
    else
        cout << "Conflicts remain in the best solution.\n";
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
PROBLEM 25: EXAMINATION TIMETABLE OPTIMIZATION USING GENETIC
            ALGORITHM
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A university needs to schedule exams for 10 subjects (AI, CN,
  DBMS, OS, ML, DAA, DS, Maths, SE, IoT) across 5 days with 3 time
  slots per day (total 5 x 3 = 15 time slots, numbered 0 to 14).
- Some pairs of subjects share common students (conflicts), so they
  must NOT be scheduled in the exact same time slot.
- Also, we want the exams to be spread out evenly across the 5 days
  (ideally 2 exams per day, since 10 exams / 5 days = 2 per day).
- We use a GENETIC ALGORITHM (GA) to evolve a timetable with ZERO
  conflicts and a balanced daily schedule.

KEY GA TERMS IN THIS PROGRAM (very important for the viva):
1. CHROMOSOME (Timetable):
   - A vector of 10 integers (one for each subject).
   - Each number is a time slot from 0 to 14.
   - Example: c[0] = 4 means Subject 0 (AI) is in Slot 4
     (Day 4/3 + 1 = Day 2, Slot 4%3 + 1 = Slot 2).
   - IMPORTANT DIFFERENCE FROM PROBLEMS 23 & 24:
     Here, two non-conflicting subjects ARE allowed to have the same
     time slot! So a chromosome is NOT a permutation—it is just an
     array of integers from 0 to 14.
2. FITNESS FUNCTION (Penalty-based):
   - Counts two types of penalties (LOWER penalty = BETTER timetable):
       a. HARD CONSTRAINT (Conflict Penalty): +100 for every pair
          of conflicting subjects placed in the same time slot.
       b. SOFT CONSTRAINT (Balance Penalty): +abs(dayCount[i] - 2)
          for each of the 5 days, encouraging 2 exams per day.
   - A perfect timetable has 0 conflicts and 2 exams every day,
     giving a fitness score of 0!
3. SELECTION (Tournament Selection):
   - Picks 2 random timetables from the population and chooses the
     one with the LOWER penalty (better fitness) as a parent.
4. CROSSOVER (One-Point Crossover):
   - Since duplicate time slots are allowed, we don't need Order
     Crossover. We simply pick a random split point: take the first
     part of the timetable from Parent 1 and the second part from
     Parent 2.
5. MUTATION (Random Reset Mutation):
   - With a 10% chance, picks 1 random subject and changes its time
     slot to a new random slot (0 to 14). This adds diversity and
     helps escape local optima.
6. ELITISM:
   - Copies the single BEST timetable directly into the next
     generation unchanged so the best score never gets worse.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, pair, abs, string,
  mt19937) and lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 10; 10 subjects.
- const int M = 15; 15 available time slots (5 days x 3 slots).
- const int POP = 50; 50 timetables per generation.
- const int GEN = 100; evolve for 100 generations.
- using Chromosome = vector<int>; clean name for a timetable.
- string subjects[N]: names of the 10 subjects (indices 0 to 9).
- vector<pair<int, int>> conflicts: 12 pairs of subjects that share
  common students (e.g., {0, 1} means AI and CN conflict).
- mt19937 rng(42); random number generator with fixed seed 42 for
  reproducible results.

SECTION 2: fitness(Chromosome c)
- Starts penalty = 0.
- Loop 1 (Hard constraint): checks every pair in conflicts. If
  c[p.first] == c[p.second], adds 100 to penalty.
- Loop 2 (Soft constraint): creates dayCount[5] = {0}. For each
  subject's slot, does dayCount[slot / 3]++ to count how many exams
  fall on each day. Then adds abs(dayCount[i] - 2) for all 5 days.
- Returns total penalty (0 is the best possible score).

SECTION 3: initializePopulation()
- Creates POP (50) random timetables. For each subject j (0 to 9),
  assigns a random time slot between 0 and 14 (rng() % M).

SECTION 4: selection()
- Binary Tournament Selection: picks 2 random timetables (a and b)
  and returns whichever has the smaller fitness (lower penalty).

SECTION 5: crossover(Chromosome p1, Chromosome p2)
- One-Point Crossover: picks a random cut index "point" (0 to 9).
  Copies p1[0 .. point-1] and p2[point .. 9] into child.

SECTION 6: mutation(Chromosome &c)
- With 10% probability (rng() % 100 < 10), picks a random subject
  index and assigns it a new random time slot (rng() % M).

SECTION 7: geneticAlgorithm()
1. Calls initializePopulation() and sets best = population[0].
2. Loops for GEN (100) generations:
     a. Updates best if any timetable has a lower penalty.
     b. Creates newPopulation and adds best first (ELITISM).
     c. Fills the remaining 49 spots using selection(), crossover(),
        and mutation().
     d. Replaces population with newPopulation.
3. Does one final scan to update best and returns it.

SECTION 8 & 9: display() AND main()
- main() calls geneticAlgorithm() and passes best to display().
- display() prints each subject's Day (best[i] / 3 + 1) and Slot
  (best[i] % 3 + 1), counts remaining conflicts, prints Total
  Conflicts and Fitness Score, and confirms whether the timetable
  is conflict-free.


=====================================================================
PART 3: DRY RUN (how evolution works in this program)
=====================================================================

- Generation 1: Random timetables usually have 1 to 3 exam conflicts
  (penalty = 100 to 300+) and uneven days (e.g., 4 exams on Day 1,
  0 exams on Day 3).
- Early generations: Tournament selection strongly eliminates any
  timetable with a +100 conflict penalty. One-point crossover mixes
  conflict-free halves from two parents.
- Later generations: Once conflicts drop to 0, the GA focuses on
  reducing the smaller balance penalty (abs(dayCount[i] - 2)) using
  crossover and 10% mutation, while elitism keeps the best timetable.
- Final Result: Converges to a conflict-free timetable (Total
  Conflicts: 0) with 2 exams scheduled on each of the 5 days
  (Fitness Score: 0)!


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have optimized a university examination timetable
for 10 subjects across 5 days and 3 slots per day using a Genetic
Algorithm. Each chromosome is a vector of 10 integers from 0 to 14
representing the assigned time slot for each subject. The fitness
function uses a penalty system: it adds a heavy penalty of 100 for
every simultaneous exam conflict (hard constraint) and adds the
deviation from 2 exams per day (soft constraint) to keep the
schedule balanced. Starting with 50 random timetables, the algorithm
evolves for 100 generations using tournament selection, one-point
crossover, 10% random-reset mutation, and elitism. It converges to
a conflict-free, evenly distributed examination timetable."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(GEN = 100 generations, POP = 50 timetables, N = 10 subjects,
 C = 12 conflict pairs)

TIME COMPLEXITY: O(GEN * POP * (N + C))
- In each of the GEN generations, we evaluate fitness in O(N + C)
  and perform one-point crossover in O(N) for POP timetables.

SPACE COMPLEXITY: O(POP * N + C)
- Storing the population of POP timetables (length N) takes
  O(POP * N) memory, and storing the conflicts list takes O(C).


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How is a chromosome represented in this timetable GA?
A1. As a vector of 10 integers (one per subject), where each value
    is a time slot from 0 to 14. Day is calculated as slot / 3 + 1
    and Slot of the day as slot % 3 + 1.

Q2. Why did you use One-Point Crossover here instead of Order
    Crossover (used in Problems 23 and 24)?
A2. Because non-conflicting subjects ARE allowed to share the same
    time slot, so the chromosome does not need to be a permutation.
    One-Point Crossover is simpler, faster (O(N)), and always
    produces a valid chromosome here.

Q3. Why is the conflict penalty 100 while the daily balance penalty
    is only abs(dayCount[i] - 2)?
A3. Avoiding exam conflicts is a HARD constraint (must be 0), while
    balancing exams per day is a SOFT constraint (nice to have).
    Giving conflicts a huge weight (100) forces the GA to eliminate
    all conflicts first before fine-tuning daily balance.

Q4. Why do you subtract 2 in "abs(dayCount[i] - 2)"?
A4. Because there are 10 subjects and 5 days, so the ideal even
    distribution is 10 / 5 = 2 exams per day.

Q5. What is a fitness score of 0 in this program?
A5. It means the timetable is completely optimal: 0 exam conflicts
    and exactly 2 exams scheduled on each of the 5 days.

Q6. What is the difference between solving exam timetabling with
    CSP (Problem 14) vs Genetic Algorithm (Problem 25)?
A6. CSP backtracking strictly satisfies hard constraints and stops
    at the first valid timetable, even if all exams fall on Day 1.
    A Genetic Algorithm handles both hard constraints (conflicts)
    and soft optimization goals (balanced daily distribution)
    efficiently for larger schedules.

Q7. What does mutation do in this code?
A7. With a 10% probability, it picks one random subject and changes
    its time slot to a random value from 0 to 14, introducing
    diversity to escape local minima.

Q8. What is the time and space complexity of your code?
A8. Time complexity is O(GEN * POP * (N + C)) and space complexity
    is O(POP * N + C).
*/
