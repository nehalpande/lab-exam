
#include <bits/stdc++.h>
using namespace std;

const int P = 20;

int hist[256] = {};

double fitness(int threshold) {
    double w0 = 0, w1 = 0;
    double sum0 = 0, sum1 = 0;

    for(int i = 0; i <= threshold; i++) {
        w0 += hist[i];
        sum0 += i*hist[i];
    }

    for(int i = threshold+1; i < 256; i++) {
        w1 += hist[i];
        sum1 += i*hist[i];
    }

    if(w0 == 0 || w1 == 0)
        return 0;

    double m0 = sum0/w0;
    double m1 = sum1/w1;

    return (w0*w1)*(m0-m1)*(m0-m1);
}

int main() {
    srand(time(0));

    // Sample grayscale image histogram
    for(int i = 0; i < 256; i++)
        hist[i] = rand()%100;

    double x[P], v[P], best[P];
    double pBest[P], gBest = 0;
    double gFit = -1;

    // Initialization
    for(int i = 0; i < P; i++) {
        x[i] = rand()%256;
        v[i] = 0;
        best[i] = x[i];

        pBest[i] = fitness(x[i]);

        if(pBest[i] > gFit) {
            gFit = pBest[i];
            gBest = x[i];
        }
    }

    // PSO
    for(int t = 0; t < 100; t++) {
        for(int i = 0; i < P; i++) {
            double r1 = (rand()%100)/100.0;
            double r2 = (rand()%100)/100.0;

            v[i] = 0.7*v[i]
                + 1.5*r1*(best[i]-x[i])
                + 1.5*r2*(gBest-x[i]);

            x[i] += v[i];

            x[i] = max(0.0, min(255.0, x[i]));

            double f = fitness((int)x[i]);

            if(f > pBest[i]) {
                pBest[i] = f;
                best[i] = x[i];
            }

            if(f > gFit) {
                gFit = f;
                gBest = x[i];
            }
        }
    }

    int threshold = round(gBest);

    cout << "Optimal Threshold: " << threshold;
    cout << "\nOtsu Fitness: " << gFit;

    cout << "\n\nSegmented Intensity Regions:\n";
    cout << "0 to " << threshold << " = Region 1";
    cout << "\n" << threshold+1
         << " to 255 = Region 2";

    return 0;
}



