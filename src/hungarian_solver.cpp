// Created by CoolSamurai, aka Amirmohammad Pourzahed at 12.17.2026
// The following takes a allocation tableau as input and solves the allocation problem
// via the famous Hungarian algorithm.
// *Notice: this is a implementaion, .cpp, file

#include "../include/hungarian_solver.hpp"

// Constructor:
Hungarian_solver::Hungarian_solver(CSV_Reader& tableau) : tableau(tableau.get_tableau()) { solver(); }

// Geeters:
std::unordered_map<unsigned int, unsigned int> Hungarian_solver::get_final_allocation() const { return final_allocation; }

// Behaviors:
void Hungarian_solver::hungarian_row_reduction()
{
	// does the pivot operation for each row
	for (auto& row : tableau)
	{
		// finds the minimu cell, pivot cell:
		unsigned int pivot_cell = std::numeric_limits<unsigned int>::max();
		for (const auto& cell : row)
		{
			if (cell < pivot_cell) { pivot_cell = cell; }
		}

		for (auto& cell : row) { cell -= pivot_cell; }
	}

	// does the pivot operation on columns
	
}
void Hungarian_solver::hungarian_column_reduction()
{
	/* to prevent duplicated code, we first transpose the tableau
	   then call the hungarian_row_reduction() and to get the original tableau
	   we transpose it again.
	   idea: columns in A transposed = rows of A. if A is a matrix */

	tableau = transpose(tableau);
	hungarian_row_reduction();
	tableau = transpose(tableau);
}
std::vector<std::vector<bool>> Hungarian_solver::biparties()
{
	// check if the tableau is not empty:
	if (tableau.empty() || tableau[0].empty())
	{
		return {};
	}

	// represent if there's a zero at i and j position of a given matrix:
	const std::size_t rows = tableau.size();
	const std::size_t cols = tableau[0].size();
	std::vector<std::vector<bool>> zero_biparty(rows, std::vector<bool>(cols, false));

	for (size_t i = 0; i < rows; i++)
	{
		for (size_t j = 0; j < cols; j++)
		{
			if (tableau[i][j] == 0)
			{
				zero_biparty[i][j] = true;
			}
		}
	}
	return zero_biparty;
}
bool Hungarian_solver::independent_zeroes()
{
	// Creates the biparties to determine the zeroes locations:
	std::vector<std::vector<bool>> zeroes_location = biparties();

	if (zeroes_location.empty())
	{
		// Here's where the recursion stops!
		return true;
	}


	const std::size_t rows = zeroes_location.size();
	const std::size_t cols = zeroes_location[0].size();
	std::vector<int> matched(cols, -1);

	std::function<bool(int, std::vector<bool>&)> dfs =
		[&](int row, std::vector<bool>& visited) -> bool
		{
			for (std::size_t col = 0; col < cols; ++col)
			{
				if (!zeroes_location[row][col] || visited[col]) { continue; }

				visited[col] = true;

				if (matched[col] == -1 || dfs(matched[col], visited))
				{
					matched[col] = row;
					return true;
				}
			}

			return false;
		};

	std::size_t matching_count = 0;
	for (std::size_t row = 0; row < rows; ++row)
	{
		std::vector<bool> visited(cols, false);

		if (dfs(row, visited))
		{
			++matching_count;
		}
	}

	final_allocation.clear();

	for (std::size_t col = 0; col < cols; ++col)
	{
		if (matched[col] != -1)
		{
			final_allocation[matched[col]] = col;
		}
	}

	return matching_count == rows;
}
void Hungarian_solver::finds_minimum_marking_lines_cover_zeroes()
{
	const auto zero_allocation = biparties();

	if (zero_allocation.empty()) { return; }

	const std::size_t rows = zero_allocation.size();
	const std::size_t cols = zero_allocation[0].size();

	// Stores each row and columns are marked:
	std::vector<bool> row_marked(rows, false);
	std::vector<bool> col_marked(cols, false);

	// Reverse matching: column -> matched row:
	std::vector<int> matched_row(cols, -1);

	// Records each rows have already an assigned column:
	std::vector<bool> row_matched(rows, false);

	for (const auto& [row, col] : final_allocation)
	{
		matched_row[col] = static_cast<int>(row);
		row_matched[row] = true;
	}

	// Step-1: marks all the unmatched rows:
	for (std::size_t row = 0; row < rows; ++row)
	{
		if (!row_matched[row])
		{
			row_marked[row] = true;
		}
	}

	// Step 2 & 3: follows the alternatig path:
	bool changed = true;
	while (changed)
	{
		changed = false;

		for (std::size_t row = 0; row < rows; ++row)
		{
			if (!row_marked[row]) { continue; }

			for (std::size_t col = 0; col < cols; ++col)
			{
				if (zero_allocation[row][col] && !col_marked[col])
				{
					col_marked[col] = true;
					changed = true;
				}
			}
		}

		// From marked columns -> mark the matched_rows
		for (std::size_t col = 0; col < cols; ++col)
		{
			if (!col_marked[col]) { continue; }

			int row = matched_row[col];

			if (row != -1 && !row_marked[row])
			{
				row_marked[row] = true;
				changed = true;
			}
		}
	}

	// Step 4: determine the minimum covering line:
	std::vector<bool> row_covered(rows, false);
	std::vector<bool> col_covered = col_marked;

	// Horizontal lines go through unmarked rows:
	for (std::size_t row = 0; row < rows; ++row)
	{
		row_covered[row] = !row_marked[row];
	}

	// Finds minimum uncovered value:
	unsigned int minimum_uncovered_value = std::numeric_limits<unsigned int>::max();

	for (std::size_t row = 0; row < rows; ++row)
	{
		if (row_covered[row]) { continue; }

		for (std::size_t col = 0; col < cols; ++col)
		{
			if (col_covered[col]) { continue; }

			minimum_uncovered_value = std::min(minimum_uncovered_value, tableau[row][col]);
		}
	}

	// Handles potential bugs: [Debug only]
	if (minimum_uncovered_value == std::numeric_limits<unsigned int>::max())
	{
		throw std::runtime_error("[hungarian_solver.c.pp] -> [Line 224]: couldn't fine minimum uncovered value!");
	}

	// Step 6: Adjust the tableau:
	for (std::size_t row = 0; row < rows; ++row)
	{
		for (std::size_t col = 0; col < cols; ++col)
		{
			// Intersection of covering lines:
			if (row_covered[row] && col_covered[col])
			{
				tableau[row][col] += minimum_uncovered_value;
			}

			// uncoverd values, aka cells:
			else if (!row_covered[row] && !col_covered[col])
			{
				tableau[row][col] -= minimum_uncovered_value;
			}

			// others will remain as what they are:
		}
	}


	

	///* the match is not perfect: */
	//const auto zeroes_allocation = biparties();
	//const std::size_t rows = zeroes_allocation.size();
	//const std::size_t cols = zeroes_allocation[0].size();

	//// Finds row covered:
	//std::vector<bool> row_covered(rows, false); // rows marked by horizontal lines
	//std::vector<bool> col_covered(cols, false); // columns marked by vetrtical lines

	//// the columns/jobs assigned to a worker:
	//for (const auto& [row, col] : final_allocation)
	//{
	//	col_covered[col] = true;
	//}


	//// mark unmatched rows/worker without a job:
	//for (std::size_t col = 0; col < cols; ++col)
	//{
	//	if (col_covered[col]) { continue; }

	//	for (std::size_t row = 0; row < rows; ++row)
	//	{
	//		if (zeroes_allocation[row][col])
	//		{
	//			row_covered[row] = true;
	//		}
	//	}
	//}

	//// finds the minimum of uncovered:
	//unsigned int min_uncovered_value = std::numeric_limits<unsigned int>::max();
	//for (std::size_t i = 0; i < rows; ++i)
	//{
	//	if (row_covered[i]) { continue; }

	//	for (std::size_t j = 0; j < cols; ++j)
	//	{
	//		if (col_covered[j]) { continue; }

	//		min_uncovered_value = std::min(min_uncovered_value, tableau[i][j]);
	//	}
	//}

	//// Adjust the tableau with min uncovered value
	//for (std::size_t i = 0; i < rows; ++i)
	//{
	//	for (std::size_t j = 0; j < cols; ++j)
	//	{
	//		if (row_covered[i] && col_covered[j]) { tableau[i][j] += min_uncovered_value; }

	//		else if (!row_covered[i] && !col_covered[j]) { tableau[i][j] -= min_uncovered_value; } // no changes

	//	}
	//}
}
void Hungarian_solver::solver()
{
	// initial row and column reduction:
	hungarian_row_reduction();
	hungarian_column_reduction();

	while (true)
	{
		// if there is perfect indepndent zeroes -> finishes the loop optimized answer reached.
		if (independent_zeroes()) { return; }

		finds_minimum_marking_lines_cover_zeroes();
	}
}

// Demonstration and test only:
void Hungarian_solver::view_tableau()
{
	for (const auto& row : tableau)
	{
		for (const auto& cell : row)
		{
			std::cout << cell << " ";
		}
		new_line();
	}
	seperating_line(50);

}
void Hungarian_solver::view_allocation()
{
	std::size_t rows = tableau.size();

	for (std::size_t row = 0; row < rows; ++row)
	{
		std::cout << "work-" << row
			<< " -> person-" << final_allocation[row] 
			<< std::endl;
	}
}