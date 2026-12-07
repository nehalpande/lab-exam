#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 4;
const int M = 9;

string flights[N] = {
    "Flight 1", "Flight 2",
    "Flight 3", "Flight 4"
};

string crew[6] = {
    "Pilot 1", "Pilot 2", "Pilot 3",
    "Cabin 1", "Cabin 2", "Cabin 3"
};

int startTime[N] = {8, 9, 12, 14};
int endTime[N] = {11, 12, 14, 17};

// Qualification and availability for each flight
int qualified[6][N] = {
    {1, 1, 1, 1},
    {1, 1, 0, 1},
    {0, 1, 1, 1},
    {1, 1, 1, 1},
    {1, 1, 1, 0},
    {0, 1, 1, 1}
};

int available[6][N] = {
    {1, 1, 1, 1},
    {1, 1, 1, 1},
    {1, 1, 1, 1},
    {1, 1, 1, 1},
    {1, 1, 1, 1},
    {1, 1, 1, 1}
};

int maxDuty[6] = {8, 8, 8, 8, 8, 8};

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    // Decode crew combination
    int pilot = value / 3;
    int cabin = value % 3 + 3;

    // Check qualification
    if (!qualified[pilot][index] ||
        !qualified[cabin][index])
        return false;

    // Check availability
    if (!available[pilot][index] ||
        !available[cabin][index])
        return false;

    int pilotDuty = endTime[index] - startTime[index];
    int cabinDuty = pilotDuty;

    for (int i = 0; i < index; i++)
    {
        int oldPilot = assignment[i] / 3;
        int oldCabin = assignment[i] % 3 + 3;

        // Check overlapping flights
        bool overlap =
            startTime[index] < endTime[i] &&
            startTime[i] < endTime[index];

        if (overlap &&
            (pilot == oldPilot || cabin == oldCabin))
            return false;

        // Calculate total duty hours
        int duration = endTime[i] - startTime[i];

        if (pilot == oldPilot)
            pilotDuty += duration;

        if (cabin == oldCabin)
            cabinDuty += duration;
    }

    // Check maximum duty hours
    if (pilotDuty > maxDuty[pilot] ||
        cabinDuty > maxDuty[cabin])
        return false;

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
    cout << "--- Airline Crew Assignment ---\n";

    for (int i = 0; i < N; i++)
    {
        int pilot = assignment[i] / 3;
        int cabin = assignment[i] % 3 + 3;

        cout << flights[i]
             << " (" << startTime[i]
             << "-" << endTime[i] << ")"
             << " -> " << crew[pilot]
             << ", " << crew[cabin] << endl;
    }
}

// 5. Main function
int main()
{
    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid crew assignment!\n";

    return 0;
}



