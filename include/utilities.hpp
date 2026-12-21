#ifndef UTILITIES_HPP
#define UTILITIES_HPP

#pragma once

#include <vector>
#include <iostream>
#include <filesystem>
#include <string>
#include <stdexcept>

std::vector<std::vector<unsigned int>> transpose(std::vector<std::vector<unsigned int>>& table);

void new_line();
void seperating_line(int size);

std::string find_path(unsigned int variable_counts, unsigned int dataset_number);

#endif