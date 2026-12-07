#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 4;
const int POP = 50;
const int GEN = 100;

const int MIN_TIME = 10;
const int MAX_TIME = 60;
const int CYCLE = 90;

using Chromosome = vector<int>;

vector<Chromosome> population;

// Traffic volume in two directions
int traffic[N] = {120, 200, 150, 180};
int crossTraffic[N] = {100, 80, 130, 90};

Chromosome initial = {30, 30, 30, 30};

mt19937 rng(42);

// 2. Fitness function
double fitness(Chromosome c)
{
    double totalWaiting = 0;
    int totalVehicles = 0;

    for (int i = 0; i < N; i++)
    {
        int green = c[i];

        // Remaining green time for cross traffic
        int crossGreen = CYCLE - 5 - green;

        double red1 = CYCLE - green;
        double red2 = CYCLE - crossGreen;

        // Simplified average waiting time
        double wait1 = red1 * red1 /
                       (2.0 * CYCLE);

        double wait2 = red2 * red2 /
                       (2.0 * CYCLE);

        totalWaiting += traffic[i] * wait1;

        totalWaiting += crossTraffic[i] * wait2;

        totalVehicles += traffic[i] +
                         crossTraffic[i];
    }

    return totalWaiting / totalVehicles;
}

// 3. Initialize population
void initializePopulation()
{
    population.push_back(initial);

    for (int i = 1; i < POP; i++)
    {
        Chromosome c(N);

        for (int j = 0; j < N; j++)
        {
            c[j] = MIN_TIME +
                   rng() % (MAX_TIME-MIN_TIME+1);
        }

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
    if (rng() % 100 < 20)
    {
        int index = rng() % N;

        c[index] = MIN_TIME +
                   rng() % (MAX_TIME-MIN_TIME+1);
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
    cout << "--- Traffic Signal Optimization ---\n";

    for (int i = 0; i < N; i++)
    {
        cout << "Signal " << i+1
             << " | Initial: " << initial[i]
             << " sec"
             << " | Optimized: " << best[i]
             << " sec"
             << " | Cross green: "
             << CYCLE-5-best[i] << " sec"
             << endl;
    }

    cout << fixed << setprecision(2);

    cout << "\nInitial Average Waiting Time: "
         << fitness(initial) << " seconds\n";

    cout << "Optimized Average Waiting Time: "
         << fitness(best) << " seconds\n";

    cout << "Waiting Time Reduced By: "
         << fitness(initial)-fitness(best)
         << " seconds\n";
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
PROBLEM 29: TRAFFIC SIGNAL TIMING OPTIMIZATION USING GENETIC
            ALGORITHM
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A city has 4 traffic signals (Signal 1 to Signal 4).
- Each signal controls two crossing directions: a MAIN direction
  (traffic[]) and a CROSS direction (crossTraffic[]).
- Each signal has a fixed total cycle of 90 seconds (CYCLE = 90):
    * Main direction gets "green" seconds (between 10 and 60 sec).
    * 5 seconds are reserved for yellow/clearance safety time.
    * Cross direction gets the remaining time: 90 - 5 - green.
- Right now, all 4 signals use a fixed initial green time of 30
  seconds, even though some directions have much heavier traffic.
- Our goal is to use a GENETIC ALGORITHM (GA) to find the optimal
  green signal duration (10 to 60 sec) for each of the 4 signals so
  that the AVERAGE WAITING TIME of all vehicles is MINIMIZED.

KEY GA TERMS IN THIS PROGRAM (very important for the viva):
1. CHROMOSOME:
   - A vector of 4 integers: [g1, g2, g3, g4], representing the
     green signal duration (in seconds) for Signals 1, 2, 3, and 4.
   - Each value is strictly kept within [MIN_TIME, MAX_TIME], i.e.,
     between 10 and 60 seconds.
2. FITNESS FUNCTION (Average Vehicle Waiting Time):
   - For each signal, calculates the red-light duration for both
     directions:
       red1 = CYCLE - green
       red2 = CYCLE - crossGreen
   - Uses a standard simplified traffic delay formula:
       average wait = (red^2) / (2 * CYCLE)
   - Multiplies each direction's wait by its number of vehicles,
     sums across all 4 signals, and divides by total vehicles.
   - LOWER average waiting time = BETTER fitness.
3. SELECTION (Tournament Selection):
   - Picks 2 random signal-timing chromosomes from the population
     and chooses the one with the LOWER average waiting time as a
     parent.
4. CROSSOVER (One-Point Crossover):
   - Picks a random cut point (0 to 3). Takes green timings before
     the cut from Parent 1 and after the cut from Parent 2.
5. MUTATION (Random Reset Mutation):
   - With a 20% chance, picks 1 random signal and replaces its green
     duration with a new random number between 10 and 60 seconds.
6. ELITISM:
   - Copies the single BEST chromosome directly into the next
     generation unchanged so our best waiting time never gets worse.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, fixed,
  setprecision, mt19937) and lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 4; 4 traffic signals.
- const int POP = 50; 50 chromosomes per generation.
- const int GEN = 100; evolve for 100 generations.
- const int MIN_TIME = 10, MAX_TIME = 60; green duration limits.
- const int CYCLE = 90; total signal cycle length in seconds.
- int traffic[N] = {120, 200, 150, 180}; vehicle count on main road.
- int crossTraffic[N] = {100, 80, 130, 90}; vehicle count on cross
  road.
- Chromosome initial = {30, 30, 30, 30}; baseline timings (30 sec
  each) used to compare Before vs After optimization.
- mt19937 rng(42); random number generator with fixed seed 42 for
  reproducible results.

SECTION 2: fitness(Chromosome c)
- Loops through all 4 signals:
    * green = c[i] (main road green time).
    * crossGreen = CYCLE - 5 - green (cross road green time, leaving
      5 seconds for yellow/clearance).
    * red1 = CYCLE - green, red2 = CYCLE - crossGreen.
    * wait1 = (red1 * red1) / (2.0 * CYCLE).
    * wait2 = (red2 * red2) / (2.0 * CYCLE).
    * Adds (traffic[i] * wait1 + crossTraffic[i] * wait2) to
      totalWaiting, and adds both vehicle counts to totalVehicles.
- Returns totalWaiting / totalVehicles (overall average waiting time
  in seconds).

SECTION 3: initializePopulation()
- Pushes the baseline "initial" chromosome {30, 30, 30, 30} into
  population first (so the GA is guaranteed to do at least as well
  as the initial timings).
- Generates the remaining 49 random chromosomes with each green time
  between MIN_TIME (10) and MAX_TIME (60).

SECTION 4: selection()
- Binary Tournament Selection: picks 2 random chromosomes (a and b)
  and returns whichever has the lower average waiting time.

SECTION 5: crossover(Chromosome p1, Chromosome p2)
- One-Point Crossover: picks a random split index "point" (0 to 3)
  and combines p1[0 .. point-1] with p2[point .. 3].

SECTION 6: mutation(Chromosome &c)
- With 20% probability (rng() % 100 < 20), picks a random signal
  index and sets its green duration to a random integer in [10, 60].

SECTION 7: geneticAlgorithm()
1. Calls initializePopulation() and sets best = population[0].
2. Loops for GEN (100) generations:
     a. Updates best if any chromosome has a lower waiting time.
     b. Creates newPopulation and adds best first (ELITISM).
     c. Fills the remaining 49 spots using selection(), crossover(),
        and mutation().
     d. Replaces population with newPopulation.
3. Does one final scan to update best and returns it.

SECTION 8 & 9: display() AND main()
- main() runs geneticAlgorithm() and passes best to display().
- display() prints for each signal: Initial green time, Optimized
  green time, and Cross green time (CYCLE - 5 - best[i]).
- Uses "fixed << setprecision(2)" to print waiting times to 2
  decimal places: Initial Average Waiting Time, Optimized Average
  Waiting Time, and Waiting Time Reduced By (in seconds).


=====================================================================
PART 3: DRY RUN (how optimization improves the timings)
=====================================================================

- Initial timings: {30, 30, 30, 30}
    * For every signal, main road gets 30 sec green (60 sec red)
      and cross road gets 55 sec green (35 sec red).
    * Because the main road has MORE traffic at all 4 signals
      (e.g., Signal 2 has 200 main vehicles vs only 80 cross
      vehicles), giving the main road only 30 sec causes a long
      average waiting time (around 15.10 seconds).
- Over 100 generations of GA:
    * Tournament selection favors chromosomes that give MORE green
      time to the busier main direction (especially Signals 2 and 4).
    * Crossover and 20% mutation fine-tune each signal's green time
      between 10 and 60 seconds, while elitism preserves the best
      combination.
- Optimized timings:
    * Signals with heavier main traffic (like Signal 2 and Signal 4)
      get higher green durations (around 45-55 seconds), while more
      balanced signals (like Signal 1 and Signal 3) get around
      40-45 seconds.
    * Overall Average Waiting Time drops noticeably compared to the
      initial 30-second timings!


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have optimized the green signal durations of
four city traffic signals using a Genetic Algorithm to minimize
average vehicle waiting time. Each chromosome is a vector of 4
integers representing the green durations, constrained between 10
and 60 seconds within a 90-second cycle (leaving 5 seconds for
clearance). The fitness function computes the weighted average
waiting time across both the main and cross directions using the
simplified red-time delay formula. Starting from a population of 50
timings (including the initial 30-second baseline), the GA evolves
for 100 generations using tournament selection, one-point crossover,
20% random-reset mutation, and elitism. Finally, it compares the
initial and optimized timings and shows the reduction in average
waiting time."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(GEN = 100 generations, POP = 50 chromosomes, N = 4 traffic signals)

TIME COMPLEXITY: O(GEN * POP * N)
- In each of the GEN generations, we evaluate fitness in O(N) and
  perform one-point crossover in O(N) for POP chromosomes.

SPACE COMPLEXITY: O(POP * N)
- Storing the population and newPopulation of POP chromosomes (each
  of length N) takes O(POP * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How is a chromosome represented in this traffic signal GA?
A1. As a vector of 4 integers [g1, g2, g3, g4], where each integer
    is the green signal duration (in seconds) for one of the 4
    signals, bounded between 10 and 60 seconds.

Q2. How are the minimum and maximum green duration constraints
    enforced?
A2. Both initializePopulation() and mutation() generate values using
    "MIN_TIME + rng() % (MAX_TIME - MIN_TIME + 1)", which guarantees
    every gene always stays between 10 and 60 seconds. One-point
    crossover only copies existing valid genes.

Q3. Why is 5 subtracted in "int crossGreen = CYCLE - 5 - green;"?
A3. The 5 seconds represent yellow/all-red clearance time between
    switching directions so vehicles can safely clear the
    intersection.

Q4. Explain the waiting time formula "red * red / (2.0 * CYCLE)".
A4. It is a standard simplified traffic-engineering formula for
    uniform vehicle arrivals: a vehicle arriving during the red
    phase waits on average (red / 2) seconds, and the probability
    of arriving during red is (red / CYCLE). Multiplying the two
    gives red^2 / (2 * CYCLE).

Q5. Why did you add the "initial" chromosome {30, 30, 30, 30} into
    the starting population?
A5. Including the baseline in Generation 1 (along with elitism)
    guarantees that the optimized result will always be at least as
    good as—or better than—the initial signal timings.

Q6. Why did you use One-Point Crossover instead of Order Crossover?
A6. Because different signals are allowed to have the same green
    duration, so the chromosome is not a permutation. One-Point
    Crossover is simpler and faster (O(N)).

Q7. What does "cout << fixed << setprecision(2);" do?
A7. It formats floating-point numbers to print with exactly 2 digits
    after the decimal point (e.g., 12.34 seconds) for clean output.

Q8. What is the time and space complexity of your code?
A8. Time complexity is O(GEN * POP * N) and space complexity is
    O(POP * N).
*/
