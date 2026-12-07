#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 5;

string tasks[N] = {
    "Book Venue",
    "Confirm Speakers",
    "Send Invitations",
    "Install Equipment",
    "Final Preparation"
};

// Directed graph of ordering constraints
vector<int> graph[N] = {
    {3},       // Venue before equipment
    {2},       // Speakers before invitations
    {4},       // Invitations before preparation
    {4},       // Equipment before preparation
    {}
};

// 2. Partial Order Planning
void partialOrderPlanning()
{
    int indegree[N] = {0};

    // Calculate indegree
    for (int i = 0; i < N; i++)
    {
        for (int next : graph[i])
            indegree[next]++;
    }

    queue<int> q;
    vector<int> plan;

    // Independent tasks
    for (int i = 0; i < N; i++)
    {
        if (indegree[i] == 0)
            q.push(i);
    }

    // Topological sorting
    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        plan.push_back(current);

        for (int next : graph[current])
        {
            indegree[next]--;

            if (indegree[next] == 0)
                q.push(next);
        }
    }

    // Check whether valid plan exists
    if (plan.size() != N)
    {
        cout << "No valid plan exists!\n";
        return;
    }

    // 3. Display ordering constraints
    cout << "--- Ordering Constraints ---\n";

    for (int i = 0; i < N; i++)
    {
        for (int next : graph[i])
            cout << tasks[i] << " -> "
                 << tasks[next] << endl;
    }

    // 4. Display execution plan
    cout << "\n--- Valid Execution Plan ---\n";

    for (int i = 0; i < plan.size(); i++)
        cout << i + 1 << ". "
             << tasks[plan[i]] << endl;

    cout << "\nPlanning Successful!\n";
}

// 5. Main function
int main()
{
    partialOrderPlanning();

    return 0;
}



