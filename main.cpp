#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include "StarkMatrix.h"

void readvector(std::vector<std::string> v) {
	int v_size = v.size();
	for (int i{};i <= v_size - 1;i++) {
		std::cout << "\n" << v.at(i) << std::endl;
	}
}

int main() {


	std::string filename;
	std::ifstream input_file;
	std::vector<std::string> vectorfile;
	std::cout << "Hello! I'm EDITH, Tony Stark's personal assistant. My master has informed me that you would like to know more about the Marvel Multiverse and the various relationships between its characters, however, he did a horrible job in explaining which files I should access to obtain MCU History. Perhaps he explained it to you? (sometimes he plays these bad tricks on me; in the name of public safety, he insists - after all, it would be bad if our secrets ended up in the hands of Thanos).\n";
	std::cout << "\nPlease insert the name of the file: ";
	std::cin >> filename;
	input_file.open(filename);

	
	while (!input_file.is_open()) {
		std::cout << "Sorry, but the file " << filename << " does not exist in my database.Please try again: ";
		filename = "";
		std::cin >> filename;
		input_file.open(filename);
	}

	while (!input_file.eof()) {
		std::string line;
		getline(input_file, line);
		if (line != "") {
			vectorfile.push_back(line);
		}
	}

	int option{};
	std::string answer{};
	std::cout << "\nYes, yes! That's the file. It even has a TVA stamp. What would you like me to do with it now?\n";
	std::cout << "Option 1: Read File.\nOption 2: Convert it into Stark Matrix Form.\nYour choice: ";
	std::cin >> option;
	while (option != 1 and option != 2) {
		std::cout << "Invalid Option. Try again: ";
		std::cin >> option;
	}
	if (option == 1) {
		std::cout << "Well, I wouldn't recommend this option because it might be unintelligible, but here we go: \n";
		readvector(vectorfile);
		std::cout << "\nI could help you understand this better if you just let me convert this into Stark Matrix Form. Do you wish to proceed? (YES/NO) ";
		std::cin >> answer;
	}

	while (answer != "YES" and answer != "NO" and option != 2) {
		std::cout << "Sorry, but I don't understand you. Would you be kind enough as to repeat what you were saying? (YES/NO) ";
		std::cin >> answer;
		std::cout << std::endl;
	}

	if (answer == "NO") {
		std::cout << "Goodbye then!";
		return 0;
	}

	if (option == 2 or answer == "YES") {
		StarkMatrix matrixfile(vectorfile);
		std::cout << "Great! The file has been successfully converted into Stark Matrix Form. Please be mindful that the Stark Matrix Form is based on Network Theory, so a basic knowledge in it is expected for you to understand what I am going to say from now on. But of course Mr. Stark must have told you this. Would you like me to:\n";
		std::cout << "A)Output adjacency matrix.\n";
		std::cout << "B)Output general properties of the matrix.\n";
		std::cout << "C)Output general properties of each individual node.\n";
		std::cout << "D)Output csv files for Excel Analysis.\n";
		std::cout << "E)All of the above.\n";
		std::cout << "Your answer: ";

		char selection{};

		std::cin >> selection;

		while (selection != 'A' and selection != 'B' and selection != 'C' and selection != 'D' and selection != 'E') {
			std::cout << "I must be malfunctioning. Please repeat: ";
			std::cin >> selection;
		}

		switch (selection) {
		case 'A':
			matrixfile.print_adjmatrix();
			break;
		case 'B':
			matrixfile.properties();
			break;
		case 'C':
			matrixfile.print_nodes();
			break;
		case 'D':
			matrixfile.file_output();
			break;
		case 'E':
			matrixfile.all_output();
			break;
		}
	}


	std::cout << "\n\n\nI am delighted to have been able to be of your assistance. Happy studies!\n\n\n";
	input_file.close();
	return 0;
}

