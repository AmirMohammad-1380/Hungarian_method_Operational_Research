# Hungarian Method Benchmark Datasets

- 220 square assignment-cost matrices: 20 instances for each size from 5x5 to 15x15.
- Integer costs are uniformly generated in [1, 1000].
- All instances are minimization problems.
- Each CSV contains only numeric values, with no header row or labels.
- C[i][j] is the cost of assigning agent i to task j.
- `manifest.csv` lists dimensions, cost range, and reproducible random seed.

## Benchmarking recommendations
1. Build in Release mode for performance measurements; use the same compiler and settings for every run.
2. Time the algorithm separately from CSV loading and console output. If end-to-end time is also interesting, report it as a separate measurement.
3. Run each instance repeatedly (for example, 30 repetitions) and report median and mean.
4. Group results by matrix size and plot size n against execution time.
5. Verify every result uses each row and column exactly once, then calculate its total assignment cost.
6. Use the same datasets and conditions when comparing algorithms.

These are synthetic random benchmark instances, not real-world data. The manifest seeds make every instance reproducible.
