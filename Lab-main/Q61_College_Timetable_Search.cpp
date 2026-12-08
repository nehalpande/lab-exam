#include <bits/stdc++.h>
using namespace std;

const int N=5, S=4, R=3;

string course[N]={"AI","CN","DBMS","OS","ML"};
int faculty[N]={0,1,0,2,1};
int group[N]={0,0,1,1,2};

int slot[N],room[N];

bool isSafe(int c,int s,int r) {
    for(int i=0;i<c;i++) {
        if(slot[i]==s) {
            if(faculty[i]==faculty[c]) return false;
            if(group[i]==group[c]) return false;
            if(room[i]==r) return false;
        }
    }
    return true;
}

bool solve(int c) {
    if(c==N) return true;

    for(int s=0;s<S;s++) {
        for(int r=0;r<R;r++) {
            if(isSafe(c,s,r)) {
                slot[c]=s;
                room[c]=r;

                if(solve(c+1)) return true;
            }
        }
    }
    return false;
}

int main() {
    if(solve(0)) {
        cout<<"Valid Timetable:\n";
        for(int i=0;i<N;i++) {
            cout<<course[i]
                <<" -> Slot "<<slot[i]+1
                <<", Classroom "<<room[i]+1<<"\n";
        }
    }
    else {
        cout<<"No valid timetable found";
    }
}


