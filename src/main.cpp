#include "../include/resource_reader.hpp"
#include "../include/hungarian_solver.hpp"
#include "../include/utilities.hpp"

#include <chrono>
#include <map>

int main()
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

			std::cout << "Reading path starts\n";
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
			std::cout << "Reading path ends\n";


			std::cout << "Extracting tableau starts\n";
			// put raw data into a tableau
			CSV_Reader tableau(path);
			std::cout << "Extracting tableau ends\n";

			/* Solving proccess begins here */
			// marks the begging time to calucalte the time elapsed
			auto clock_starts = std::chrono::high_resolution_clock::now();

			std::cout << "Solving tableau starts\n";
			// the algorithm starts here:
			Hungarian_solver solver(tableau);
			std::cout << "Solving tableau starts\n";

			// marks the ending time point
			auto clock_stops = std::chrono::high_resolution_clock::now();

			// calculates the time elapsed
			std::chrono::duration<double, std::milli> elapsed = clock_stops - clock_starts;

			// adds the calculated time:
			durations.push_back(elapsed.count());

			/* Shows the results */
			// Prints the time used to solve the problem:
			std::cout << "[variables count =  " << variables
				<< "] -> [Dataset number = " << dataset_number
				<< "] -> [Estimated time]: "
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
		csv_result(time_used_to_solve);
	}
	catch (const std::exception& e)
	{
		std::cerr << "[Error]: " << e.what() << std::endl;
	}

	return 0;
}