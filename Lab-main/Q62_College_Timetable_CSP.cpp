#include <bits/stdc++.h>
using namespace std;

const int N=5, S=4, R=3;

string course[N]={"AI","CN","DBMS","OS","ML"};
int faculty[N]={0,1,0,2,1};
int group[N]={0,0,1,1,2};

int slot[N],room[N];
bool assigned[N]={};

bool isSafe(int c,int s,int r) {
    for(int i=0;i<N;i++) {
        if(assigned[i] && slot[i]==s) {
            if(faculty[i]==faculty[c]) return false;
            if(group[i]==group[c]) return false;
            if(room[i]==r) return false;
        }
    }
    return true;
}

// Select unassigned course using MRV
int selectMRV() {
    int best=-1,minOptions=INT_MAX;

    for(int i=0;i<N;i++) {
        if(assigned[i]) continue;

        int count=0;
        for(int s=0;s<S;s++)
            for(int r=0;r<R;r++)
                if(isSafe(i,s,r)) count++;

        if(count<minOptions) {
            minOptions=count;
            best=i;
        }
    }
    return best;
}

bool solve(int count) {
    if(count==N) return true;

    int c=selectMRV();
    if(c==-1) return false;

    for(int s=0;s<S;s++) {
        for(int r=0;r<R;r++) {
            if(isSafe(c,s,r)) {
                slot[c]=s;
                room[c]=r;
                assigned[c]=true;

                if(solve(count+1)) return true;

                assigned[c]=false;
            }
        }
    }
    return false;
}

int main() {
    if(solve(0)) {
        cout<<"CSP Timetable Solution:\n";

        for(int i=0;i<N;i++) {
            cout<<course[i]
                <<" -> Slot "<<slot[i]+1
                <<", Classroom "<<room[i]+1<<"\n";
        }
    }
    else {
        cout<<"No valid timetable exists";
    }
}


