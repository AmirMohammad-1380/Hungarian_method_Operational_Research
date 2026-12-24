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
	if (variable_counts < 5 || variable_counts > 100)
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

	path /= "resources/Hungarian_Benchmark_Datasets";
	

	//assignment_n05_case01.csv
	if (variable_counts < 10)
	{
		path /= "n_00" + std::to_string(variable_counts);
		if (dataset_number < 10)
		{
			path /= "assignment_n0" + std::to_string(variable_counts) +
				"_case0" + std::to_string(dataset_number) + ".csv";
		}
		else
		{
			path /= "assignment_n0" + std::to_string(variable_counts) +
				"_case" + std::to_string(dataset_number) + ".csv";
		}
	}
	else if (variable_counts > 9 && variable_counts < 100)
	{
		path /= "n_0" + std::to_string(variable_counts);
		if (dataset_number < 10)
		{
			path /= "assignment_n" + std::to_string(variable_counts) +
				"_case0" + std::to_string(dataset_number) + ".csv";
		}
		else
		{
			path /= "assignment_n" + std::to_string(variable_counts) +
				"_case" + std::to_string(dataset_number) + ".csv";
		}
	}
	else
	{
		path /= "n_" + std::to_string(variable_counts);
		if (dataset_number < 10)
		{
			path /= "assignment_n" + std::to_string(variable_counts) +
				"_case0" + std::to_string(dataset_number) + ".csv";
		}
		else
		{
			path /= "assignment_n" + std::to_string(variable_counts) +
				"_case" + std::to_string(dataset_number) + ".csv";
		}
	}
	

	return path.string();
}

// generates the average time consumptions into a csv file
void csv_result(std::map<unsigned int, double> res)
{
	// creates a directory named result
	std::filesystem::path directory = "../result";
	std::filesystem::create_directories(directory);

	// Creates the csv file named hungarian_benchmark_time_usage.csv
	std::ofstream csv_file(directory / "hungarian_benchmark_time_usage.csv");
	
	// Checks if the file has been successfully created:
	if (!csv_file.is_open())
	{
		throw std::runtime_error("[utilities.cpp] -> [Line 119]: could'n create the csv file!");
	}

	// Generates the headers:
	csv_file << "variables_count,average_solving_duration\n";

	// Adds the data:
	for (const auto& cell : res)
	{
		csv_file << cell.first << ","
			<< cell.second << "\n";
	}

	// closes the file:
	csv_file.close();
}