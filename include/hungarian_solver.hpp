#ifndef HUNGARIAN_SOLVER_HPP
#define HUNGARIAN_SOLVER_HPP

#pragma once

// Created by CoolSamurai, aka Amirmohammad Pourzahed at 12.17.2026
// The following takes a allocation tableau as input and solves the allocation problem
// via the famous Hungarian algorithm.
// *Notice: this is a header, .hpp, file

#include "utilities.hpp"
#include "resource_reader.hpp"

#include <vector>
#include <unordered_map>
#include <functional>
#include <limits>

using zero_position = std::pair<std::size_t, std::size_t>; // row, column indecies

class Hungarian_solver
{
private:
	std::vector<std::vector<unsigned int>> tableau;
	std::vector<int> tablea_dimensions;
	std::unordered_map<unsigned int, unsigned int> final_allocation;
public:
	// Constructor:
	Hungarian_solver(CSV_Reader& tableau);

	// Getters:
	std::unordered_map<unsigned int, unsigned int> get_final_allocation() const;

	// Behaviors:
	void solver();
	void hungarian_row_reduction();
	void hungarian_column_reduction();
	bool independent_zeroes();
	void finds_minimum_marking_lines_cover_zeroes();
	std::vector<std::vector<bool>> biparties();

	// demonstration and test only:
	void view_tableau();
	void view_allocation();
};

#endif