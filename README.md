# A New Lower Bound R(3, 3, 16) ≥ 314 via Cubic Cyclotomy

A cyclic three-coloring of the edges of the complete graph on 313 vertices gives the lower bound R(3, 3, 16) ≥ 314.

**Manuscript** [Read the paper](paper/A_New_Lower_Bound_R3316_314_via_Cubic_Cyclotomy.pdf) · [TeX source](paper/R3316_314_final.tex)

**Status** Public preprint · **Archive version** v1 · 2026-11-28

## Problem and prior work

The multicolor Ramsey number R(3, 3, 16) is the smallest order at which every three-coloring forces a triangle in one of the first two colors or a clique on 16 vertices in the third color. The [previous construction yielding 293](https://quantavane.com/achievements/ramsey-numbers/r-3-3-16/) follows from the 4R − 3 construction applied to R(3, 15) ≥ 74.

## Main result

The preprint constructs the coloring over $\mathbb{Z}_{313}$. Two symmetric sum-free parts of the cubic residues give triangle-free color classes. The cubic nonresidues form the third class, whose clique number is 15. The construction raises the lower bound by 21 relative to 293 and gives the four-color consequence R(3, 3, 3, 17) ≥ 1253.

**Scope** The exact Ramsey numbers remain open.

## Reproduce

From the repository root, run the Python coloring verifier and the C++17 clique verifier.

```bash
python3 verification/cleanroom_verify_R3316.py
g++ -O3 -std=c++17 verification/cleanroom_verify_omega_313.cpp -o verify_omega_313
./verify_omega_313
```

The expected result is a valid coloring with two triangle-free classes and a third class of clique number 15. The [coloring matrix](verification/K313_3color_matrix.txt) records the certificate, and the [verification notes](verification/README_and_certificate.txt) describe the checks. The optional table checks use the following commands.

```bash
python3 -m pip install ortools
python3 verification/verify_prop4_table1.py
g++ -O3 -std=c++17 verification/verify_table1_cliques.cpp -o verify_table1_cliques
./verify_table1_cliques
```

## Records and versions

- [Zenodo preprint v1](https://doi.org/10.5281/zenodo.24631717) · `10.5281/zenodo.24631717`
- [Personal research archive](https://qindanan.github.io/Research-Archive/works/ramsey-r3316-314/)

## Citation

Use [CITATION.cff](CITATION.cff) to cite the preprint. Include the commit SHA when citing a specific verification run or implementation.

## License

See [LICENSES.md](LICENSES.md) for the materials covered by each license.
