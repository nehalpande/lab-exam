#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N=5, S=4, ants=40, iterations=100;

    // 1 means two subjects have common students.
    int conflict[N][N]={
        {0,1,0,0,0},
        {1,0,0,1,0},
        {0,0,0,1,1},
        {0,1,1,0,0},
        {0,0,1,0,0}
    };

    double pher[N][S];
    for(auto &r:pher) fill(r,r+S,1.0);

    vector<int> best;
    int bestConflicts=INT_MAX;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            vector<int> slot(N);
            for(int i=0;i<N;i++) {
                double total=0;
                for(int s=0;s<S;s++) total+=pher[i][s];
                double x=(double)rand()/RAND_MAX*total;
                slot[i]=S-1;
                for(int s=0;s<S;s++) {
                    x-=pher[i][s];
                    if(x<=0) {slot[i]=s;break;}
                }
            }

            int errors=0;
            for(int i=0;i<N;i++)
                for(int j=i+1;j<N;j++)
                    if(conflict[i][j]&&slot[i]==slot[j])
                        errors++;

            if(errors<bestConflicts) {
                bestConflicts=errors;
                best=slot;
            }

            for(auto &r:pher)
                for(double &x:r) x*=0.8;

            for(int i=0;i<N;i++)
                pher[i][slot[i]]+=1.0/(1+errors);
        }
    }

    string subject[N]={"AI","CN","DBMS","OS","ML"};
    cout<<"Optimized Examination Timetable:\n";
    for(int i=0;i<N;i++)
        cout<<subject[i]<<" -> Time Slot "<<best[i]+1<<"\n";

    cout<<"Number of Conflicts: "<<bestConflicts;
}



