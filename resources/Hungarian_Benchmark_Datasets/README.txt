Hungarian Algorithm Benchmark Dataset

Structure:
  n_005/ through n_100/ (one folder per matrix size)
  Each folder contains 20 CSV samples named assignment_nNN_caseSS.csv.

Specifications:
- Matrix sizes: every integer size from 5x5 through 100x100 (increment 1)
- Samples per size: 20
- Total CSV files: 1,920 (96 sizes x 20 samples)
- Format: plain numeric square matrices; no headers, row labels, or column labels
- Costs: integer values from 1 through 999, inclusive
- Reproducibility: Python random seed 20261224
- manifest.csv lists each file and its dimensions.

Each CSV contains exactly n rows and n comma-separated integer values.
