#include "../include/utilities.hpp"
#include "../include/resource_reader.hpp"
#include "../include/hungarian_solver.hpp"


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
void csv_result(std::map<unsigned int, double> res, std::string csv_file_name)
{
	// creates a directory named result
	std::filesystem::path directory = "result";
	std::filesystem::create_directories(directory);

	// Creates the csv file named hungarian_benchmark_time_usage.csv
	std::string file_name = csv_file_name + ".csv";
	std::ofstream csv_file(directory / file_name);
	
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

// the Function creates the duration benchmark results in a csv file at /result directory
void creates_benchmark_results(std::string file_name)
{
	/* Reads data from file */

	std::map<unsigned int, double> time_used_to_solve = {};
	std::vector<double> durations = {};

	for (unsigned int variables = 5; variables <= 100; ++variables)
	{
		for (unsigned int dataset_number = 1; dataset_number <= 20; ++dataset_number)
		{
			// test
			if (variables == 6 && dataset_number == 14) { continue; }

			// takes the path and location of the resource file
			std::string path = "";
			try
			{
				path = find_path(variables, dataset_number);
			}
			catch (const std::exception& e)
			{
				std::cerr << "[Error]: " << e.what() << std::endl;
			}

			// put raw data into a tableau
			CSV_Reader tableau(path);

			/* Solving proccess begins here */
			// marks the begging time to calucalte the time elapsed
			auto clock_starts = std::chrono::high_resolution_clock::now();

			// the algorithm starts here:
			Hungarian_solver solver(tableau);

			// marks the ending time point
			auto clock_stops = std::chrono::high_resolution_clock::now();

			// calculates the time elapsed
			std::chrono::duration<double, std::milli> elapsed = clock_stops - clock_starts;

			// adds the calculated time:
			durations.push_back(elapsed.count());

			/* Shows the results */
			// Prints the time used to solve the problem:
			std::cout << "[variables = " << variables
				<< "] -> [Dataset = " << dataset_number
				<< "] -> [solved in]: "
				<< elapsed.count() << " ms\n";
		}

		// calculates the average time of each set of data:
		double average = 0;
		double sum = 0;
		for (const auto& cell : durations)
		{
			sum += cell;
		}
		average = sum / durations.size();

		// Adds the result in the dictionary:
		time_used_to_solve[variables] = average;

		// clears the durations vector for the next set of data:
		durations.clear();
	}

	// Generating a csv file and add the data into it
	try
	{
		csv_result(time_used_to_solve, file_name);
	}
	catch (const std::exception& e)
	{
		std::cerr << "[Error]: " << e.what() << std::endl;
	}
}

// Function to test the algorithm works properly: 
// Takes the variables count and dataset number and prints the assignment:
void solves_an_assignment(unsigned int variables, unsigned int datasets_num)
{
	std::string path = "";
	try
	{
		path = find_path(variables, datasets_num);
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
	}

	// Reads the tableau into a operatable matrix:
	CSV_Reader tableau(path);

	// Creates an agent to solve
	// Notice: while creation of agent it solves the assignment.
	Hungarian_solver solver_agent(tableau);

	// Shows the initail tableau:
	tableau.get_tableau();
	std::cout << std::endl;

	// Shows the final optimized tableau:
	solver_agent.view_tableau();
	std::cout << std::endl;

	// Shows the assignments;
	solver_agent.view_allocation();
}