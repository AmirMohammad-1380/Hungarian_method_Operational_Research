#include "../include/utilities.hpp"

std::vector<std::vector<unsigned int>> transpose(std::vector<std::vector<unsigned int>>& table)
{
	// if the tableau is not empty
	if (table.empty()) { return {}; }

	std::vector<std::vector<unsigned int>> result(table[0].size(), std::vector<unsigned int>(table.size()));

	for (size_t i = 0; i < table.size(); i++)
	{
		for (size_t j = 0; j < table[0].size(); j++)
		{
			result[j][i] = table[i][j];
		}
	}
	return result;
}
void new_line() { std::cout << std::endl; }
void seperating_line(int size)
{
	for (int i = 0; i < size; i++)
	{
		std::cout << '+';
	}
	new_line();
}

// returns the path
std::string find_path(unsigned int variable_counts, unsigned int dataset_number)
{
	// handle if the number of variable count is not supported: 5-15
	if (variable_counts < 5 || variable_counts > 15)
	{
		throw std::runtime_error("[utilities.cpp] -> [line 43]: please enter a valid variable count: 5-15 are acceptable.");
	}

	// handle if the number of datasets is not supported: 1-20
	if (dataset_number < 1 || dataset_number > 20)
	{
		throw std::runtime_error("[utilities.cpp] -> [line 50]: please enter existing dataset's number: 1-20 are acceptable");
	}

	namespace fs = std::filesystem;

	// takes the curretn path, working diractory: ${ProjectDir}
	fs::path path = fs::current_path();

	// check if the filesystem successfully took the the path:
	if (!fs::exists(path))
	{
		throw std::runtime_error("[utilities.cpp] -> [line 57]: couldn't find the working directory!");
	}

	path /= "resources/hungarian_datasets";
	path /= "n_" + std::to_string(variable_counts);

	if (variable_counts < 10)
	{
		if (dataset_number < 10)
		{
			path /= "assignment_n0" +
				std::to_string(variable_counts) +
				"_case0" +
				std::to_string(dataset_number) +
				".csv";
		}
		else
		{
			path /= "assignment_n0" +
				std::to_string(variable_counts) +
				"_case" +
				std::to_string(dataset_number) +
				".csv";
		}
	}
	else
	{
		if (dataset_number < 10)
		{
			path /= "assignment_n" +
				std::to_string(variable_counts) +
				"_case0" +
				std::to_string(dataset_number) +
				".csv";
		}
		else
		{
			path /= "assignment_n" +
				std::to_string(variable_counts) +
				"_case" +
				std::to_string(dataset_number) +
				".csv";
		}
	}

	return path.string();
}