#include <bits/stdc++.h>
using namespace std;

int main() {
    const int LEVELS=8, ants=30, iterations=100;
    int hist[LEVELS]={10,20,30,40,35,25,15,5};
    double pher[LEVELS][LEVELS];

    for(auto &r:pher) fill(r,r+LEVELS,1.0);

    int bestT1=1,bestT2=5;
    double bestScore=-1;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            int t1=rand()%6+1;
            int t2=t1+1+rand()%(7-t1);

            double w[3]={}, mean[3]={};
            for(int i=0;i<LEVELS;i++) {
                int group=(i<=t1)?0:(i<=t2?1:2);
                w[group]+=hist[i];
                mean[group]+=i*hist[i];
            }

            for(int g=0;g<3;g++)
                if(w[g]) mean[g]/=w[g];

            double total=0, overall=0;
            for(int i=0;i<LEVELS;i++)
                total+=hist[i], overall+=i*hist[i];
            overall/=total;

            double score=0;
            for(int g=0;g<3;g++)
                if(w[g]) score+=w[g]*(mean[g]-overall)*(mean[g]-overall);

            if(score>bestScore) {
                bestScore=score;
                bestT1=t1;
                bestT2=t2;
            }

            pher[t1][t2]*=0.8;
            pher[t1][t2]+=score/10000.0;
        }
    }

    cout<<"Optimal Thresholds: "<<bestT1<<" and "<<bestT2;
    cout<<"\nBest Segmentation Score: "<<bestScore;
    cout<<"\nIntensity regions:\n";
    cout<<"Region 1: 0 to "<<bestT1<<"\n";
    cout<<"Region 2: "<<bestT1+1<<" to "<<bestT2<<"\n";
    cout<<"Region 3: "<<bestT2+1<<" to 7\n";
}