/*
=====================================================================
PROBLEM 12: TECHNICAL SYMPOSIUM USING PARTIAL ORDER PLANNING (POP)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A university is organizing a technical symposium and must complete
  5 tasks: Book Venue, Confirm Speakers, Send Invitations, Install
  Equipment, and Final Preparation.
- Some tasks MUST happen before others:
    * You must Book Venue BEFORE you can Install Equipment.
    * You must Confirm Speakers BEFORE you can Send Invitations.
    * Both Send Invitations and Install Equipment must finish BEFORE
      Final Preparation.
- However, Book Venue and Confirm Speakers are INDEPENDENT—they can
  be done in any order (or even at the same time!).
- We use PARTIAL ORDER PLANNING (POP) to represent these ordering
  constraints and generate a valid execution plan (linearization).

WHAT IS PARTIAL ORDER PLANNING (POP)?
- In Total Order Planning (like Goal Stack Planning in Problems 9,
  10, 11), the planner forces every single action into a strict
  one-by-one line from the start.
- In PARTIAL ORDER PLANNING, we follow the "least commitment"
  principle: we ONLY put an ordering constraint (A -> B) when A
  strictly needs to happen before B. Independent tasks remain
  unordered.
- The ordering constraints form a DAG (Directed Acyclic Graph):
    * Directed = arrows show which task comes first.
    * Acyclic  = no loops/cycles (e.g., A before B and B before A
                 would be impossible).

        Book Venue --------> Install Equipment ----\
                                                    +--> Final Preparation
        Confirm Speakers --> Send Invitations -----/

HOW DO WE GET A FINAL EXECUTION PLAN FROM A PARTIAL ORDER?
- Converting a partial order (DAG) into a valid step-by-step
  sequence is called LINEARIZATION, and we do it using TOPOLOGICAL
  SORTING (specifically Kahn's Algorithm using a queue and indegree).
- INDEGREE of a task = how many tasks MUST be finished before this
  task can start.
    * If indegree == 0, the task has no pending prerequisites, so it
      is ready to run right now!
    * When a task finishes, we reduce the indegree of all tasks that
      depend on it by 1. Whenever a task's indegree hits 0, we add
      it to the queue.
- If there is a cycle (deadlock), some tasks will never reach
  indegree 0, so the plan will have fewer than N tasks, and we know
  no valid plan exists.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, queue, string)
  and lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 5; there are 5 symposium tasks.
- string tasks[N] stores the names for indices 0 to 4:
    0 = Book Venue
    1 = Confirm Speakers
    2 = Send Invitations
    3 = Install Equipment
    4 = Final Preparation
- vector<int> graph[N] is a DIRECTED ADJACENCY LIST storing the
  ordering constraints (A -> B means A must happen before B):
    * graph[0] = {3}  (Book Venue -> Install Equipment)
    * graph[1] = {2}  (Confirm Speakers -> Send Invitations)
    * graph[2] = {4}  (Send Invitations -> Final Preparation)
    * graph[3] = {4}  (Install Equipment -> Final Preparation)
    * graph[4] = {}   (Final Preparation is the last task)

SECTION 2: partialOrderPlanning()
1. CALCULATE INDEGREE:
   - int indegree[N] = {0}; starts every task's prerequisite count
     at 0.
   - Loops through every edge (i -> next) in graph[] and does
     indegree[next]++.
2. FIND INDEPENDENT (READY) TASKS:
   - Any task with indegree[i] == 0 has no prerequisites, so it is
     pushed into queue<int> q.
3. TOPOLOGICAL SORTING (Kahn's Algorithm):
   - While the queue is not empty:
       a. Take the front task (current), remove it, and add it to
          vector<int> plan.
       b. For every task "next" that depends on current:
            - Reduce indegree[next] by 1 (one prerequisite is done).
            - If indegree[next] becomes 0, all its prerequisites are
              done, so push "next" into the queue.
4. CYCLE / VALIDITY CHECK:
   - If plan.size() != N, a cycle (contradiction) prevented all
     tasks from finishing. Print "No valid plan exists!" and return.

SECTION 3: DISPLAY ORDERING CONSTRAINTS
- Loops through graph[] and prints every constraint as
  "Task A -> Task B".

SECTION 4: DISPLAY EXECUTION PLAN
- Prints the numbered list of tasks in the plan vector, followed by
  "Planning Successful!".

SECTION 5: main()
- Calls partialOrderPlanning().


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

Initial indegrees:
  0 Book Venue        = 0
  1 Confirm Speakers  = 0
  2 Send Invitations  = 1 (needs Confirm Speakers)
  3 Install Equipment = 1 (needs Book Venue)
  4 Final Preparation = 2 (needs Send Invitations & Install Equipment)

Initial Queue (indegree == 0): [0 (Book Venue), 1 (Confirm Speakers)]

Step 1: Pop 0 (Book Venue) -> plan = [Book Venue].
        indegree[3] drops from 1 to 0 -> push 3 (Install Equipment).
        Queue: [1, 3]

Step 2: Pop 1 (Confirm Speakers) -> plan = [Book Venue, Confirm Speakers].
        indegree[2] drops from 1 to 0 -> push 2 (Send Invitations).
        Queue: [3, 2]

Step 3: Pop 3 (Install Equipment) -> plan = [..., Install Equipment].
        indegree[4] drops from 2 to 1 (still not 0, so wait).
        Queue: [2]

Step 4: Pop 2 (Send Invitations) -> plan = [..., Send Invitations].
        indegree[4] drops from 1 to 0 -> push 4 (Final Preparation).
        Queue: [4]

Step 5: Pop 4 (Final Preparation) -> plan = [..., Final Preparation].
        Queue is now empty. plan.size() == 5 == N -> Valid!

FINAL OUTPUT:
  --- Ordering Constraints ---
  Book Venue -> Install Equipment
  Confirm Speakers -> Send Invitations
  Send Invitations -> Final Preparation
  Install Equipment -> Final Preparation

  --- Valid Execution Plan ---
  1. Book Venue
  2. Confirm Speakers
  3. Install Equipment
  4. Send Invitations
  5. Final Preparation

  Planning Successful!


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented Partial Order Planning for
organizing a university technical symposium. Instead of forcing all
five tasks into a fixed sequence, I represented only the necessary
ordering constraints as a directed acyclic graph—for example, Book
Venue before Install Equipment, and Confirm Speakers before Send
Invitations, with both finishing before Final Preparation. To
generate a valid execution plan from this partial order, I used
topological sorting with Kahn's algorithm. It calculates the
indegree of each task, starts with independent tasks whose indegree
is zero, and unlocks dependent tasks as their prerequisites finish.
It also checks if plan.size() equals N to detect cycles. The
resulting valid plan is: Book Venue, Confirm Speakers, Install
Equipment, Send Invitations, and Final Preparation."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(V = number of tasks/nodes, E = number of ordering constraints/edges)

TIME COMPLEXITY: O(V + E)
- Calculating indegrees checks every edge once (E), and the queue
  processes each task once (V) and relaxes each outgoing edge once
  (E), giving O(V + E).

SPACE COMPLEXITY: O(V + E)
- The adjacency list graph[] takes O(V + E), while indegree[],
  queue q, and plan vector each take O(V) space.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is Partial Order Planning (POP)?
A1. It is an AI planning approach that only specifies ordering
    constraints between actions when strictly required, leaving
    independent actions unordered until a final execution plan
    (linearization) is generated.

Q2. What is the difference between Goal Stack Planning (Total Order)
    and Partial Order Planning?
A2. Goal Stack Planning commits to a strict linear order of actions
    early on, which can cause backtracking or extra steps when
    subgoals interact. Partial Order Planning follows the "least
    commitment" principle and allows independent tasks to be
    ordered flexibly or even executed in parallel.

Q3. What is the "least commitment" principle?
A3. It means making decisions (such as ordering two tasks) only when
    necessary, rather than guessing an order too early.

Q4. Which algorithm did you use to convert the partial order into
    a valid execution plan?
A4. Topological sorting using Kahn's algorithm (BFS-based using an
    indegree array and a queue).

Q5. What is "indegree" in this program?
A5. Indegree of a task is the number of prerequisite tasks that must
    be completed before it can begin. Tasks with indegree 0 are
    independent and can start immediately.

Q6. Is the execution plan generated by your program the ONLY valid
    plan?
A6. No. Because Book Venue and Confirm Speakers are independent,
    there are multiple valid linearizations (for example, Confirm
    Speakers -> Send Invitations -> Book Venue -> Install Equipment
    -> Final Preparation is also valid).

Q7. How does your program detect if no valid plan exists?
A7. If there is a cycle in the constraints (like A -> B and B -> A),
    those tasks never reach indegree 0 and never enter the queue.
    At the end, plan.size() will be less than N, so the program
    prints "No valid plan exists!".

Q8. What is a DAG? Why must the constraint graph be a DAG?
A8. DAG stands for Directed Acyclic Graph. It must be directed to
    show which task comes first, and acyclic because a cycle creates
    an impossible deadlock where no task can start first.

Q9. Which tasks can be done in parallel in this symposium?
A9. The venue branch (Book Venue -> Install Equipment) and the
    speaker branch (Confirm Speakers -> Send Invitations) are
    completely independent and can be executed in parallel before
    Final Preparation.

Q10. What is the time and space complexity of your code?
A10. Both time and space complexity are O(V + E), where V is the
     number of tasks and E is the number of ordering constraints.
*/
