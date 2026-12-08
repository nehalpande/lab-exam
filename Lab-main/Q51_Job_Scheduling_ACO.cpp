#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N = 10, ants = 20, iterations = 100;
    int time[N] = {8, 4, 6, 3, 9, 5, 7, 2, 6, 4};
    double pher[N][N], bestCost = 1e9;
    vector<int> best;

    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++) pher[i][j] = 1;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            vector<int> path;
            vector<bool> used(N,false);
            int current = rand()%N;
            path.push_back(current);
            used[current] = true;

            while(path.size()<N) {
                double total=0, prob[N]={0};
                for(int j=0;j<N;j++)
                    if(!used[j]) {
                        prob[j] = pher[current][j] / time[j];
                        total += prob[j];
                    }

                double r = (double)rand()/RAND_MAX * total;
                int next=-1;
                for(int j=0;j<N;j++) if(!used[j]) {
                    r -= prob[j];
                    if(r<=0) { next=j; break; }
                }
                if(next==-1)
                    for(int j=0;j<N;j++) if(!used[j]) {next=j;break;}

                path.push_back(next);
                used[next]=true;
                current=next;
            }

            // Simplified objective: total processing time
            double cost=0;
            for(int j:path) cost += time[j];

            if(cost<bestCost) bestCost=cost, best=path;
            for(int i=0;i<N;i++)
                for(int j=0;j<N;j++) pher[i][j]*=0.8;

            for(int i=0;i<N-1;i++)
                pher[path[i]][path[i+1]] += 1.0/cost;
        }
    }

    cout<<"Best Job Sequence: ";
    for(int j:best) cout<<"J"<<j+1<<" ";
    cout<<"\nTotal Processing Time: "<<bestCost;
}