/*
=====================================================================
PROBLEM 61: COLLEGE TIMETABLE GENERATION USING BACKTRACKING SEARCH
            (CONSTRAINT SATISFACTION PROBLEM / CSP)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A college department needs to schedule N = 5 courses (AI, CN,
  DBMS, OS, ML) into S = 4 time slots (Slots 1–4) and R = 3
  classrooms (Classrooms 1–3).
- Each course is taught by a specific faculty member to a specific
  student group:
    * AI   : Faculty A (0), Group 1 (0)
    * CN   : Faculty B (1), Group 1 (0)
    * DBMS : Faculty A (0), Group 2 (1)
    * OS   : Faculty C (2), Group 2 (1)
    * ML   : Faculty B (1), Group 3 (2)
- THREE HARD CONSTRAINTS (whenever two courses share the same time
  slot):
    1. Same faculty CANNOT teach two courses at the same time.
    2. Same student group CANNOT attend two courses at the same time.
    3. Same classroom CANNOT host two courses at the same time.

HOW DOES BACKTRACKING SEARCH SOLVE THIS?
- This is a classic CONSTRAINT SATISFACTION PROBLEM (CSP) solved
  using DEPTH-FIRST BACKTRACKING SEARCH:
    * Variables: the 5 courses (c = 0 to 4).
    * Domain   : all 12 possible (time slot, classroom) pairs
                 (4 slots x 3 classrooms).
    * Step-by-step assignment:
        1. Try assigning course c to a (slot s, room r) pair.
        2. Call isSafe(c, s, r) to verify it does NOT clash with any
           earlier scheduled course (0 to c - 1).
        3. If safe, record slot[c] = s and room[c] = r, then
           recursively solve for the next course (c + 1).
        4. If a dead end is reached later, return false and
           BACKTRACK to try the next (slot, room) pair.
        5. When c == N (all 5 courses scheduled), return true!


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, string) and skips writing
  std::.

SECTION 1: PROBLEM DATA
- const int N = 5, S = 4, R = 3;
  5 courses, 4 time slots, 3 classrooms.
- string course[N] = {"AI", "CN", "DBMS", "OS", "ML"};
- int faculty[N] = {0, 1, 0, 2, 1}; maps Faculty A=0, B=1, C=2.
- int group[N] = {0, 0, 1, 1, 2}; maps Group 1=0, 2=1, 3=2.
- int slot[N], room[N]; store the assigned time slot and classroom
  for each course.

SECTION 2: isSafe(int c, int s, int r) — CONSTRAINT CHECKER
- Loops over every already-scheduled course i (from 0 to c - 1):
    * Only checks if course i is in the SAME time slot
      (slot[i] == s).
    * If faculty[i] == faculty[c], returns false (faculty clash).
    * If group[i] == group[c], returns false (student group clash).
    * If room[i] == r, returns false (classroom clash).
- If no clashes are found, returns true.

SECTION 3: solve(int c) — RECURSIVE BACKTRACKING
- Base case: if c == N, all 5 courses are safely assigned ->
  returns true.
- Nested loops try every slot s (0..3) and every room r (0..2):
    * If isSafe(c, s, r) is true:
        - Assigns slot[c] = s and room[c] = r.
        - Recursively calls solve(c + 1); if it returns true,
          immediately returns true (valid timetable found!).
- If no (s, r) pair works for course c, returns false to backtrack
  to course c - 1.

SECTION 4: main() — RUN & DISPLAY OUTPUT
- Calls solve(0) starting from the first course (AI).
- If true, prints "Valid Timetable:" with 1-based slot and
  classroom numbers (slot[i] + 1, room[i] + 1).
- Otherwise prints "No valid timetable found".


=====================================================================
PART 3: DRY RUN (tracing solve(0) step by step)
=====================================================================

1. c = 0 (AI: Faculty A, Group 1):
   - Tries Slot 0, Room 0 -> Safe! Assigns AI -> Slot 1, Room 1.

2. c = 1 (CN: Faculty B, Group 1):
   - Tries Slot 0 -> Clashes with AI (same Group 1) for all rooms.
   - Tries Slot 1, Room 0 -> Safe! Assigns CN -> Slot 2, Room 1.

3. c = 2 (DBMS: Faculty A, Group 2):
   - Tries Slot 0 -> Clashes with AI (same Faculty A).
   - Tries Slot 1, Room 0 -> Clashes with CN (same Room 1).
   - Tries Slot 1, Room 1 -> Safe! Assigns DBMS -> Slot 2, Room 2.

4. c = 3 (OS: Faculty C, Group 2):
   - Tries Slot 0, Room 0 -> Clashes with AI (same Room 1).
   - Tries Slot 0, Room 1 -> Safe! (Faculty C != A, Group 2 != 1).
     Assigns OS -> Slot 1, Room 2.

5. c = 4 (ML: Faculty B, Group 3):
   - Tries Slot 0, Room 0 -> Clashes with AI (Room 1).
   - Tries Slot 0, Room 1 -> Clashes with OS (Room 2).
   - Tries Slot 0, Room 2 -> Safe! (Faculty B != A/C, Group 3 != 1/2).
     Assigns ML -> Slot 1, Room 3.

6. c = 5 == N -> returns true!

EXACT OUTPUT:
  Valid Timetable:
  AI -> Slot 1, Classroom 1
  CN -> Slot 2, Classroom 1
  DBMS -> Slot 2, Classroom 2
  OS -> Slot 1, Classroom 2
  ML -> Slot 1, Classroom 3


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have modeled college timetable generation as a
Constraint Satisfaction Problem and solved it using depth-first
backtracking search. Each of the 5 courses has a faculty member and
a student group, and must be assigned one of 4 time slots and 3
classrooms. The isSafe() function checks all previously scheduled
courses in the same time slot to ensure there is no faculty clash,
student group clash, or classroom clash. The recursive solve()
function assigns courses one by one, backtracking whenever a dead
end is reached, and immediately stops as soon as all 5 courses are
validly scheduled."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = 5 courses, S = 4 time slots, R = 3 classrooms)

TIME COMPLEXITY: O((S * R)^N * N) in the worst case
- Each of the N courses has S * R possible (slot, room) assignments,
  and isSafe() takes O(N) time per check. In practice, constraint
  pruning makes it finish almost instantly.

SPACE COMPLEXITY: O(N)
- Storing course, faculty, group, slot, room arrays and the
  recursion call stack (depth at most N) takes O(N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What type of search algorithm is used in this program?
A1. Depth-First Backtracking Search for a Constraint Satisfaction
    Problem (CSP).

Q2. What three constraints does isSafe() check?
A2. Whenever two courses are placed in the same time slot
    (slot[i] == s), isSafe() checks that:
    1. They do not share the same faculty (faculty[i] != faculty[c]).
    2. They do not share the same student group (group[i] != group[c]).
    3. They do not share the same classroom (room[i] != r).

Q3. Why does isSafe() only loop from "i = 0" to "i < c" instead of
    "i < N"?
A3. Because courses are assigned in order from 0 to N - 1. Courses
    c + 1 to N - 1 have not been scheduled yet, so we only need to
    check for clashes against already-scheduled courses (0 to c - 1).

Q4. Why don't we need to explicitly reset "slot[c] = -1" when
    backtracking?
A4. Because isSafe() only checks indices i < c. When solve(c)
    returns false to course c - 1, any old value left in slot[c]
    will never be read until course c is reassigned a new value.

Q5. How does Backtracking (Problem 61) compare to ACO timetabling
    (Problem 58)?
A5. Backtracking is an exact, deterministic search that guarantees
    finding a 100% valid conflict-free timetable (or proving none
    exists), which is ideal for small-to-medium problems. ACO is a
    metaheuristic better suited for massive university timetables
    where exact backtracking becomes too slow.

Q6. What is the time and space complexity of your code?
A6. Worst-case time complexity is O((S * R)^N * N) and space
    complexity is O(N).
*/
