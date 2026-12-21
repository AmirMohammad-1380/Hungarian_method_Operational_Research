// Created by CoolSamurai, aka Amirmohammad Pourzahed at 12.17.2026
// This code reads incoming data from csv resouces to a two dimensional vector
// make it ready for Hungarian algortihm.
// *Notice: this is a implementaion, .hpp, file

#include "../include/resource_reader.hpp"

// Constructors
CSV_Reader::CSV_Reader(std::string path) : path(std::move(path)) { reads(); }

// Getters
std::vector<std::vector<unsigned int>> CSV_Reader::get_tableau() const { return tableau; }

// Implementation of reads() function:
void CSV_Reader::reads()
{
	try 
	{
		std::ifstream file(path);

		// If the file oppening operation somehow fails.
		if (!file.is_open()) { throw std::runtime_error("[resource_reader.cpp] -> [line 25] -> coudln't open the csv file."); }

		std::string line;

		while (std::getline(file, line))
		{
			std::string word;  
			std::vector<unsigned int> row;
			for (const auto& character : line)
			{

				// skips the ',': seperates the words
				if (character == ',') 
				{ 
					row.push_back(std::stoul(word));
					word.clear();
					continue; 
				}

				// skips and runs into an error for file containing non-digits
				if (!std::isdigit(static_cast<unsigned char>(character)))
				{
					tableau.clear();
					throw std::runtime_error("[resource_reader.cpp] -> [line 37] -> the csv file contains non-digits.");
				}
				word.push_back(character);
			}
			row.push_back(std::stoul(word)); // stores the last word in the row

			tableau.push_back(row);
			row.clear();
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
	}
}

void CSV_Reader::veiw_tableau() const
{
	for (const auto& row : tableau)
	{
		for (const auto& cell : row)
		{
			std::cout << cell << " ";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
}