/*
=====================================================================
PROBLEM 51: MANUFACTURING JOB SCHEDULING USING ANT COLONY
            OPTIMIZATION (ACO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A manufacturing company has N = 10 production jobs (J1 to J10),
  each with its own processing time:
      time[] = {8, 4, 6, 3, 9, 5, 7, 2, 6, 4}
- We want to find an efficient sequence (order) in which to execute
  all 10 jobs using ANT COLONY OPTIMIZATION (ACO).

HOW DOES ACO BUILD A JOB SEQUENCE?
1. JOBS AS GRAPH NODES:
   - Each job (0 to 9) is treated as a node in a graph.
   - An edge from Job i to Job j means "run Job j immediately after
     Job i".
   - The pheromone matrix pher[10][10] stores how desirable it is to
     schedule Job j right after Job i (all initialized to 1.0).
2. ANT SEQUENCE CONSTRUCTION (Heuristic + Pheromone):
   - In every iteration, 20 ants each pick a random starting job and
     build a complete sequence of all 10 jobs.
   - From the current job, the probability weight of picking an
     unscheduled job j next is:
         prob[j] = pher[current][j] / time[j]
     * pher[current][j] = learned pheromone trail (alpha = 1).
     * 1 / time[j]      = heuristic visibility (beta = 1). Jobs with
                          SHORTER processing times get a higher
                          weight (Shortest Processing Time heuristic).
   - The ant uses ROULETTE WHEEL SELECTION to pick the next job.
3. PHEROMONE EVAPORATION & DEPOSITION:
   - Evaporation: multiplies all pheromones by 0.8 (meaning rho = 0.2,
     or 20% evaporation) so older trails gradually fade.
   - Deposition: adds (1.0 / cost) to pher[path[i]][path[i+1]] along
     the directed job sequence.
   - (Note for viva awareness: this code uses a simplified objective
     that sums time[j] across all 10 jobs, which always totals 54.
     In a full multi-machine or flow-shop scheduler, the sequence
     order directly changes waiting time / makespan.)


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, vector, rand, RAND_MAX)
  and skips writing std::.

SECTION 1: PROBLEM DATA & INITIALIZATION
- const int N = 10, ants = 20, iterations = 100;
  10 jobs, 20 ants per iteration, 100 iterations.
- int time[N] = {8, 4, 6, 3, 9, 5, 7, 2, 6, 4}; processing time for
  each job J1 to J10.
- double pher[N][N]; pheromone matrix, initialized to 1 for all
  job-to-job transitions.
- double bestCost = 1e9; and vector<int> best; track the best job
  sequence and minimum cost found.

SECTION 2: MAIN ACO LOOP (100 ITERATIONS x 20 ANTS)
- For each iteration (it = 0..99) and each ant (a = 0..19):
    1. RANDOM START: picks a random first job "current = rand() % N",
       adds it to path, and marks used[current] = true.
    2. BUILD SEQUENCE (while path.size() < N):
       - For every unused job j, computes
         prob[j] = pher[current][j] / time[j] and adds to total.
       - Generates random r = (double)rand() / RAND_MAX * total and
         subtracts prob[j] until r <= 0 (Roulette Wheel Selection).
       - Fallback loop: if floating-point rounding leaves next == -1,
         picks the first unused job.
       - Adds next to path, marks used[next] = true, and moves
         current = next.
    3. EVALUATE COST & UPDATE BEST:
       - Sums time[j] for all jobs in path into cost.
       - If cost < bestCost, updates bestCost and best = path.
    4. PHEROMONE EVAPORATION & DEPOSITION:
       - Evaporates all pheromones: pher[i][j] *= 0.8 (20% decay).
       - Deposits 1.0 / cost on each directed transition
         pher[path[i]][path[i+1]] for i = 0 to N - 2.

SECTION 3: DISPLAY OUTPUT
- Prints "Best Job Sequence:" with each job labeled as J1..J10
  ("J" << j + 1), followed by "Total Processing Time:" and bestCost.


=====================================================================
PART 3: DRY RUN (what the program computes, so you can explain it)
=====================================================================

1. Job processing times:
   J1=8, J2=4, J3=6, J4=3, J5=9, J6=5, J7=7, J8=2, J9=6, J10=4.
2. Suppose Ant 1 starts at J8 (time 2):
   - Next unscheduled jobs with small times—like J4 (time 3 ->
     heuristic 1/3 = 0.333) and J2/J10 (time 4 -> 0.25)—get higher
     probabilities than J5 (time 9 -> 0.111).
   - Ant 1 completes a valid 10-job permutation, e.g.:
     J8 -> J4 -> J2 -> J10 -> J6 -> J3 -> J9 -> J7 -> J1 -> J5.
3. Simplified objective calculation:
   cost = 8 + 4 + 6 + 3 + 9 + 5 + 7 + 2 + 6 + 4 = 54.
4. Pheromone evaporates by 20% (* 0.8) and deposits 1.0 / 54
   (~0.0185) along the ant's job transitions.
5. After 100 iterations, it prints the recorded best sequence and
   Total Processing Time: 54.

EXAMPLE OUTPUT:
  Best Job Sequence: J8 J4 J2 J10 J6 J3 J9 J7 J1 J5
  Total Processing Time: 54


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented an Ant Colony Optimization
system to schedule 10 manufacturing jobs. Each job is represented
as a graph node with its processing time, and the 10 by 10
pheromone matrix stores the desirability of running one job right
after another, initialized to 1. Over 100 iterations, 20 ants each
start at a random job and construct a complete 10-job sequence
using roulette wheel selection, where transition probability equals
pheromone divided by processing time—favoring shorter jobs. After
each ant builds a sequence, pheromones evaporate by 20% and 1
divided by total cost is deposited along the directed job
transitions. Finally, the program outputs the best job sequence
and total processing time."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(ITER = 100 iterations, ANTS = 20 ants, N = 10 jobs)

TIME COMPLEXITY: O(ITER * ANTS * N^2)
- In each iteration, each ant builds a sequence of N jobs by
  scanning N jobs per step (O(N^2)), and evaporates the N x N
  pheromone matrix (O(N^2)), giving O(N^2) per ant.

SPACE COMPLEXITY: O(N^2)
- Storing the N x N pheromone matrix pher[N][N] takes O(N^2)
  memory, while path, used, and best vectors take O(N).


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How are jobs and their order represented in this ACO program?
A1. Each job (0 to 9) is a graph node, and a complete schedule is
    a permutation vector "path" of all 10 jobs. The pheromone
    matrix pher[i][j] represents how good it is to run Job j
    immediately after Job i.

Q2. Explain the heuristic "pher[current][j] / time[j]".
A2. Dividing by time[j] is equivalent to multiplying by the
    inverse processing time (1 / time[j]). It biases ants toward
    picking shorter jobs first (Shortest Processing Time heuristic)
    while also learning from pheromone trails.

Q3. Why is pheromone deposited ONLY on pher[path[i]][path[i+1]]
    and NOT on pher[path[i+1]][path[i]]?
A3. Because job scheduling order is DIRECTED—running Job A before
    Job B is different from running Job B before Job A, unlike an
    undirected two-way road.

Q4. Why does the Total Processing Time always equal 54 regardless
    of the job sequence?
A4. Because this code uses a simplified objective that sums the
    processing times of all 10 jobs (which is constant = 54). In
    a real multi-machine or flow-shop scheduling problem, we would
    compute the makespan or total waiting/completion time, which
    changes significantly depending on the job order.

Q5. What is the evaporation rate in this code?
A5. Multiplying by 0.8 means 80% of the pheromone remains and 20%
    evaporates (rho = 0.2).

Q6. Why is "rand()" not seeded with "srand(time(0))" here?
A6. Without srand(time(0)), rand() uses the default seed (1), so
    the program produces the exact same reproducible sequence on
    every run. Adding srand(time(0)) would explore different random
    sequences each time.

Q7. What is the time and space complexity of your code?
A7. Time complexity is O(ITER * ANTS * N^2) and space complexity
    is O(N^2).
*/
