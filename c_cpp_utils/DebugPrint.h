#pragma once

#include <iostream>
#include <string>
#include <filesystem>
#include <vector>


// ========================================================
// Print functions
// ========================================================
static void PrintFilesInDirectory(const std::string& path)
{
	for (const auto& entry : std::filesystem::directory_iterator(path))
	{
		if (entry.path().extension() == ".obj" || entry.path().extension() == ".mtl")
		{
			std::cout << entry.path().filename().string() << "\n";
		}
	}
}