/*
=====================================================================
PROBLEM 18: AIRLINE CREW ASSIGNMENT USING CSP
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- An airline has 4 flights (Flight 1 to Flight 4) with specific
  start and end times.
- There are 3 Pilots (Pilot 1, Pilot 2, Pilot 3) and 3 Cabin Crew
  members (Cabin 1, Cabin 2, Cabin 3). Every flight needs 1 Pilot
  and 1 Cabin Crew member.
- We need to assign a valid (Pilot, Cabin Crew) pair to every flight
  using a CONSTRAINT SATISFACTION PROBLEM (CSP) approach while
  following 4 strict rules:
    1. QUALIFICATION : both the pilot and cabin crew must be
       qualified for that flight.
    2. AVAILABILITY  : both must be available for that flight.
    3. NO OVERLAP    : the same crew member cannot be on two
       overlapping flights at the same time.
    4. DUTY HOURS    : a crew member's total working hours across
       all assigned flights cannot exceed their max duty limit (8 hrs).

WHAT ARE THE 3 PARTS OF THIS CSP? (very important for the viva)
- VARIABLES  : the 4 flights (Flight 1, Flight 2, Flight 3, Flight 4).
- DOMAINS    : the 9 possible (Pilot, Cabin) combinations
               (3 pilots x 3 cabin crew = 9 pairs, numbered 0 to 8).
- CONSTRAINTS:
    * UNARY constraints  : qualification and availability for a
                           single flight.
    * BINARY constraints : no crew member on overlapping flights.
    * GLOBAL constraint  : total duty hours <= maxDuty (8 hours).

HOW DO WE ENCODE 9 CREW PAIRS INTO A SINGLE NUMBER (0 to 8)?
- Instead of using two separate loops for pilot and cabin crew,
  each pair is represented by one number "value" from 0 to 8:
      pilot = value / 3        (gives 0, 1, or 2 -> Pilot 1 to 3)
      cabin = value % 3 + 3    (gives 3, 4, or 5 -> Cabin 1 to 3)
- Example: value = 4 -> pilot = 4/3 = 1 (Pilot 2),
                        cabin = 4%3 + 3 = 4 (Cabin 2).

HOW DO WE CHECK IF TWO FLIGHTS OVERLAP?
- Flight A (startA to endA) and Flight B (startB to endB) overlap if:
      startA < endB  AND  startB < endA
- Example: Flight 1 (8-11) and Flight 2 (9-12) overlap because
  8 < 12 and 9 < 11.
- Flight 2 (9-12) and Flight 3 (12-14) do NOT overlap because
  12 < 12 is false (they just touch at 12:00).


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, fill, string) and lets us
  write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 4; number of flights (variables).
- const int M = 9; number of (Pilot, Cabin) pairs (domain size).
- string flights[N] : names of the 4 flights.
- string crew[6]    : indices 0..2 are Pilots, indices 3..5 are
                      Cabin Crew.
- int startTime[N] = {8, 9, 12, 14}; and endTime[N] = {11, 12, 14, 17};
  flight timings:
    * Flight 1: 8-11  (3 hours)
    * Flight 2: 9-12  (3 hours)
    * Flight 3: 12-14 (2 hours)
    * Flight 4: 14-17 (3 hours)
- int qualified[6][N]: 1 means crew member is qualified for that
  flight, 0 means not qualified.
- int available[6][N]: 1 means crew member is available (all 1s here).
- int maxDuty[6] = {8, 8, 8, 8, 8, 8}; maximum 8 duty hours per crew
  member.
- int assignment[N]: stores the assigned pair number (0 to 8) for
  each flight. -1 means "not assigned yet".

SECTION 2: isSafe(int index, int value)
- Checks all 4 constraints for assigning crew pair "value" to
  flight "index":
    1. Decode pilot = value / 3 and cabin = value % 3 + 3.
    2. QUALIFICATION CHECK: if either is not qualified, return false.
    3. AVAILABILITY CHECK : if either is not available, return false.
    4. Start pilotDuty and cabinDuty with the current flight's
       duration (endTime[index] - startTime[index]).
    5. Loop through all ALREADY-assigned flights (i = 0 to index - 1):
         - Decode oldPilot and oldCabin of flight i.
         - OVERLAP CHECK: if flight "index" overlaps with flight "i"
           AND either the pilot or cabin crew is the same, return false.
         - DUTY HOURS: if pilot == oldPilot, add flight i's duration
           to pilotDuty. Same for cabinDuty.
    6. MAX DUTY CHECK: if pilotDuty > maxDuty[pilot] OR
       cabinDuty > maxDuty[cabin], return false.
- If all checks pass, return true.

SECTION 3: solve(int index)
- RECURSIVE backtracking function.
- BASE CASE: If index == N (all 4 flights assigned), return true.
- Loops value from 0 to M - 1 (tries all 9 crew pairs):
    1. If isSafe(index, value) is true:
         - Assign assignment[index] = value.
         - Recursively call solve(index + 1) for the next flight.
         - If that returns true, return true immediately!
         - Otherwise, undo the assignment (assignment[index] = -1).
           This is BACKTRACKING.
- If no crew pair works, return false.

SECTION 4: display()
- Loops through all 4 flights, decodes pilot and cabin from
  assignment[i], and prints the flight name, timing, and assigned
  crew.

SECTION 5: main()
- Uses fill(assignment, assignment + N, -1) to mark all flights as
  unassigned.
- Calls solve(0). If true, calls display(); otherwise prints
  "No valid crew assignment!".


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

1. Flight 1 (8-11, 3 hrs):
   - Tries value 0 -> Pilot 1, Cabin 1.
   - Qualified, available, duty = 3 <= 8 -> Safe!
   - Assigned: Pilot 1, Cabin 1.

2. Flight 2 (9-12, 3 hrs) [overlaps with Flight 1!]:
   - Values 0, 1, 2 use Pilot 1 (overlap -> rejected).
   - Value 3 uses Pilot 2, Cabin 1 (Cabin 1 overlaps -> rejected).
   - Value 4 uses Pilot 2, Cabin 2.
   - Qualified, available, no overlap, duty = 3 <= 8 -> Safe!
   - Assigned: Pilot 2, Cabin 2.

3. Flight 3 (12-14, 2 hrs) [does NOT overlap with F1 or F2]:
   - Tries value 0 -> Pilot 1, Cabin 1.
   - Qualified, available, no overlap.
   - Total duty: 3 (F1) + 2 (F3) = 5 <= 8 -> Safe!
   - Assigned: Pilot 1, Cabin 1.

4. Flight 4 (14-17, 3 hrs) [does NOT overlap with F1, F2, or F3]:
   - Tries value 0 -> Pilot 1, Cabin 1.
   - Qualified, available, no overlap.
   - Total duty: 3 (F1) + 2 (F3) + 3 (F4) = 8 <= 8 -> Safe!
   - Assigned: Pilot 1, Cabin 1.

5. index == 4 == N -> Returns true!

FINAL OUTPUT:
  --- Airline Crew Assignment ---
  Flight 1 (8-11) -> Pilot 1, Cabin 1
  Flight 2 (9-12) -> Pilot 2, Cabin 2
  Flight 3 (12-14) -> Pilot 1, Cabin 1
  Flight 4 (14-17) -> Pilot 1, Cabin 1


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have modelled the airline crew assignment problem
as a Constraint Satisfaction Problem using backtracking. The 4
flights are the variables, and the 9 possible pilot-and-cabin-crew
combinations are the domains, encoded as integers 0 to 8. For each
flight, the isSafe function decodes the pilot and cabin crew and
checks all four constraints: qualification, availability, no
overlapping flight timings, and that total duty hours do not exceed
the 8-hour limit. If a combination violates any rule, the algorithm
tries the next one or backtracks. Because Flight 1 and Flight 2
overlap, they get different crews, while non-overlapping Flights 1,
3, and 4 safely reuse Pilot 1 and Cabin 1 for a total of exactly 8
duty hours."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = number of flights = 4, M = number of crew combinations = 9)

TIME COMPLEXITY: O(M^N * N) in the worst case
- Each of the N flights can try up to M crew combinations, and each
  isSafe() check loops over up to N previously assigned flights to
  verify overlap and total duty hours.

SPACE COMPLEXITY: O(N)
- The assignment[] array and the recursion call stack take O(N)
  space (the crew tables are fixed for 6 crew members x N flights).


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What are the variables, domains, and constraints in this CSP?
A1. Variables: the 4 flights (Flight 1 to Flight 4).
    Domains: the 9 (Pilot, Cabin) combinations (3 pilots x 3 cabin).
    Constraints: qualification, availability, no overlapping flights
    for the same crew member, and max duty hours <= 8.

Q2. How do "value / 3" and "value % 3 + 3" decode the crew pair?
A2. Since there are 3 cabin crew per pilot, integer division
    (value / 3) gives the pilot index (0 to 2), and modulo plus 3
    (value % 3 + 3) gives the cabin crew index (3 to 5) in the
    crew[] array.

Q3. How does your code check if two flights overlap?
A3. Using the interval overlap formula:
    startTime[index] < endTime[i] && startTime[i] < endTime[index].
    If both are true, the two flights overlap in time.

Q4. Why didn't Flight 2 (9-12) and Flight 3 (12-14) count as
    overlapping?
A4. Because the check uses strictly less than (<). At 12:00,
    12 < 12 is false, so a crew member finishing at 12:00 can start
    a new flight at 12:00.

Q5. Why did Pilot 1 and Cabin 1 get assigned to 3 different flights?
A5. Because Flights 1 (3 hrs), 3 (2 hrs), and 4 (3 hrs) do not
    overlap, and their total duration is 3 + 2 + 3 = 8 hours, which
    is within the maxDuty limit of 8 hours.

Q6. What would happen if maxDuty[0] for Pilot 1 was reduced to 6?
A6. When checking Flight 4, Pilot 1's duty would become 8 > 6, so
    isSafe() would reject Pilot 1 and assign another qualified
    pilot (like Pilot 2 or Pilot 3) to Flight 4.

Q7. Why does isSafe() only loop from i = 0 to index - 1?
A7. Because flights 0 to index - 1 are the only ones assigned so
    far; flights after index are still unassigned (-1).

Q8. What is the time and space complexity of your code?
A8. Worst-case time complexity is O(M^N * N), and space complexity
    is O(N) for the assignment array and recursion stack.
*/
