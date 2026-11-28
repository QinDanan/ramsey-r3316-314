==============================================================================
CERTIFIED CLASSICAL RAMSEY NUMBER LOWER BOUND: R(3, 3, 16) >= 314
Ancillary Verification Package for:
  "A New Lower Bound R(3,3,16) >= 314 via Cubic Cyclotomy"
==============================================================================

MAIN RESULTS:
  1. Theorem 1: R(3, 3, 16) >= 314
     - Improves by +21 upon the previously implied lower bound R(3, 3, 16) >= 293
       (from R(3, 15) >= 74 via Xu-Xie-Exoo-Radziszowski 2004, Cor. 3: 4R - 3).
     - Improves by +23 upon the explicit Table XIb entry 291 of Exoo & Tatarevic (2015)
       in Radziszowski's Dynamic Survey DS1 (Rev. 18, 2026).
  2. Corollary 2: R(3, 3, 3, 17) >= 4 * 314 - 3 = 1253
     (via Xu-Xie-Exoo-Radziszowski 2004, Cor. 3).
  3. Proposition 4: Of the 45 primes p = 1 (mod 6) below 500, exactly 16 admit a
     symmetric sum-free bipartition of C_0 in Z_p (allowing one empty part for p = 7):
     p in {7, 13, 19, 37, 61, 67, 73, 79, 97, 139, 157, 193, 199, 241, 277, 313}.

EXPLICIT CYCLIC COLORING OF K_313:
  Delta_1 = [1, 19, 27, 30, 33, 36, 40, 42, 44, 48, 51, 53, 56, 58, 64, 68, 79, 103, 113, 118, 125, 129, 134, 138, 141, 150]
  Delta_2 = [5, 6, 7, 8, 23, 25, 35, 39, 49, 52, 61, 71, 73, 82, 93, 95, 97, 111, 114, 115, 124, 133, 135, 148, 151, 152]
  Color 0 (Red,   K_3-free,  deg 52):  +-Delta_1 (mod 313)
  Color 1 (Blue,  K_3-free,  deg 52):  +-Delta_2 (mod 313)
  Color 2 (Green, K_16-free, deg 208, omega = 15): C_1 U C_2 = F_313^* \ C_0

REQUIREMENTS & REPRODUCTION COMMANDS:
  Dependencies: Python 3, g++ (C++17), and OR-Tools for Proposition 4:
       pip install ortools

  1. Partition & triangle-free audit (all 48,828 edges of K_313):
       python3 verification/cleanroom_verify_R3316.py
  2. Dual-algorithm exact maximum-clique audit (Bron-Kerbosch Pivot + Tomita MCQ):
       g++ -O3 verification/cleanroom_verify_omega_313.cpp -o verify && ./verify
  3. Proposition 4 classification & Table 1 Gauss/cyclotomic/SAT check (all 45 primes
     p = 1 mod 6 below 500; verifies SAT/UNSAT status and (L, M, (0,0)_3, tri_0),
     without recomputing omega(C_1 U C_2)):
       python3 verification/verify_prop4_table1.py

ARCHIVE STRUCTURE:
  paper/R3316_314_final.tex             : Self-contained arXiv LaTeX source (pdfLaTeX)
  verification/README_and_certificate.txt        : This summary and reproduction guide
  verification/cleanroom_verify_R3316.py         : Standalone Python partition & K_3-free verifier
  verification/cleanroom_verify_omega_313.cpp    : Standalone C++ dual-algorithm clique verifier
  verification/verify_prop4_table1.py            : Standalone Python/CP-SAT Proposition 4 verifier
  verification/K313_3color_matrix.txt            : Explicit 313x313 symmetric color matrix (1/2/3)
==============================================================================
  verification/verify_table1_cliques.cpp: Standalone C++17 Table 1 clique verifier (all 19 primes)
