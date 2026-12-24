#ifndef UTILITIES_HPP
#define UTILITIES_HPP

#pragma once

#include <vector>
#include <iostream>
#include <filesystem>
#include <string>
#include <stdexcept>
#include <fstream>
#include <map>
#include <chrono>

std::vector<std::vector<unsigned int>> transpose(std::vector<std::vector<unsigned int>>& table);

void new_line();
void seperating_line(int size);

std::string find_path(unsigned int variable_counts, unsigned int dataset_number);
void csv_result(std::map<unsigned int, double> res);

// Function creates the duration benchmark results in a csv file:
void creates_benchmark_results(std::string file_name);

// Function to test the algorithm works properly: 
// Takes the variables count and dataset number and prints the assignment:
void solves_an_assignment(unsigned int variables, unsigned int datasets);

#endif