/*
=====================================================================
PROBLEM 56: MULTI-LEVEL MEDICAL IMAGE SEGMENTATION USING ANT COLONY
            OPTIMIZATION (ACO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- In medical imaging (like MRI or CT scans), we often need to
  segment an image into MULTIPLE regions—for example:
    * Region 1: Dark background
    * Region 2: Soft tissue
    * Region 3: Bright bone / tumor
- Unlike Problem 46 (which used 1 threshold to split an image into
  2 regions), here we find TWO thresholds (t1 and t2, with t1 < t2)
  to split an 8-level grayscale image (intensities 0 to 7) into
  3 distinct regions:
    * Region 1: 0 to t1
    * Region 2: t1 + 1 to t2
    * Region 3: t2 + 1 to 7
- We use ANT COLONY OPTIMIZATION (ACO) with 30 ants over 100
  iterations to find the (t1, t2) pair that MAXIMIZES multi-level
  Otsu's between-class variance.

HOW DOES MULTI-LEVEL OTSU'S SCORE WORK? (very important for the viva)
- First, we compute the OVERALL mean intensity of the whole image.
- Next, for any candidate pair (t1, t2), we group all pixels into
  3 classes (g = 0, 1, 2) and find each class's pixel count w[g]
  and average intensity mean[g].
- Multi-level Otsu's between-class variance formula:
      score = sum over g = 0..2 of:  w[g] * (mean[g] - overall)^2
- WHY DOES THIS WORK?
  When the 3 regions have very different average brightnesses
  compared to the overall mean, (mean[g] - overall)^2 is LARGE—
  meaning the regions are cleanly separated!
- HIGHER score = BETTER image segmentation.

HOW DOES ACO TRACK GOOD THRESHOLDS?
- A 2D pheromone matrix pher[8][8] stores the quality of each
  threshold pair (t1, t2), initialized to 1.0.
- After each ant evaluates a candidate pair (t1, t2), its
  pheromone evaporates by 20% (* 0.8) and receives a deposit
  proportional to its segmentation score (+ score / 10000.0).


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, fill, rand) and skips
  writing std::.

SECTION 1: IMAGE HISTOGRAM & PHEROMONE INITIALIZATION
- const int LEVELS = 8, ants = 30, iterations = 100;
  8 grayscale intensity levels (0..7), 30 ants, 100 iterations.
- int hist[LEVELS] = {10, 20, 30, 40, 35, 25, 15, 5};
  sample image histogram (total = 180 pixels).
- double pher[LEVELS][LEVELS]; initialized to 1.0 for every
  threshold pair using fill(r, r + LEVELS, 1.0).
- bestT1, bestT2, and bestScore = -1 track the optimal threshold
  pair and highest segmentation score found.

SECTION 2: MAIN ACO LOOP (100 ITERATIONS x 30 ANTS)
- For each iteration (it = 0..99) and each ant (a = 0..29):
    1. CANDIDATE THRESHOLD SELECTION:
       - Picks t1 randomly in [1, 6] (rand() % 6 + 1).
       - Picks t2 strictly greater than t1:
         t2 = t1 + 1 + rand() % (7 - t1), ensuring t1 < t2 <= 7.
       (Note for viva awareness: in this simplified demo, t1 and t2
       are chosen uniformly at random while pher[t1][t2] is
       maintained; in a full ACO, ants would use roulette wheel
       selection weighted by pher[t1][t2].)
    2. GROUP WEIGHTS & MEANS:
       - Loops i from 0 to 7, assigns each intensity to group 0
         (i <= t1), group 1 (i <= t2), or group 2 (i > t2), and
         accumulates pixel count w[group] and weighted sum
         mean[group] += i * hist[i].
       - Divides mean[g] by w[g] (only if w[g] != 0 to avoid
         division by zero).
    3. OVERALL MEAN & OTSU SCORE:
       - Computes total pixels (180) and overall mean intensity
         (590 / 180 = 3.2778).
       - Sums w[g] * (mean[g] - overall)^2 for g = 0, 1, 2 into
         "score".
    4. UPDATE BEST & PHEROMONE:
       - If score > bestScore, updates bestScore, bestT1, bestT2.
       - Evaporates pher[t1][t2] by 20% (* 0.8) and deposits
         score / 10000.0.

SECTION 3: DISPLAY OUTPUT
- Prints Optimal Thresholds (bestT1 and bestT2), Best Segmentation
  Score, and the 3 resulting intensity regions:
    * Region 1: 0 to bestT1
    * Region 2: bestT1+1 to bestT2
    * Region 3: bestT2+1 to 7


=====================================================================
PART 3: DRY RUN (finding the optimal thresholds for hist[])
=====================================================================

Given hist[] = {10, 20, 30, 40, 35, 25, 15, 5}:
- Total pixels = 180, overall mean = 590 / 180 = 3.2778.
- Testing candidate pair t1 = 2, t2 = 4:
    * Region 1 (0..2): w0 = 60, mean0 = 80/60 = 1.333
      contribution = 60 * (1.333 - 3.278)^2 = 226.85
    * Region 2 (3..4): w1 = 75, mean1 = 260/75 = 3.467
      contribution = 75 * (3.467 - 3.278)^2 = 2.68
    * Region 3 (5..7): w2 = 45, mean2 = 250/45 = 5.556
      contribution = 45 * (5.556 - 3.278)^2 = 233.47
    * Total Otsu Score = 226.85 + 2.68 + 233.47 = 463.0 (MAXIMUM!)
- Other pairs (like t1 = 1, t2 = 4 -> 443.57 or t1 = 2, t2 = 3 ->
  434.03) get lower scores, so ACO locks in t1 = 2 and t2 = 4.

EXPECTED OUTPUT:
  Optimal Thresholds: 2 and 4
  Best Segmentation Score: 463
  Intensity regions:
  Region 1: 0 to 2
  Region 2: 3 to 4
  Region 3: 5 to 7


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented an Ant Colony Optimization
approach for multi-level medical image segmentation on an 8-level
grayscale histogram. Each ant generates a valid pair of thresholds
t1 and t2 (with t1 < t2) that divide the image into 3 intensity
regions. The fitness function computes multi-level Otsu's
between-class variance—summing each region's pixel count times the
squared difference between its mean intensity and the overall image
mean. Over 100 iterations with 30 ants, pheromone values in
pher[t1][t2] evaporate by 20% and receive deposits proportional to
the segmentation score. The program identifies the optimal
thresholds 2 and 4 with a maximum score of 463, cleanly dividing
the image into three regions."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(ITER = 100 iterations, ANTS = 30 ants, L = 8 intensity levels)

TIME COMPLEXITY: O(ITER * ANTS * L)
- In each iteration, each ant loops over all L = 8 histogram
  levels to compute class weights, means, overall mean, and Otsu
  score in O(L) time.

SPACE COMPLEXITY: O(L^2)
- Storing the 2D pheromone matrix pher[L][L] takes O(L^2) memory,
  while hist[L], w[3], and mean[3] take O(L).


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How is this problem (Problem 56) different from Problem 46?
A1. Problem 46 performed single-threshold (2-region) segmentation
    using PSO. Problem 56 performs multi-level (2-threshold,
    3-region) segmentation using ACO.

Q2. How does the code guarantee that t1 is always strictly less
    than t2?
A2. t1 is chosen from [1, 6] using "rand() % 6 + 1", and t2 is
    chosen using "t1 + 1 + rand() % (7 - t1)", which forces t2 to
    be at least t1 + 1 and at most 7.

Q3. Explain the multi-level Otsu's between-class variance formula
    used in your code.
A3. score = sum of w[g] * (mean[g] - overall)^2 across all 3
    groups. It measures how far each region's average brightness is
    from the overall image mean—maximizing it creates the clearest
    separation between regions.

Q4. Why do we check "if (w[g])" before dividing "mean[g] /= w[g]"?
A4. If a region has 0 pixels (for example, when t2 = 7 makes
    Region 3 empty), dividing by w[g] would cause a division-by-
    zero error. Checking "if (w[g])" safely skips empty regions.

Q5. Why is the deposited pheromone divided by 10000.0
    ("pher[t1][t2] += score / 10000.0")?
A5. Because Otsu's variance score can be a large number (hundreds
    or millions on full 256-level images). Dividing by 10000.0
    normalizes the deposit so pheromone values stay in a manageable
    numeric range.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(ITER * ANTS * L) and space complexity is
    O(L^2).
*/
