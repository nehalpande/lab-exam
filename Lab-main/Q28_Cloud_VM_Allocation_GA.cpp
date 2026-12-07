#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 20;
const int M = 10;
const int POP = 50;
const int GEN = 200;

using Chromosome = vector<int>;

vector<Chromosome> population;

int cpu[N];
int memory[N];

int cpuCapacity[M] = {
    100, 100, 100, 100, 100,
    100, 100, 100, 100, 100
};

int memCapacity[M] = {
    64, 64, 64, 64, 64,
    64, 64, 64, 64, 64
};

Chromosome initial;

mt19937 rng(42);

// 2. Fitness function
double fitness(Chromosome c)
{
    int cpuUsed[M] = {0};
    int memUsed[M] = {0};

    double cpuUtil[M];
    double memUtil[M];

    double avgCPU = 0;
    double avgMem = 0;
    double penalty = 0;

    for (int i = 0; i < N; i++)
    {
        int vm = c[i];

        cpuUsed[vm] += cpu[i];
        memUsed[vm] += memory[i];
    }

    for (int v = 0; v < M; v++)
    {
        cpuUtil[v] = (double)cpuUsed[v] /
                     cpuCapacity[v];

        memUtil[v] = (double)memUsed[v] /
                     memCapacity[v];

        avgCPU += cpuUtil[v];
        avgMem += memUtil[v];

        // Penalize overloaded VMs
        if (cpuUtil[v] > 1)
            penalty += 1000 * (cpuUtil[v] - 1);

        if (memUtil[v] > 1)
            penalty += 1000 * (memUtil[v] - 1);
    }

    avgCPU /= M;
    avgMem /= M;

    double imbalance = 0;
    double wastage = 0;

    for (int v = 0; v < M; v++)
    {
        imbalance += pow(cpuUtil[v]-avgCPU, 2);
        imbalance += pow(memUtil[v]-avgMem, 2);

        // CPU-memory utilization mismatch
        wastage += abs(cpuUtil[v]-memUtil[v]);
    }

    return imbalance + wastage + penalty;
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

    initial = population[0];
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
    if (rng() % 100 < 20)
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
void display(Chromosome c)
{
    int cpuUsed[M] = {0};
    int memUsed[M] = {0};

    for (int i = 0; i < N; i++)
    {
        cpuUsed[c[i]] += cpu[i];
        memUsed[c[i]] += memory[i];
    }

    bool valid = true;

    for (int v = 0; v < M; v++)
    {
        cout << "VM " << v+1 << " | Tasks: ";

        for (int i = 0; i < N; i++)
        {
            if (c[i] == v)
                cout << "T" << i+1 << " ";
        }

        cout << "\nCPU: "
             << cpuUsed[v]*100.0/cpuCapacity[v]
             << "%";

        cout << " | Memory: "
             << memUsed[v]*100.0/memCapacity[v]
             << "%\n";

        if (cpuUsed[v] > cpuCapacity[v] ||
            memUsed[v] > memCapacity[v])
            valid = false;
    }

    cout << "Fitness Score: " << fitness(c) << endl;

    if (valid)
        cout << "No overloaded VM.\n";
    else
        cout << "Overloaded VMs exist.\n";
}

// 9. Main function
int main()
{
    // Generate sample task requirements
    for (int i = 0; i < N; i++)
    {
        cpu[i] = 10 + i % 16;
        memory[i] = 4 + i % 9;
    }

    Chromosome best = geneticAlgorithm();

    cout << "--- Before Optimization ---\n";
    display(initial);

    cout << "\n--- After Optimization ---\n";
    display(best);

    return 0;
}


/*
=====================================================================
PROBLEM 28: CLOUD VIRTUAL MACHINE TASK ALLOCATION USING GENETIC
            ALGORITHM
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A cloud service provider has 10 Virtual Machines (VM 1 to VM 10)
  and 20 incoming computational tasks (T1 to T20).
- Each task needs a specific amount of CPU and Memory (RAM).
- Each VM has a fixed capacity: 100 units of CPU and 64 GB of Memory.
- The goal is to assign every task to one of the 10 VMs so that:
    1. NO VM is overloaded (CPU <= 100% and Memory <= 100%).
    2. Load is BALANCED evenly across all 10 VMs (no VM is
       overworked while another sits idle).
    3. Resource WASTAGE is minimized (on each VM, CPU % and Memory %
       should be close to each other, so a VM doesn't run out of
       CPU while wasting lots of unused Memory).
- We use a GENETIC ALGORITHM (GA) to optimize this allocation and
  compare resource utilization BEFORE and AFTER optimization.

KEY GA TERMS IN THIS PROGRAM (very important for the viva):
1. CHROMOSOME:
   - A vector of 20 integers (one for each task T1 to T20).
   - Each number is a VM index from 0 to 9.
   - Example: c[0] = 3 means Task 1 is assigned to VM 4.
2. FITNESS FUNCTION (3 parts — LOWER value = BETTER allocation):
   - First, for each VM, we calculate its CPU utilization
     (cpuUsed / cpuCapacity) and Memory utilization
     (memUsed / memCapacity) as fractions (e.g., 0.50 = 50%).
   - Then we add 3 scores:
       a. PENALTY (Hard constraint): if CPU or Memory > 1 (100%),
          add 1000 * excess. This strongly eliminates overloaded VMs.
       b. IMBALANCE (Variance): sum of (cpuUtil - avgCPU)^2 +
          (memUtil - avgMem)^2 across all VMs. Smaller means all VMs
          carry a very similar load.
       c. WASTAGE (CPU-Memory mismatch): sum of
          abs(cpuUtil - memUtil) across all VMs. Smaller means CPU
          and Memory are used in balanced proportions on each VM.
3. SELECTION (Tournament Selection):
   - Picks 2 random allocations from the population and selects the
     one with the LOWER fitness score as a parent.
4. CROSSOVER (One-Point Crossover):
   - Picks a random cut point in the 20-task vector. Takes task
     assignments before the cut from Parent 1 and after the cut
     from Parent 2.
5. MUTATION (Random Reset Mutation):
   - With a 20% chance, picks 1 random task and moves it to a
     random VM (0 to 9) to maintain diversity and escape local
     minima.
6. ELITISM:
   - Copies the single BEST allocation directly into the next
     generation unchanged so our best fitness score never worsens.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, pow, abs, mt19937)
  and lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 20; 20 computational tasks.
- const int M = 10; 10 virtual machines.
- const int POP = 50; 50 allocations per generation.
- const int GEN = 200; evolve for 200 generations.
- using Chromosome = vector<int>; clean name for a task allocation.
- int cpu[N], memory[N]; CPU and memory requirements of each task
  (generated in main()).
- int cpuCapacity[M] = {100, ...}; and memCapacity[M] = {64, ...};
  capacity of each of the 10 VMs.
- Chromosome initial; saves the very first random allocation so we
  can compare "Before Optimization" vs "After Optimization".
- mt19937 rng(42); random number generator with fixed seed 42 for
  reproducible results.

SECTION 2: fitness(Chromosome c)
- Creates cpuUsed[M] and memUsed[M] (all 0) to sum the CPU and
  Memory used by tasks on each VM.
- Loop 1 (Tasks 0 to 19): adds cpu[i] and memory[i] to the assigned
  VM (vm = c[i]).
- Loop 2 (VMs 0 to 9):
    * Calculates cpuUtil[v] and memUtil[v] as ratios (0.0 to 1.0+).
    * Adds them to avgCPU and avgMem.
    * If cpuUtil[v] > 1 or memUtil[v] > 1, adds 1000 * excess to
      penalty.
- Divides avgCPU and avgMem by M to get the average utilization.
- Loop 3 (VMs 0 to 9):
    * Adds squared difference from average to imbalance.
    * Adds abs(cpuUtil[v] - memUtil[v]) to wastage.
- Returns imbalance + wastage + penalty.

SECTION 3: initializePopulation()
- Creates POP (50) random allocations by assigning each task a
  random VM from 0 to 9 (rng() % M).
- Saves population[0] into "initial" for the before/after comparison.

SECTION 4: selection()
- Binary Tournament Selection: picks 2 random chromosomes (a and b)
  and returns whichever has the smaller fitness score.

SECTION 5: crossover(Chromosome p1, Chromosome p2)
- One-Point Crossover: picks a random split index "point" (0 to 19)
  and combines p1[0 .. point-1] with p2[point .. 19].

SECTION 6: mutation(Chromosome &c)
- With 20% probability (rng() % 100 < 20), picks a random task
  index and reassigns it to a random VM (rng() % M).

SECTION 7: geneticAlgorithm()
1. Calls initializePopulation() and sets best = population[0].
2. Loops for GEN (200) generations:
     a. Updates best if any chromosome has a lower fitness score.
     b. Creates newPopulation and adds best first (ELITISM).
     c. Fills the remaining 49 spots using selection(), crossover(),
        and mutation().
     d. Replaces population with newPopulation.
3. Does one final scan to update best and returns it.

SECTION 8: display(Chromosome c)
- Computes cpuUsed[] and memUsed[] for each VM.
- For each VM (1 to 10), prints the list of assigned tasks (T1..T20)
  along with its CPU % and Memory %.
- Prints the Fitness Score and checks if any VM exceeded 100%
  ("No overloaded VM." vs "Overloaded VMs exist.").

SECTION 9: main()
- Generates sample task requirements:
    * cpu[i]    = 10 + i % 16  (between 10 and 25 CPU units)
    * memory[i] = 4 + i % 9    (between 4 and 12 GB RAM)
- Runs geneticAlgorithm(), then calls display(initial) under
  "Before Optimization" and display(best) under "After Optimization".


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

- Before Optimization (initial random allocation):
    * Some VMs randomly get 4 or 5 tasks (high CPU/Memory, maybe
      even overloaded!), while other VMs get 0 tasks (0% used).
    * Imbalance, wastage, and Fitness Score are high.
- During 200 generations of GA:
    * Tournament selection quickly removes any allocation with an
      overloaded VM (huge +1000 penalty).
    * Crossover and 20% mutation shift tasks from busy VMs to
      underused VMs until every VM has roughly 2 tasks and similar
      CPU % and Memory %.
- After Optimization (best allocation):
    * Every VM is well below 100% CPU and Memory ("No overloaded VM.").
    * Utilization is balanced across all 10 VMs, and the Fitness
      Score drops dramatically compared to Before Optimization.


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have solved the cloud VM task allocation problem
for 20 tasks and 10 virtual machines using a Genetic Algorithm.
Each chromosome is a vector of 20 integers from 0 to 9 representing
which VM runs each task. The fitness function combines three terms
to minimize: a heavy 1000x penalty for any VM exceeding 100% CPU or
memory, load imbalance measured as the squared variance of CPU and
memory utilization across VMs, and resource wastage measured as the
mismatch between CPU and memory usage on each VM. Starting from 50
random allocations, the GA evolves for 200 generations using
tournament selection, one-point crossover, 20% random-reset
mutation, and elitism. Finally, it displays the initial random
allocation alongside the optimized allocation, showing a clear drop
in fitness score and balanced, overload-free utilization."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(GEN = 200 generations, POP = 50 allocations, N = 20 tasks,
 M = 10 VMs)

TIME COMPLEXITY: O(GEN * POP * (N + M))
- In each of the GEN generations, we compute fitness in O(N + M)
  and perform one-point crossover in O(N) for POP chromosomes.

SPACE COMPLEXITY: O(POP * N + M)
- Storing the population of POP chromosomes (length N) takes
  O(POP * N) memory, and the VM utilization/capacity arrays take
  O(M) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How is a chromosome represented in this cloud task allocation GA?
A1. As a vector of 20 integers (one per task), where each value is
    a VM index from 0 to 9 indicating which VM runs that task.

Q2. What are the three parts of your fitness function?
A2. 1. Penalty: 1000x penalty if any VM exceeds 100% CPU or Memory.
    2. Imbalance: squared difference of each VM's CPU and Memory
       utilization from the average (variance).
    3. Wastage: abs(cpuUtil - memUtil) on each VM to avoid
       exhausting one resource while wasting the other.

Q3. Why do we measure wastage as "abs(cpuUtil[v] - memUtil[v])"?
A3. If a VM is at 95% CPU and only 10% Memory, it cannot accept
    more CPU-heavy tasks, leaving 90% of its Memory stranded and
    wasted. Keeping CPU % and Memory % close together minimizes
    stranded resources.

Q4. Why do we use "pow(cpuUtil[v] - avgCPU, 2)" for load imbalance?
A4. That is the statistical variance formula. Squaring the
    difference from the average penalizes big spikes (like one VM
    at 90% and another at 0%) much more than small differences,
    pushing all VMs toward the same balanced load.

Q5. Why did you save "initial = population[0]" in
    initializePopulation()?
A5. So we can print the resource utilization and fitness score
    BEFORE optimization and compare it directly against the best
    allocation AFTER 200 generations of GA.

Q6. Why did you use One-Point Crossover instead of Order Crossover?
A6. Because multiple tasks can be assigned to the same VM, so the
    chromosome is not a permutation. One-Point Crossover is simple,
    fast (O(N)), and always produces a valid task-to-VM mapping.

Q7. What is Elitism and why is it used here?
A7. Elitism copies the best allocation directly into the next
    generation unchanged, ensuring the best fitness score never
    gets worse.

Q8. What is the time and space complexity of your code?
A8. Time complexity is O(GEN * POP * (N + M)) and space complexity
    is O(POP * N + M).
*/
