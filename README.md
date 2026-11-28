# A New Lower Bound R(3, 3, 16) ≥ 314 via Cubic Cyclotomy

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.24631717.svg)](https://doi.org/10.5281/zenodo.24631717)

**Author:** Sen Cao  
**Date:** November 2026  
**MSC 2020:** 05C55, 05D10, 11T22  
**Preprint & Archive (Zenodo):** [https://doi.org/10.5281/zenodo.24631717](https://doi.org/10.5281/zenodo.24631717)

## Main Result

This repository contains the manuscript, explicit $313 \times 313$ edge-coloring matrix, and four standalone verification scripts certifying the classical three-color Ramsey number lower bound:

$$R(3, 3, 16) \ge 314$$

and the four-color consequence:

$$R(3, 3, 3, 17) \ge 4 R(3, 3, 16) - 3 \ge 1253.$$

This improves by **+21** upon the previously implied bound $R(3,3,16) \ge 293$ (from $R(3,15) \ge 74$ via Xu–Xie–Exoo–Radziszowski 2004, and recently reported explicitly by Quantavane) and by **+23** upon the explicit Table XIb entry $291$ of Exoo and Tatarevic (2015) in Radziszowski's Dynamic Survey DS1.

### Construction Summary

On vertex set $\mathbb{Z}_{313}$ ($p = 313$, $4 \cdot 313 = (-35)^2 + 27 \cdot 1^2$, $L = -35$, $(0,0)_3 = 30$):
- **Color 0 ($K_3$-free, degree 52):** $\pm\Delta_1 \pmod{313}$, where $\Delta_1 = \{1, 19, 27, 30, 33, 36, 40, 42, 44, 48, 51, 53, 56, 58, 64, 68, 79, 103, 113, 118, 125, 129, 134, 138, 141, 150\}$.
- **Color 1 ($K_3$-free, degree 52):** $\pm\Delta_2 \pmod{313}$, where $\Delta_2 = \{5, 6, 7, 8, 23, 25, 35, 39, 49, 52, 61, 71, 73, 82, 93, 95, 97, 111, 114, 115, 124, 133, 135, 148, 151, 152\}$.
- **Color 2 ($K_{16}$-free, degree 208, $\omega(G_2) = 15$):** all cubic non-residues $C_1 \cup C_2 = \mathbb{F}_{313}^* \setminus C_0$.

## Repository Structure

- `paper/A_New_Lower_Bound_R3316_314_via_Cubic_Cyclotomy.pdf` — Compiled preprint PDF (5 pages).
- `paper/R3316_314_final.tex` — Self-contained LaTeX source.
- `verification/cleanroom_verify_R3316.py` — Standalone Python 3 verifier for the full $K_{313}$ edge partition (48,828 edges), cubic-residue decomposition, and $K_3$-free property of Colors 0 and 1.
- `verification/cleanroom_verify_omega_313.cpp` — Standalone C++17 dual-algorithm exact clique verifier (Bron–Kerbosch with Tomita pivoting + Tomita MCQ) certifying $\omega(G_2) = 15$ with an explicit $K_{15}$ witness.
- `verification/verify_prop4_table1.py` — Standalone Python 3 / OR-Tools verifier certifying Proposition 4 across all 45 primes $p \equiv 1 \pmod 6$ below 500.
- `verification/verify_table1_cliques.cpp` — Standalone C++17 verifier certifying all 19 exact clique numbers in Table 1.
- `verification/K313_3color_matrix.txt` — Explicit $313 \times 313$ symmetric 3-edge-coloring adjacency matrix.
- `verification/README_and_certificate.txt` — Explicit difference sets and certificate summary.
- `verification/verification_log.txt` — Reference output of all four scripts.

## Quick Verification

```bash
pip install ortools  # only needed for verify_prop4_table1.py

python3 verification/cleanroom_verify_R3316.py
g++ -O3 -std=c++17 -Wall -Wextra verification/cleanroom_verify_omega_313.cpp -o verify_omega_313 && ./verify_omega_313
python3 verification/verify_prop4_table1.py
g++ -O3 -std=c++17 -Wall -Wextra verification/verify_table1_cliques.cpp -o verify_table1_cliques && ./verify_table1_cliques
```

## Citation

```bibtex
@misc{Cao2026R3316,
  author = {Sen Cao},
  title  = {A New Lower Bound $R(3,3,16) \ge 314$ via Cubic Cyclotomy},
  year   = {2026},
  month  = nov,
  doi    = {10.5281/zenodo.24631717},
  url    = {https://doi.org/10.5281/zenodo.24631717}
}
```

## License

- Verification code (`verification/*.py`, `verification/*.cpp`): MIT License (see `LICENSE`).
- Manuscript and data/certificate files (`paper/*`, `verification/*.txt`): CC-BY-4.0.
