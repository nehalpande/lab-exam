#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 10;
const int M = 5;

string locations[N] = {
    "L1", "L2", "L3", "L4", "L5",
    "L6", "L7", "L8", "L9", "L10"
};

// Package weight at each location
int demand[N] = {
    10, 20, 15, 25, 10,
    30, 20, 15, 25, 10
};

// Vehicle carrying capacity
int capacity[M] = {
    50, 50, 60, 40, 50
};

// Vehicle operating time
int vehicleStart[M] = {8, 8, 9, 8, 10};
int vehicleEnd[M] = {17, 14, 18, 12, 18};

// Delivery time restrictions
int deliveryStart[N] = {
    9, 10, 11, 12, 13,
    14, 15, 10, 11, 16
};

int deliveryEnd[N] = {
    10, 11, 12, 13, 14,
    15, 16, 11, 12, 17
};

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    int totalLoad = demand[index];

    // Check delivery time restriction
    if (deliveryStart[index] < vehicleStart[value] ||
        deliveryEnd[index] > vehicleEnd[value])
        return false;

    // Check previously assigned deliveries
    for (int i = 0; i < index; i++)
    {
        if (assignment[i] == value)
        {
            totalLoad += demand[i];

            // Check overlapping delivery times
            bool overlap =
                deliveryStart[index] < deliveryEnd[i] &&
                deliveryStart[i] < deliveryEnd[index];

            if (overlap)
                return false;
        }
    }

    // Check vehicle capacity
    if (totalLoad > capacity[value])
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
    cout << "--- Delivery Assignment ---\n";

    int load[M] = {0};

    for (int i = 0; i < N; i++)
    {
        cout << locations[i]
             << " -> Vehicle "
             << assignment[i] + 1
             << " | Load: " << demand[i]
             << " | Time: " << deliveryStart[i]
             << "-" << deliveryEnd[i]
             << endl;

        load[assignment[i]] += demand[i];
    }

    cout << "\n--- Vehicle Capacity ---\n";

    for (int i = 0; i < M; i++)
    {
        cout << "Vehicle " << i + 1
             << ": " << load[i]
             << "/" << capacity[i] << endl;
    }
}

// 5. Main function
int main()
{
    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid delivery assignment!\n";

    return 0;
}


