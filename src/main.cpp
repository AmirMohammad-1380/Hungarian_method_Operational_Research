#include "../include/utilities.hpp"

#include <algorithm>
#include <cctype>

int main()
{
	// Program's intro and prompt:
	std::cout << "Hello, Wellcome to Hungaraian solving program\n"
		<< "If you want a full duration benchmark pass -> [b or B] stands for benchmark\n"
		<< "If you want to solve an assignment pass -> [A or a] stands for assignment\n"
		<< "If you want to exit pass -> [E or e] stands for exit\n";

	std::vector<char> valid_answers = { 'A', 'a', 'B', 'b', 'E', 'e' };

	// Takes the User's answer
	char user_answer = ' ';
	std::cin >> user_answer;
	std::cout << std::endl;

	// checks if the user passes a correct prompt:
	bool is_correct = false;
	do
	{
		if (std::find(valid_answers.begin(), valid_answers.end(), user_answer) != valid_answers.end())
		{
			is_correct = true;
		}
		else
		{
			std::cout << "Please enter a valid prompt:\n "
				<< "[B or b] for benchmark\n"
				<< "[A or a] to solve an assignment\n"
				<< "[E or e] to terminate the program and leave\n";

			std::cin >> user_answer;
			std::cout << std::endl;
		}

	} while (!is_correct);

	// solving proccess:
	if (user_answer == 'B' || user_answer == 'b')
	{
		std::string name = "";
		std::cout << "please chose a name for benchmark file\n"
			<< "Notice the name should not begin with a digit!\n"
			<< "Enter name: ";
		std::cin >> name;

		bool is_name_valid = false;
		do
		{
			char first_letter = ' ';
			first_letter = name.front();

			// checks if the given name does not begin with a digit or user passes an empty string:
			if (!std::isdigit(static_cast<int>(first_letter))
				&& !name.empty()) 
			{
				is_name_valid = true;
			}
			else
			{
				std::cout << "Please enter a valid name\n"
					<< "Notice: name should not begin with a digit nor empty.\n";

				std::cin >> name;
				std::cout << "\n";
			}
		} while (!is_name_valid);

		// Creates the benchmark by calling the: creates_benchmark_results()
		// It takes a name for the result file that will be stored in /result directory
		creates_benchmark_results(name);
	}
	else if (user_answer == 'A' || user_answer == 'a')
	{
		unsigned int variables = 0; 
		unsigned int dataset_num = 0;

		std::cout << "To solve an assignment visit the datasets at the following location.\n"
			<< "-> resources -> Hungarian_Benchmark_Datasets\n"
			<< "and pass the variables count and dataset number based on the problem you've chosed.\n"
			<< "Notice: variables count: [5 to 100]\n"
			<< "Notice: dataset numbers: [1 to 20]\n\n";

		std::string var, num = "";
		bool is_var_valid = false;
		bool is_num_valid = false;

		// takes the variables count:
		std::cout << "Enter variables count: ";
		std::cin >> var;
		std::cout << "\n";

		// checks for proper variables count entry:
		while (true)
		{
			// checks if the user input of variables count is correct:
			bool is_var_number = !var.empty() && std::all_of(
				var.begin(),
				var.end(),
				[](unsigned char c) { return std::isdigit(c); }
			);
			// if the var is a number:
			if (is_var_number)
			{
				// converts the var into a unsigned integer:
				variables = std::stoul(var);

				// checks if the user's variable is in the accepted bondary: [5 to 100]
				if (variables >= 5 && variables <= 100)
				{
					// validation passed:
					break;
				}
				
				// if not:
				std::cout << "invalid variables count."
					<< "enter an unsigned integer in [5 to 100]: ";

				std::cin >> var;
				std::cout << "\n";
			}
			// if it's not a number, or contains non-digits character:
			std::cout << "Invalid variable number -> Enter only digits: ";
			std::cin >> var;
			std::cout << "\n";
		}

		// takes the dataset number:
		std::cout << "Enter dataset number: ";
		std::cin >> num;
		std::cout << "\n";
		
		// checks for proper dataset entry:
		while (true)
		{
			bool is_num_number = !num.empty() && std::all_of(
				num.begin(),
				num.end(),
				[](unsigned char c) {return std::isdigit(c);}
			);

			// checks if the dataset number is a valid number: contains only digits:
			if (is_num_number)
			{
				// converts the num into a unsigned integer:
				dataset_num = std::stoul(num);

				if (dataset_num >= 1 && dataset_num <= 20)
				{
					// validation passed:
					break;
				}
				
				// if not:
				std::cout << "invalid datasets number."
					<< "enter an unsigned integer in [1 to 20]: ";

				std::cin >> num;
				std::cout << "\n";
			}
			// if it's not only digits: contains non-digit characters:
			std::cout << "Invalid dataset number -> Enter only digits: ";
			std::cin >> num;
			std::cout << "\n";
		}

		// you can also path variables count and the dataset number to solve an assignment
		// existed in the resources/Hungarian_Benchmark_Datasets
		// be aware to pass variable counts in 5-100 and datasets number in 1-20 unsigned integers.
		solves_an_assignment(variables, dataset_num);
	}
	else // user_answer is 'e' of 'E'
	{
		std::cout << "The Program Ended by user's command ...\n";
		return 0;
	}
	
	return 0;
}