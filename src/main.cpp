#include "../include/resource_reader.hpp"
#include "../include/hungarian_solver.hpp"

#include <chrono>

int main()
{
	/* Reads data from file */

	// takes the path and location of the resource file
	std::string path = "";
	try { path = find_path(10, 20); }
	catch (const std::exception& e)
	{
		std::cerr << "[Error]: " << e.what() << std::endl;
	}
	
	// put raw data into a tableau
	CSV_Reader tableau(path);

	// shows the initial tableau
	tableau.veiw_tableau();


	/* Solving proccess begins here */

	// takes the begging time to calucalte the time elapsed
	auto clock_starts = std::chrono::high_resolution_clock::now();

	// the algorithm starts here:
	std::cout << "Starting solver..." << std::endl;
	Hungarian_solver solver(tableau);
	std::cout << "Solver finished!" << std::endl;

	// takse the ending time point
	auto clock_stops = std::chrono::high_resolution_clock::now();

	// calculates the time elapsed
	std::chrono::duration<double, std::milli> elapsed = clock_stops - clock_starts;

	/* Shows the results */

	// Prints the assignments
	solver.view_allocation();
	new_line();

	// Prints the time used to solve the problem:
	std::cout << "Estimated time: " << elapsed.count() << " ms";
	new_line();

	return 0;
}