/*
=====================================================================
PROBLEM 20: LOGISTICS DELIVERY ASSIGNMENT SYSTEM USING CSP
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A logistics company has 10 delivery locations (L1 to L10) and
  5 delivery vehicles (Vehicle 1 to Vehicle 5).
- Each delivery location has a package weight (demand) and a fixed
  delivery time window (start time to end time).
- Each vehicle has a maximum carrying capacity and operating hours
  (when the vehicle is on duty).
- We need to assign a vehicle to every delivery location using a
  CONSTRAINT SATISFACTION PROBLEM (CSP) approach while following
  3 strict rules:
    1. OPERATING HOURS : the delivery time must fall inside the
       assigned vehicle's operating hours.
    2. NO OVERLAP      : the same vehicle cannot be at two different
       locations at the same time.
    3. CAPACITY LIMIT  : the total package weight assigned to a
       vehicle cannot exceed its carrying capacity.

WHAT ARE THE 3 PARTS OF THIS CSP? (very important for the viva)
- VARIABLES  : the 10 delivery locations (L1 to L10).
- DOMAINS    : the 5 delivery vehicles (Vehicle 1 to Vehicle 5).
- CONSTRAINTS:
    * UNARY constraint  : delivery time window must fit inside the
                          vehicle's operating hours.
    * BINARY constraint : no two deliveries assigned to the same
                          vehicle can have overlapping time windows.
    * GLOBAL constraint : sum of package weights on any vehicle must
                          be <= that vehicle's carrying capacity.

HOW DO WE CHECK IF TWO DELIVERIES OVERLAP?
- Delivery A [startA, endA] and Delivery B [startB, endB] overlap if:
      startA < endB  AND  startB < endA
- If one delivery ends at 10:00 and the next starts at 10:00, then
  10 < 10 is false, so they do NOT overlap—the vehicle can do them
  back-to-back.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, fill, string) and lets us
  write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 10; number of delivery locations (variables).
- const int M = 5; number of vehicles (domain size).
- string locations[N] : names "L1" through "L10".
- int demand[N]       : package weight for each location.
- int capacity[M]     : max weight each vehicle can carry
                        (50, 50, 60, 40, 50).
- int vehicleStart[M] and vehicleEnd[M]: operating hours of each
  vehicle (e.g., Vehicle 1 works from 8 to 17).
- int deliveryStart[N] and deliveryEnd[N]: required delivery time
  window for each location (e.g., L1 must be delivered 9-10).
- int assignment[N]   : stores which vehicle (0 to 4) is assigned
  to each location. -1 means "not assigned yet".

SECTION 2: isSafe(int index, int value)
- Checks if vehicle "value" can safely handle delivery "index":
    1. Start totalLoad = demand[index] (weight of this delivery).
    2. OPERATING HOURS CHECK: if deliveryStart[index] <
       vehicleStart[value] OR deliveryEnd[index] > vehicleEnd[value],
       the vehicle is not on duty then -> return false.
    3. PREVIOUS DELIVERIES CHECK: loop through all ALREADY-assigned
       locations (i = 0 to index - 1). Whenever assignment[i] ==
       value (same vehicle):
         - Add demand[i] to totalLoad.
         - Check if delivery "index" and delivery "i" overlap in
           time. If they overlap -> return false.
    4. CAPACITY CHECK: if totalLoad > capacity[value], the vehicle
       is overloaded -> return false.
- If all checks pass, return true.

SECTION 3: solve(int index)
- RECURSIVE backtracking function.
- BASE CASE: If index == N (all 10 locations assigned), return true.
- Loops value from 0 to M - 1 (tries Vehicle 1 to Vehicle 5):
    1. If isSafe(index, value) is true:
         - Assign assignment[index] = value.
         - Recursively call solve(index + 1) for the next location.
         - If that returns true, return true immediately!
         - Otherwise, undo the assignment (assignment[index] = -1).
           This is BACKTRACKING.
- If no vehicle works, return false.

SECTION 4: display()
- Prints each location, its assigned vehicle (assignment[i] + 1),
  package load, and delivery time.
- Also sums up load[M] for each vehicle and prints the final
  "Vehicle Capacity" summary (used load / max capacity).

SECTION 5: main()
- Uses fill(assignment, assignment + N, -1) to mark all locations
  as unassigned.
- Calls solve(0). If true, calls display(); otherwise prints
  "No valid delivery assignment!".


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

1. L1 (Load 10, 9-10)  -> Vehicle 1 (8-17, Load: 10/50)
2. L2 (Load 20, 10-11) -> Vehicle 1 (no overlap, Load: 30/50)
3. L3 (Load 15, 11-12) -> Vehicle 1 (no overlap, Load: 45/50)
4. L4 (Load 25, 12-13) -> V1 exceeds capacity (45+25=70 > 50).
                       -> Vehicle 2 (8-14, Load: 25/50)
5. L5 (Load 10, 13-14) -> V1 overloaded.
                       -> Vehicle 2 (no overlap, Load: 35/50)
6. L6 (Load 30, 14-15) -> V1 overloaded; V2 ends at 14.
                       -> Vehicle 3 (9-18, Load: 30/60)
7. L7 (Load 20, 15-16) -> V1 overloaded; V2 ends at 14.
                       -> Vehicle 3 (no overlap, Load: 50/60)
8. L8 (Load 15, 10-11) -> V1 overlaps & overloaded.
                       -> Vehicle 2 (10-11 fits before 12-13, Load: 50/50)
9. L9 (Load 25, 11-12) -> V1, V2, V3 all overloaded.
                       -> Vehicle 4 (8-12, Load: 25/40)
10. L10 (Load 10, 16-17) -> V1 overloaded; V2 ends at 14.
                         -> Vehicle 3 (no overlap, Load: 60/60)

FINAL OUTPUT:
  --- Delivery Assignment ---
  L1 -> Vehicle 1 | Load: 10 | Time: 9-10
  L2 -> Vehicle 1 | Load: 20 | Time: 10-11
  L3 -> Vehicle 1 | Load: 15 | Time: 11-12
  L4 -> Vehicle 2 | Load: 25 | Time: 12-13
  L5 -> Vehicle 2 | Load: 10 | Time: 13-14
  L6 -> Vehicle 3 | Load: 30 | Time: 14-15
  L7 -> Vehicle 3 | Load: 20 | Time: 15-16
  L8 -> Vehicle 2 | Load: 15 | Time: 10-11
  L9 -> Vehicle 4 | Load: 25 | Time: 11-12
  L10 -> Vehicle 3 | Load: 10 | Time: 16-17

  --- Vehicle Capacity ---
  Vehicle 1: 45/50
  Vehicle 2: 50/50
  Vehicle 3: 60/60
  Vehicle 4: 25/40
  Vehicle 5: 0/50

Notice that all 10 deliveries fit neatly into just 4 vehicles,
leaving Vehicle 5 completely free as backup!


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have modelled the logistics delivery assignment
problem as a Constraint Satisfaction Problem using backtracking.
The 10 delivery locations are the variables, and the 5 vehicles are
the domains. For each location, the isSafe function checks three
constraints: the delivery time must fall within the vehicle's
operating hours, the vehicle cannot have overlapping delivery times,
and the cumulative package load must not exceed the vehicle's
capacity. Backtracking assigns a valid vehicle to each location one
by one and undoes choices if a dead end is reached. The program
successfully schedules all 10 deliveries across 4 vehicles without
violating any time or capacity limits."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = number of delivery locations = 10, M = number of vehicles = 5)

TIME COMPLEXITY: O(M^N * N) in the worst case
- Each of the N locations can try up to M vehicles in the search
  tree, and each isSafe() call loops over up to N already-assigned
  locations to calculate total load and check time overlaps.

SPACE COMPLEXITY: O(N + M)
- The assignment[] array and recursion call stack take O(N) space,
  and the vehicle capacity/load arrays take O(M) space.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What are the variables, domains, and constraints in this CSP?
A1. Variables: the 10 delivery locations (L1 to L10).
    Domains: the 5 delivery vehicles (Vehicle 1 to Vehicle 5).
    Constraints: delivery time within vehicle operating hours, no
    overlapping deliveries for the same vehicle, and total load <=
    vehicle carrying capacity.

Q2. How does your code check delivery time restrictions?
A2. It checks two things in isSafe(): first, that deliveryStart >=
    vehicleStart and deliveryEnd <= vehicleEnd; second, that no
    two deliveries on the same vehicle have overlapping time windows.

Q3. How does your code check vehicle capacity?
A3. It starts totalLoad with the current location's demand, adds
    the demand of all previously assigned locations using the same
    vehicle, and rejects the vehicle if totalLoad > capacity[value].

Q4. Why did Vehicle 5 get 0 deliveries? Is that a bug?
A4. No, it is completely valid! Because backtracking tries vehicles
    in order from Vehicle 1 to Vehicle 5, all 10 deliveries fit
    within Vehicles 1 to 4, so Vehicle 5 was not even needed.

Q5. What happens if total demand of all 10 locations exceeds the
    combined capacity of all 5 vehicles?
A5. solve(0) will try all combinations, backtrack completely,
    return false, and print "No valid delivery assignment!".

Q6. Why does isSafe() only loop from i = 0 to index - 1?
A6. Because locations 0 to index - 1 are the only ones assigned so
    far; locations after index are still unassigned (-1).

Q7. What is the difference between this CSP and a Genetic Algorithm
    for vehicle routing (like Problem 26)?
A7. CSP backtracking focuses on finding ANY valid assignment that
    strictly satisfies all hard constraints (time and capacity). A
    Genetic Algorithm is used when we also want to OPTIMIZE a cost
    (like minimizing total travel distance or battery energy).

Q8. What is the time and space complexity of your code?
A8. Worst-case time complexity is O(M^N * N), and space complexity
    is O(N + M).
*/
