// ProjectTwo.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <algorithm>

struct Course {  // stores information about a course
	std::string number;
	std::string title;
	std::vector<std::string> prerequisites;
};

int main() {
	std::unordered_map<std::string, Course> courses;
	bool courseLoaded = false;

	
	std::string choice;

	do {
		std::cout << "\n1. Load Courses\n";
		std::cout << "2. Print course list\n";
		std::cout << "3. Print a course\n";
		std::cout << "9. Exit\n";
		std::cout << "Enter your choice: ";
		std::getline(std::cin, choice);

		if (choice == "1") {
			std::string filename;
			std::cout << "Enter the course file name: ";
			std::getline(std::cin, filename);

			std::ifstream file(filename);

			if (!file) {
				std::cout << "Could not open file: " << filename << "\n";
			}
			else {
				courses.clear(); // replace existing courses with new ones
				std::string line;
				int lineCount = 0;

				while (std::getline(file, line)) { // reads the file line by line
					lineCount++;
					std::istringstream iss(line);
					std::string courseNumber, courseTitle, prereq;

					if (!std::getline(iss, courseNumber, ',') ||
						!std::getline(iss, courseTitle, ',') ||
						courseNumber.empty() || courseTitle.empty()) {
						std::cout << "Error: Invalid format in line " << lineCount << "\n";
						continue;
					}
					Course course;
					course.number = courseNumber;
					course.title = courseTitle;

					while (std::getline(iss, prereq, ',')) {
						if (!prereq.empty()) {
							course.prerequisites.push_back(prereq);
						}
					}
					courses[course.number] = course;
				}

				courseLoaded = !courses.empty();
				std::cout << "Loaded " << courses.size() << " courses.\n";
			}
		}
		else if (choice == "2") {
			if (!courseLoaded) {
				std::cout << "Load courses first.\n";
			}
			else {
				std::vector<std::string> numbers;

				for (const auto& pair : courses) {
					numbers.push_back(pair.first);
				}
				std::sort(numbers.begin(), numbers.end()); // soret the course numbers in ascending order
				for (const auto& number : numbers) {
					const Course& course = courses.at(number);
					std::cout << "Course: " << course.number << " - " << course.title << "\n";
				}
			}
		}
		else if (choice == "3") {
			if (!courseLoaded) {
				std::cout << "Load courses first.\n";
			}

			else {
				std::string courseNumber;
				std::cout << "Enter the course number: ";
				std::getline(std::cin, courseNumber);

				auto it = courses.find(courseNumber);

				if (it == courses.end()) {
					std::cout << "Course not found.\n";
				}
				else {
					std::cout << "Course: " << it->second.number << " - " << it->second.title << "\n";

					if (it->second.prerequisites.empty()) {
						std::cout << "Prerequisites: None\n";
					}
					else {
						std::cout << "Prerequisites:\n";
						for (const auto& prereqNumber : it->second.prerequisites) { // look up each prerequisite course and print its title
							auto prereqIt = courses.find(prereqNumber);
							std::cout << "  " << prereqNumber;
							if (prereqIt != courses.end()) {
								std::cout << " - " << prereqIt->second.title;
							}
							std::cout << "\n";
						}
					}
				}
			}
		}
		else if (choice != "9") {
			std::cout << "Invalid choice. Enter 1, 2, 3, or 9.\n";
		}
	} while (choice != "9");

	return 0;
	} 