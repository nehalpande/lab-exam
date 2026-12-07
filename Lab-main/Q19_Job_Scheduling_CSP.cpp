#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 6;
const int M = 15;

string operations[N] = {
    "Job 1 - Operation 1",
    "Job 1 - Operation 2",
    "Job 2 - Operation 1",
    "Job 2 - Operation 2",
    "Job 3 - Operation 1",
    "Job 3 - Operation 2"
};

// Machine required by each operation
int machine[N] = {0, 1, 0, 2, 1, 2};

// Processing time
int duration[N] = {3, 2, 2, 4, 3, 2};

// Previous operation (-1 means none)
int previous[N] = {-1, 0, -1, 2, -1, 4};

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    int start = value;
    int end = start + duration[index];

    // Check scheduling time limit
    if (end > M)
        return false;

    // Check precedence constraint
    int p = previous[index];

    if (p != -1)
    {
        int previousEnd =
            assignment[p] + duration[p];

        if (start < previousEnd)
            return false;
    }

    // Check machine availability
    for (int i = 0; i < index; i++)
    {
        if (machine[index] == machine[i])
        {
            int oldStart = assignment[i];
            int oldEnd = oldStart + duration[i];

            // Same machine cannot run
            // two operations simultaneously
            if (start < oldEnd &&
                oldStart < end)
                return false;
        }
    }

    return true;
}

// 3. CSP using backtracking
bool solve(int index)
{
    if (index == N)
        return true;

    for (int value = 0; value < M; value++)
    {
        if (isSafe(index, value))
        {
            assignment[index] = value;

            if (solve(index + 1))
                return true;

            // Backtracking
            assignment[index] = -1;
        }
    }

    return false;
}

// 4. Display result
void display()
{
    int makespan = 0;

    cout << "--- Job Scheduling ---\n";

    for (int i = 0; i < N; i++)
    {
        int end = assignment[i] + duration[i];

        cout << operations[i]
             << " | Machine " << machine[i] + 1
             << " | Start: " << assignment[i]
             << " | End: " << end << endl;

        makespan = max(makespan, end);
    }

    cout << "\nTotal Completion Time: "
         << makespan << endl;
}

// 5. Main function
int main()
{
    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid job schedule!\n";

    return 0;
}