/*
=====================================================================
PROBLEM 62: COLLEGE TIMETABLE GENERATION USING CONSTRAINT
            SATISFACTION PROBLEM (CSP) WITH MRV HEURISTIC
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- This is the same college timetable problem as Problem 61:
  schedule N = 5 courses (AI, CN, DBMS, OS, ML) across S = 4 time
  slots and R = 3 classrooms without any faculty, student group,
  or classroom clashes.
- However, instead of naive backtracking that blindly picks courses
  in fixed order 0 -> 1 -> 2 -> 3 -> 4, this program uses a true
  CSP (Constraint Satisfaction Problem) solver enhanced with the
  MRV (MINIMUM REMAINING VALUES) HEURISTIC!

WHAT IS THE MRV HEURISTIC? (very important for the viva)
- MRV stands for MINIMUM REMAINING VALUES (also called the
  "most constrained variable" or "fail-first" heuristic).
- At every step, instead of picking the next course in array order,
  the solver counts how many valid (slot, room) pairs are still
  legal for each unassigned course—and picks the course with the
  FEWEST legal options remaining!
- WHY DOES MRV MAKE CSP FASTER?
  * If a course has very few valid options left (or 0 options),
    scheduling it FIRST immediately detects dead ends and prunes
    huge parts of the search tree early, instead of wasting time
    assigning easy courses first.

THREE COMPONENTS OF THIS CSP:
1. VARIABLES   : The 5 courses (AI, CN, DBMS, OS, ML).
2. DOMAIN      : All 12 possible (time slot, classroom) pairs
                 (4 slots x 3 classrooms).
3. CONSTRAINTS : For any two courses in the same time slot:
                 * Different faculty
                 * Different student group
                 * Different classroom


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, string, INT_MAX) and skips
  writing std::.

SECTION 1: PROBLEM DATA & STATE ARRAYS
- const int N = 5, S = 4, R = 3;
  5 courses, 4 time slots, 3 classrooms.
- string course[N] = {"AI", "CN", "DBMS", "OS", "ML"};
- int faculty[N] = {0, 1, 0, 2, 1}; (Faculty A=0, B=1, C=2).
- int group[N] = {0, 0, 1, 1, 2}; (Group 1=0, 2=1, 3=2).
- int slot[N], room[N]; store the assigned time slot and classroom.
- bool assigned[N] = {}; tracks which courses are currently
  assigned (needed because MRV assigns courses out of order!).

SECTION 2: isSafe(int c, int s, int r) — CONSTRAINT CHECKER
- Loops over ALL courses i = 0 to N - 1 (not just i < c, because
  MRV can assign courses in any order!).
- If course i is already assigned (assigned[i]) AND is in the same
  time slot (slot[i] == s):
    * Returns false if faculty[i] == faculty[c],
      group[i] == group[c], or room[i] == r.
- Returns true if no clashes exist.

SECTION 3: selectMRV() — MINIMUM REMAINING VALUES HEURISTIC
- Sets best = -1 and minOptions = INT_MAX.
- Loops over every unassigned course i:
    * Counts how many (s, r) pairs pass isSafe(i, s, r).
    * If count < minOptions, updates minOptions = count and
      best = i.
- Returns the index "best" of the most constrained unassigned
  course.

SECTION 4: solve(int count) — CSP BACKTRACKING WITH MRV
- Base case: if count == N (all 5 courses assigned), returns true.
- Calls c = selectMRV() to pick the hardest unassigned course next.
- Tries every (slot s, room r) pair:
    * If isSafe(c, s, r) is true:
        - Assigns slot[c] = s, room[c] = r, and sets
          assigned[c] = true.
        - Recursively calls solve(count + 1); if true, returns true.
        - Backtracks by resetting assigned[c] = false!
- If no (s, r) pair works, returns false.

SECTION 5: main() — RUN & DISPLAY OUTPUT
- Calls solve(0). If true, prints "CSP Timetable Solution:" with
  1-based slot and classroom numbers; otherwise prints "No valid
  timetable exists".


=====================================================================
PART 3: DRY RUN (tracing MRV decisions step by step)
=====================================================================

1. count = 0: All 5 courses have 12 legal (slot, room) options.
   - selectMRV() picks AI (0) -> assigns Slot 1, Classroom 1.

2. count = 1: Remaining legal options:
   - CN (9 options, blocked in Slot 1 by Group 1)
   - DBMS (9 options, blocked in Slot 1 by Faculty A)
   - OS (11 options), ML (11 options)
   - selectMRV() picks CN (1, minOptions = 9) -> assigns Slot 2,
     Classroom 1.

3. count = 2: Remaining legal options:
   - DBMS (8 options), ML (8 options), OS (10 options)
   - selectMRV() picks DBMS (2, minOptions = 8) -> assigns Slot 2,
     Classroom 2.

4. count = 3: Remaining legal options:
   - OS (8 options), ML (8 options)
   - selectMRV() picks OS (3) -> assigns Slot 1, Classroom 2.

5. count = 4: Only ML (4) remains -> assigns Slot 1, Classroom 3.

6. count = 5 == N -> returns true!

EXACT OUTPUT:
  CSP Timetable Solution:
  AI -> Slot 1, Classroom 1
  CN -> Slot 2, Classroom 1
  DBMS -> Slot 2, Classroom 2
  OS -> Slot 1, Classroom 2
  ML -> Slot 1, Classroom 3


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have solved the college timetable problem as a
Constraint Satisfaction Problem using backtracking enhanced with
the Minimum Remaining Values (MRV) heuristic. Instead of assigning
courses in a fixed order like Problem 61, selectMRV() dynamically
counts the valid (slot, room) combinations left for every
unassigned course and chooses the most constrained course first—
following the fail-first principle. Because courses can be assigned
in any order, an assigned[] boolean array tracks scheduled courses,
isSafe() checks all assigned courses for faculty, student group,
and classroom clashes, and solve() resets assigned[c] to false
when backtracking."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = 5 courses, S = 4 time slots, R = 3 classrooms)

TIME COMPLEXITY: O((S * R)^N * N^2 * S * R) in the worst case
- In the theoretical worst case, each of the N courses has S * R
  assignments, and selectMRV() takes O(N^2 * S * R) per recursive
  call. In practice, MRV prunes dead ends dramatically faster than
  plain backtracking.

SPACE COMPLEXITY: O(N)
- Storing course, faculty, group, slot, room, assigned arrays and
  the recursion call stack (depth at most N) takes O(N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is the key difference between Problem 61 and Problem 62?
A1. Problem 61 uses basic backtracking that assigns courses in a
    fixed order (0 to N - 1). Problem 62 uses a CSP solver with
    the MRV (Minimum Remaining Values) heuristic, which dynamically
    selects the unassigned course with the fewest legal options
    first.

Q2. Why is MRV called the "fail-first" heuristic?
A2. Because by choosing the most constrained variable first, if a
    dead end exists, the algorithm discovers it immediately instead
    of wasting time assigning less constrained variables first.

Q3. Why did Problem 62 need an "assigned[N]" array and a full loop
    "i = 0 to N - 1" inside isSafe(), unlike Problem 61?
A3. In Problem 61, courses were assigned strictly in order 0..c-1,
    so checking i < c was enough. With MRV, courses can be assigned
    in ANY order, so assigned[N] tracks which courses are scheduled,
    and isSafe() checks all assigned courses from 0 to N - 1.

Q4. Why MUST we set "assigned[c] = false" after the recursive call
    "if (solve(count + 1)) return true;"?
A4. That is the backtracking undo step! If assigning course c to
    (s, r) fails to lead to a complete valid timetable, we must
    unmark assigned[c] so it no longer blocks other courses when
    trying alternative assignments.

Q5. What are the three core parts of any CSP?
A5. 1. Variables (the 5 courses)
    2. Domains (the 12 possible time slot & classroom pairs)
    3. Constraints (no faculty, student group, or classroom clash
       in the same time slot)

Q6. What is the time and space complexity of your code?
A6. Worst-case time complexity is O((S * R)^N * N^2 * S * R) (much
    faster in practice due to MRV pruning), and space complexity
    is O(N).
*/