/*
=====================================================================
PROBLEM 46: MEDICAL IMAGE SEGMENTATION USING PARTICLE SWARM
            OPTIMIZATION (PSO) AND OTSU'S METHOD
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- In medical imaging (like X-rays or MRI scans), a grayscale image
  has pixel intensities ranging from 0 (pure black) to 255 (pure
  white).
- IMAGE SEGMENTATION splits the image into distinct regions (e.g.,
  background vs. organ/tumor) by picking an INTENSITY THRESHOLD T:
    * Region 1 (Background): pixels with intensity 0 to T
    * Region 2 (Foreground): pixels with intensity T+1 to 255
- How do we know which threshold T (from 0 to 255) is the best?
  We use OTSU'S BETWEEN-CLASS VARIANCE!
- We use PARTICLE SWARM OPTIMIZATION (PSO) with 20 particles over
  100 iterations to find the threshold T that MAXIMIZES Otsu's
  between-class variance.

WHAT IS OTSU'S BETWEEN-CLASS VARIANCE? (very important for the viva)
- Suppose we split the image histogram at threshold T into two
  classes (Region 1 and Region 2):
    * w0, w1 = total number of pixels (weights) in Region 1 and
               Region 2.
    * m0, m1 = average pixel intensity (means) of Region 1 and
               Region 2.
- Otsu's between-class variance formula:
      Variance = (w0 * w1) * (m0 - m1)^2
- WHY DOES THIS WORK?
  * If m0 and m1 are far apart, the two regions have very different
    brightness (clear separation between object and background).
  * Multiplying by (w0 * w1) ensures both regions actually contain
    a meaningful number of pixels.
  * Therefore, the threshold T that MAXIMIZES this value gives the
    cleanest separation!

KEY PSO CONCEPTS IN THIS PROGRAM:
1. 1D PARTICLE (single threshold):
   - Each particle represents one candidate threshold x[i] in
     [0.0, 255.0], with velocity v[i] and personal best best[i].
2. MAXIMIZATION PSO (note the ">" sign!):
   - Because we want to MAXIMIZE Otsu's variance, gFit starts at -1
     and updates whenever f > pBest[i] or f > gFit!
3. PSO UPDATE EQUATIONS & INTENSITY BOUNDS:
   - Velocity:
       v = 0.7*v + 1.5*r1*(pBest - x) + 1.5*r2*(gBest - x)
     (0.7 inertia + 1.5 cognitive pull + 1.5 social pull).
   - Position + Clamping:
       x = max(0.0, min(255.0, x + v))
     keeps every threshold strictly inside valid grayscale values
     [0, 255].


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, max, min, round, srand,
  rand, time) and skips writing std::.

SECTION 1: PROBLEM DATA
- const int P = 20; 20 particles in the swarm.
- int hist[256] = {}; stores the image histogram, where hist[i] is
  the number of pixels having intensity i (0 to 255).

SECTION 2: fitness(int threshold) — OTSU'S OBJECTIVE
- Loop 1 (i = 0 to threshold): sums pixel count w0 and weighted
  intensity sum0 = sum(i * hist[i]) for Region 1.
- Loop 2 (i = threshold + 1 to 255): sums pixel count w1 and
  weighted intensity sum1 for Region 2.
- If w0 == 0 || w1 == 0, returns 0 (avoids division by zero if one
  region is empty).
- Computes means m0 = sum0 / w0 and m1 = sum1 / w1.
- Returns (w0 * w1) * (m0 - m1) * (m0 - m1).

SECTION 3: main() — HISTOGRAM & INITIALIZATION
- srand(time(0)); seeds the random number generator.
- Generates a sample grayscale histogram with random pixel counts
  (0 to 99) for each intensity 0..255.
- Declares parallel arrays x[P], v[P], best[P], pBest[P], plus
  gBest = 0 and gFit = -1.
- For each particle i (0..19):
    * Initializes x[i] randomly in [0, 255], v[i] = 0, best[i] = x[i].
    * Evaluates pBest[i] = fitness(x[i]) and updates gBest/gFit if
      pBest[i] > gFit.

SECTION 4: PSO ITERATIONS (100 ITERATIONS)
- Loops t from 0 to 99:
    * For each particle i (0..19):
        - Generates random r1, r2 in [0.00, 0.99].
        - Updates v[i] using inertia (0.7), cognitive pull (1.5*r1),
          and social pull (1.5*r2).
        - Updates x[i] += v[i] and clamps to [0.0, 255.0].
        - Evaluates f = fitness((int)x[i]).
        - Updates pBest[i] and best[i] if f > pBest[i].
        - Updates gFit and gBest if f > gFit.

SECTION 5: DISPLAY OUTPUT
- Rounds gBest to the nearest integer threshold using round(gBest).
- Prints Optimal Threshold, Otsu Fitness, and the two segmented
  intensity ranges:
    * 0 to threshold = Region 1
    * threshold+1 to 255 = Region 2


=====================================================================
PART 3: DRY RUN (what happens during PSO iterations)
=====================================================================

- Sample histogram: 256 intensity levels with random pixel counts
  between 0 and 99 (so the average intensity is near the middle,
  around 127).
- Iteration 0 (Initialization):
    * 20 particles start at random thresholds across 0..255.
    * A particle near the extreme edge (like T = 5) has a tiny w0,
      giving a very low Otsu variance.
    * A particle near the middle (like T = 127) splits the histogram
      into two balanced classes with well-separated means m0 and m1,
      giving a much higher Otsu variance.
- Iterations 1 to 100:
    * Particles with higher Otsu variance become gBest and pull the
      rest of the swarm toward the optimal split point.
    * Clamping keeps all thresholds inside [0.0, 255.0].
- Final Output: Prints the best integer threshold (typically near
  125–130 for a uniform random histogram), its Otsu Fitness, and
  the two segmented intensity regions.

EXAMPLE OUTPUT:
  Optimal Threshold: 127
  Otsu Fitness: 6.45e+11

  Segmented Intensity Regions:
  0 to 127 = Region 1
  128 to 255 = Region 2


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented PSO-based grayscale image
segmentation using Otsu's between-class variance as the fitness
function. Each of the 20 particles represents a candidate intensity
threshold between 0 and 255. The fitness function splits the
256-level image histogram into two regions at the given threshold,
computes each region's total pixel weight and mean intensity, and
returns (w0 * w1) * (m0 - m1)^2. Because we want to maximize
between-class variance, gFit starts at -1 and updates whenever a
higher variance is found. Over 100 iterations, particles update
their velocity and position using inertia 0.7 and cognitive/social
weights of 1.5, clamped to [0, 255]. Finally, the program rounds
gBest to an integer and displays the optimal threshold and the two
segmented intensity regions."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(T = 100 iterations, P = 20 particles, L = 256 grayscale levels)

TIME COMPLEXITY: O(T * P * L)
- In each of the T iterations, for each of the P particles, calling
  fitness() loops over all L = 256 histogram bins in O(L) time.

SPACE COMPLEXITY: O(P + L)
- Storing the particle arrays (x, v, best, pBest) takes O(P) memory,
  and storing the 256-bin histogram hist[256] takes O(L) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is image segmentation and how does thresholding work?
A1. Image segmentation divides an image into meaningful regions
    (like foreground and background). Thresholding picks an
    intensity value T: pixels <= T belong to Region 1, and pixels
    > T belong to Region 2.

Q2. What is Otsu's between-class variance formula?
A2. Variance = (w0 * w1) * (m0 - m1)^2, where w0 and w1 are the
    pixel weights (counts) of the two regions, and m0 and m1 are
    their mean pixel intensities. Maximizing this separates the two
    regions as clearly as possible.

Q3. Why do we check "if (w0 == 0 || w1 == 0) return 0;" in
    fitness()?
A3. If a threshold puts all pixels into one region and 0 pixels into
    the other, dividing by w0 or w1 would cause a division-by-zero
    error. Returning 0 avoids a crash and rejects useless splits.

Q4. Why is gFit initialized to -1 and compared using ">"?
A4. Because Otsu's method is a MAXIMIZATION problem (higher
    between-class variance means better segmentation), and variance
    is always >= 0.

Q5. Why use PSO for image segmentation when 1 threshold only has
    256 possibilities?
A5. For a single threshold (2 regions), checking all 256 values is
    easy. However, for multi-level medical image segmentation
    (e.g., 4 or 5 thresholds for bone, tissue, fluid, and tumor),
    exhaustive search takes 256^5 steps—which is way too slow—so
    PSO finds near-optimal multi-level thresholds much faster.

Q6. How are valid grayscale boundaries enforced on particles?
A6. Using "x[i] = max(0.0, min(255.0, x[i]))" after every position
    update so thresholds always stay within [0, 255].

Q7. What is the time and space complexity of your code?
A7. Time complexity is O(T * P * L) (where L = 256 intensity
    levels) and space complexity is O(P + L).
*/