/*
=====================================================================
PROBLEM 19: JOB SCHEDULING SYSTEM USING CSP
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A manufacturing company has 3 machines (Machine 1, Machine 2,
  Machine 3) and 3 jobs (Job 1, Job 2, Job 3).
- Each job has 2 operations that must be done in order (Operation 1
  before Operation 2), giving 6 operations in total.
- Every operation needs a specific machine and takes a fixed amount
  of processing time (duration).
- We need to assign a starting time to every operation using a
  CONSTRAINT SATISFACTION PROBLEM (CSP) approach while following
  three rules:
    1. TIME LIMIT : every operation must finish within the allowed
       time window (M = 15).
    2. PRECEDENCE : Operation 2 of a job cannot start until
       Operation 1 of that same job has completely finished.
    3. MACHINE    : two operations cannot use the same machine at
       the same time (no overlap).

WHAT ARE THE 3 PARTS OF THIS CSP? (very important for the viva)
- VARIABLES  : the 6 job operations (Job 1 - Op 1 through Job 3 - Op 2).
- DOMAINS    : possible starting times from 0 to 14 (M = 15).
- CONSTRAINTS:
    * UNARY constraint  : start + duration <= M (fits in time limit).
    * BINARY constraints:
        - Precedence    : start(Op 2) >= end(Op 1) of the same job.
        - Non-overlap   : if two operations use the same machine,
                          their [start, end] time intervals cannot
                          overlap.

WHAT IS MAKESPAN?
- Makespan is the total completion time of the entire schedule—that
  is, the time when the VERY LAST operation finishes.

HOW DO WE CHECK IF TWO OPERATIONS OVERLAP ON THE SAME MACHINE?
- Operation A [start, end] and Operation B [oldStart, oldEnd]
  overlap if:
      start < oldEnd  AND  oldStart < end
- If one finishes at time 3 and the next starts at time 3, then
  3 < 3 is false, so they do NOT overlap—they run back-to-back.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, fill, max, string) and
  lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 6; total number of operations (variables).
- const int M = 15; maximum scheduling time limit (domain 0 to 14).
- string operations[N]: names of the 6 operations.
- int machine[N] = {0, 1, 0, 2, 1, 2}; which machine each operation
  needs (0 = Machine 1, 1 = Machine 2, 2 = Machine 3).
- int duration[N] = {3, 2, 2, 4, 3, 2}; processing time for each
  operation.
- int previous[N] = {-1, 0, -1, 2, -1, 4}; stores the index of the
  operation that must finish BEFORE this one. -1 means it is the
  first operation of its job (no predecessor).
- int assignment[N]: stores the starting time assigned to each
  operation. -1 means "not scheduled yet".

SECTION 2: isSafe(int index, int value)
- Checks if operation "index" can safely start at time "value":
    1. Calculate start = value and end = start + duration[index].
    2. TIME LIMIT CHECK: if end > M, return false.
    3. PRECEDENCE CHECK: look up p = previous[index]. If p != -1,
       calculate previousEnd = assignment[p] + duration[p]. If
       start < previousEnd, return false (too early!).
    4. MACHINE OVERLAP CHECK: loop through all ALREADY-scheduled
       operations (i = 0 to index - 1). If machine[index] ==
       machine[i], check if [start, end] overlaps with
       [oldStart, oldEnd]. If it overlaps, return false.
- If all 3 checks pass, return true.

SECTION 3: solve(int index)
- RECURSIVE backtracking function.
- BASE CASE: If index == N (all 6 operations scheduled), return true.
- Loops value from 0 to M - 1 (tries every starting time from 0 to 14):
    1. If isSafe(index, value) is true:
         - Assign assignment[index] = value.
         - Recursively call solve(index + 1) for the next operation.
         - If that returns true, return true immediately!
         - Otherwise, undo the assignment (assignment[index] = -1).
           This is BACKTRACKING.
- If no starting time works, return false.

SECTION 4: display()
- Loops through all 6 operations and prints the operation name,
  machine number (machine[i] + 1), Start time, and End time.
- Tracks makespan = max(makespan, end) and prints the Total
  Completion Time at the end.

SECTION 5: main()
- Uses fill(assignment, assignment + N, -1) to mark all operations
  as unscheduled.
- Calls solve(0). If true, calls display(); otherwise prints
  "No valid job schedule!".


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

1. Job 1 - Op 1 (Machine 1, dur 3, prev -1):
   - Tries start = 0 -> [0, 3]. Safe! (Machine 1 busy: 0-3)

2. Job 1 - Op 2 (Machine 2, dur 2, prev 0 [ends at 3]):
   - Start 0, 1, 2 fail precedence (< 3).
   - Tries start = 3 -> [3, 5]. Safe! (Machine 2 busy: 3-5)

3. Job 2 - Op 1 (Machine 1, dur 2, prev -1):
   - Start 0, 1, 2 overlap with Machine 1 (0-3).
   - Tries start = 3 -> [3, 5]. Safe! (Machine 1 busy: 0-3, 3-5)

4. Job 2 - Op 2 (Machine 3, dur 4, prev 2 [ends at 5]):
   - Start 0..4 fail precedence (< 5).
   - Tries start = 5 -> [5, 9]. Safe! (Machine 3 busy: 5-9)

5. Job 3 - Op 1 (Machine 2, dur 3, prev -1):
   - Tries start = 0 -> [0, 3]. Machine 2 is busy 3-5, so 0-3 fits
     right BEFORE it without overlapping! Safe!

6. Job 3 - Op 2 (Machine 3, dur 2, prev 4 [ends at 3]):
   - Start 0, 1, 2 fail precedence (< 3).
   - Tries start = 3 -> [3, 5]. Machine 3 is busy 5-9, so 3-5 fits
     right BEFORE it without overlapping! Safe!

7. index == 6 == N -> Returns true! Makespan = max(3,5,5,9,3,5) = 9.

FINAL OUTPUT:
  --- Job Scheduling ---
  Job 1 - Operation 1 | Machine 1 | Start: 0 | End: 3
  Job 1 - Operation 2 | Machine 2 | Start: 3 | End: 5
  Job 2 - Operation 1 | Machine 1 | Start: 3 | End: 5
  Job 2 - Operation 2 | Machine 3 | Start: 5 | End: 9
  Job 3 - Operation 1 | Machine 2 | Start: 0 | End: 3
  Job 3 - Operation 2 | Machine 3 | Start: 3 | End: 5

  Total Completion Time: 9


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have modelled the manufacturing job scheduling
problem as a Constraint Satisfaction Problem using backtracking.
The 6 job operations are the variables, and the possible starting
times from 0 to 14 are the domains. For each operation, the isSafe
function checks three constraints: it must finish within the time
limit M, it must start only after its previous operation in the
same job finishes, and it cannot overlap with any other operation
using the same machine. Backtracking assigns the earliest valid
start time to each operation, even neatly filling earlier idle gaps
on Machine 2 and Machine 3 for Job 3. The program generates a valid
conflict-free schedule with a total completion time (makespan) of 9."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = number of operations = 6, M = number of possible start times = 15)

TIME COMPLEXITY: O(M^N * N) in the worst case
- Each of the N operations can try up to M starting times, and each
  isSafe() check scans up to N already-scheduled operations to
  verify machine availability.

SPACE COMPLEXITY: O(N)
- The assignment[] array and the recursion call stack both take
  O(N) space (proportional to the number of operations).


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What are the variables, domains, and constraints in this CSP?
A1. Variables: the 6 job operations.
    Domains: possible starting times (0 to M - 1).
    Constraints: finish within time limit M, maintain precedence
    order within each job, and no two operations can use the same
    machine simultaneously.

Q2. What is the "previous[]" array used for?
A2. It represents the precedence constraint. previous[index] stores
    the operation that must finish before "index" can start. A
    value of -1 means it is the first operation of its job.

Q3. How does your code check if two operations overlap on the same
    machine?
A3. If machine[index] == machine[i], it checks whether
    start < oldEnd && oldStart < end. If true, the two intervals
    overlap, so the start time is rejected.

Q4. What is "makespan"?
A4. Makespan is the total completion time of the entire schedule—the
    maximum end time across all scheduled operations. In my output,
    the makespan is 9.

Q5. Does this CSP backtracking guarantee the MINIMUM possible
    makespan?
A5. Standard CSP backtracking stops as soon as it finds the FIRST
    valid schedule within time limit M. To guarantee the minimum
    makespan, we would either use an optimization algorithm (like
    Genetic Algorithm in Problem 27) or repeatedly lower M until no
    valid schedule exists.

Q6. Why was Job 3 - Operation 1 able to start at time 0 even though
    Job 1 - Operation 2 was already scheduled on Machine 2?
A6. Because Job 1 - Operation 2 uses Machine 2 from time 3 to 5,
    leaving time 0 to 3 completely free. Job 3 - Operation 1 has
    duration 3, so it fits cleanly into [0, 3] without overlapping.

Q7. Why does isSafe() check "end > M" instead of "start > M"?
A7. Because an operation starting at time 14 with duration 3 would
    finish at time 17, which exceeds the scheduling window M = 15.

Q8. What is the time and space complexity of your code?
A8. Worst-case time complexity is O(M^N * N), and space complexity
    is O(N) for the assignment array and recursion stack.
*/