/*
=====================================================================
PROBLEM 58: UNIVERSITY EXAMINATION TIMETABLE SCHEDULING USING ANT
            COLONY OPTIMIZATION (ACO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A university needs to schedule N = 5 subjects—AI, CN, DBMS, OS,
  and ML—into S = 4 available exam time slots (Slot 1 to Slot 4).
- Some pairs of subjects share common students (marked as 1 in the
  conflict[5][5] matrix), so they CANNOT be scheduled in the same
  time slot:
    * AI   <-> CN
    * CN   <-> OS
    * DBMS <-> OS
    * DBMS <-> ML
- The goal is to assign every subject to a time slot with ZERO
  conflicts (a classic Graph Coloring / Constraint Satisfaction
  Problem).
- We solve this using ANT COLONY OPTIMIZATION (ACO) with 40 ants
  running over 100 iterations.

HOW DOES ACO BUILD AN EXAM TIMETABLE?
1. 2D SUBJECT-SLOT PHEROMONE MATRIX (pher[N][S]):
   - Unlike routing problems (where pher[i][j] links two nodes),
     here pher[i][s] stores how good it is to assign Subject i to
     Time Slot s (all initialized to 1.0).
2. ANT TIMETABLE CONSTRUCTION (Roulette Wheel Selection):
   - For each subject i (0 to 4), an ant sums the pheromone across
     all 4 time slots and uses Roulette Wheel Selection to pick a
     time slot slot[i].
   - Higher pheromone in pher[i][s] gives Slot s a bigger chance of
     being chosen for Subject i.
3. CONFLICT COUNTING (Fitness / Error Evaluation):
   - The ant checks every unique pair of subjects (i, j) where
     j > i. If conflict[i][j] == 1 AND slot[i] == slot[j], it
     counts 1 conflict (errors++).
   - LOWER errors = BETTER timetable (0 errors is ideal!).
4. PHEROMONE EVAPORATION & DEPOSITION:
   - Evaporation: multiplies every pher[i][s] by 0.8 (20% decay) so
     conflicting assignments fade away.
   - Deposition: adds 1.0 / (1 + errors) to pher[i][slot[i]] for
     each subject.
       * If errors == 0 (conflict-free!), it deposits 1.0 / 1 = 1.0
         (the maximum possible reward!).
       * If errors == 3, it deposits only 1.0 / 4 = 0.25.
       * Adding 1 in the denominator prevents division by zero!


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, vector, string, fill, rand,
  RAND_MAX, INT_MAX) and skips writing std::.

SECTION 1: SUBJECTS, CONFLICTS & PHEROMONE INITIALIZATION
- const int N = 5, S = 4, ants = 40, iterations = 100;
  5 subjects, 4 time slots, 40 ants per iteration, 100 iterations.
- int conflict[N][N]: symmetric 5 x 5 binary matrix where 1 means
  the two subjects share students and cannot clash.
- double pher[N][S]; 5 x 4 pheromone matrix initialized to 1.0
  using fill(r, r + S, 1.0).
- vector<int> best; and int bestConflicts = INT_MAX; store the
  best timetable and lowest conflict count found.

SECTION 2: MAIN ACO LOOP (100 ITERATIONS x 40 ANTS)
- For each iteration (it = 0..99) and each ant (a = 0..39):
    1. TIMETABLE CONSTRUCTION:
       - Creates vector<int> slot(N).
       - For each subject i (0..4):
           * Sums pher[i][0..3] into total.
           * Generates random x in [0, total] and uses Roulette
             Wheel Selection to assign slot[i] (defaulting to S - 1
             as a safe fallback).
    2. CONFLICT EVALUATION:
       - Counts "errors" by checking every unique pair (i, j) with
         j = i + 1 .. N - 1: if conflict[i][j] && slot[i] == slot[j],
         increments errors.
       - If errors < bestConflicts, updates bestConflicts and
         best = slot.
    3. PHEROMONE EVAPORATION & DEPOSITION:
       - Evaporates all pheromones: pher[i][s] *= 0.8 (20% decay).
       - Deposits 1.0 / (1 + errors) onto pher[i][slot[i]] for each
         subject i.

SECTION 3: DISPLAY OUTPUT
- Maps indices 0..4 to subject names {"AI", "CN", "DBMS", "OS",
  "ML"}.
- Prints "Optimized Examination Timetable:" showing each subject
  and its 1-based time slot (best[i] + 1), followed by "Number of
  Conflicts:" and bestConflicts.


=====================================================================
PART 3: DRY RUN (verifying a zero-conflict timetable)
=====================================================================

Conflict pairs: (AI, CN), (CN, OS), (DBMS, OS), (DBMS, ML).

Suppose an ant builds this timetable:
  - AI   -> Time Slot 1
  - CN   -> Time Slot 2
  - DBMS -> Time Slot 1
  - OS   -> Time Slot 3
  - ML   -> Time Slot 4

Checking every conflict pair:
  1. AI (Slot 1)   vs CN (Slot 2)   -> Different! (OK)
  2. CN (Slot 2)   vs OS (Slot 3)   -> Different! (OK)
  3. DBMS (Slot 1) vs OS (Slot 3)   -> Different! (OK)
  4. DBMS (Slot 1) vs ML (Slot 4)   -> Different! (OK)

- Total errors = 0!
- Pheromone deposit = 1.0 / (1 + 0) = 1.0 (maximum reward).
- bestConflicts drops to 0 and locks in a conflict-free timetable.

EXAMPLE OUTPUT:
  Optimized Examination Timetable:
  AI -> Time Slot 1
  CN -> Time Slot 2
  DBMS -> Time Slot 1
  OS -> Time Slot 3
  ML -> Time Slot 4
  Number of Conflicts: 0


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented an Ant Colony Optimization
system to schedule 5 university exams across 4 time slots while
avoiding student conflicts. Subject conflicts are stored in a 5 by
5 binary matrix, and pheromones are stored in a 5 by 4 matrix
pher[i][s] representing the desirability of assigning Subject i to
Time Slot s, initialized to 1.0. Over 100 iterations, 40 ants each
construct a candidate timetable using roulette wheel selection
based on pheromone levels, then count the number of conflicting
subject pairs assigned to the same slot. After 20% global
pheromone evaporation, each ant deposits 1 divided by (1 plus
errors) on its chosen subject-slot pairs so conflict-free
timetables receive the highest reinforcement. Finally, the program
outputs a conflict-free examination timetable."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(ITER = 100 iterations, ANTS = 40 ants, N = 5 subjects,
 S = 4 time slots)

TIME COMPLEXITY: O(ITER * ANTS * (N * S + N^2))
- In each iteration, each ant assigns N subjects across S slots
  and evaporates the N x S pheromone matrix in O(N * S), and
  checks all pairs of N subjects for conflicts in O(N^2).

SPACE COMPLEXITY: O(N^2 + N * S)
- Storing the conflict[N][N] matrix takes O(N^2), and storing the
  pher[N][S] matrix takes O(N * S) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. Why is the pheromone matrix sized "pher[N][S]" instead of
    "pher[N][N]"?
A1. Because we are assigning N subjects to S time slots, not
    linking subjects in a sequence. pher[i][s] directly stores how
    good it is to schedule Subject i in Time Slot s.

Q2. Why does the conflict-checking loop start j at "i + 1" instead
    of 0?
A2. Because conflict[i][j] is symmetric (if AI conflicts with CN,
    CN also conflicts with AI). Starting j at i + 1 checks each
    unique pair of subjects ONLY ONCE so conflicts are not
    double-counted.

Q3. Explain the pheromone deposit formula "1.0 / (1 + errors)".
A3. Fewer conflicts produce a larger deposit (reaching the maximum
    of 1.0 when errors == 0), while timetables with many conflicts
    receive a small deposit. Adding 1 in the denominator prevents
    division by zero when errors == 0.

Q4. What classic computer science problem is exam timetabling
    equivalent to?
A4. Graph Coloring! Each subject is a vertex, each conflict is an
    edge, and each time slot is a color—no two connected vertices
    may share the same color.

Q5. What is the role of pheromone evaporation ("x *= 0.8")?
A5. Evaporation reduces old pheromone trails by 20% so conflicting
    subject-slot assignments fade away and the colony converges on
    conflict-free timetables.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(ITER * ANTS * (N * S + N^2)) and space
    complexity is O(N^2 + N * S).
*/
