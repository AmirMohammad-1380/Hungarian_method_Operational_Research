#ifndef RESOURCE_READER_HPP
#define RESOURCE_READER_HPP

#pragma once

// Created by CoolSamurai, aka Amirmohammad Pourzahed at 12.17.2026
// This code reads incoming data from csv resouces to a two dimensional vector
// make it ready for Hungarian algortihm.
// *Notice: this is a header, .hpp, file

#include <iostream>
#include <cctype>
#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>

class CSV_Reader
{
private:
	std::string path;
	std::vector<std::vector<unsigned int>> tableau;

	void reads();
public:
	// Constructor
	CSV_Reader(std::string path);

	// Getters:
	std::vector<std::vector<unsigned int>> get_tableau() const;

	// Demonestrations
	void veiw_tableau() const;
};

#endif