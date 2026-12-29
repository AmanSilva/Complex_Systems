#include "StarkMatrix.h"

StarkMatrix::StarkMatrix()
{
}

StarkMatrix::StarkMatrix(std::vector<std::string> v)
{
	initializeid(v);
	setrelationships(v);
	cleanrelations();
	setadjmatrix();
}

StarkMatrix::~StarkMatrix()
{
}

void StarkMatrix::initializeid(std::vector<std::string> v)
{
	for (std::string s : v) {
		int start = s.find('"');
		int finish{};

		std::string temp1{};
		std::string temp2{};
		std::vector<int> relation_vector{};
		std::vector<int> dummy_stack{};

		if (start != std::string::npos) {
			finish = s.find('"', start + 1);
			std::string temp1 = s.substr(start + 1, finish - start - 1);
			temp1 = purged_string(temp1);
			if (isDuplicate(temp1) == false and temp1.length() >= 1) {
				id_list.push_back(temp1);
				relations.push_back(dummy_stack);
			}

			start = finish;
		}

		while (start != std::string::npos) {
			finish = s.find('"', start + 1);
			std::string temp2 = s.substr(start + 1, finish - start - 1);
			temp2 = purged_string(temp2);
			if (isDuplicate(temp2) == false and temp2.length() >= 1) {
				id_list.push_back(temp2);
				relations.push_back(dummy_stack);

			}

			relation_vector.push_back(findid(temp2));



			/*
			for (int i : relations.at(findid(temp1))) {

			}

			*/
			start = finish;
		}



	}
}


void StarkMatrix::setrelationships(std::vector<std::string> v)
{

	for (std::string s : v) {
		for (std::string temp1 : id_list) {
			if (s.find(temp1) != std::string::npos) {
				s.erase(s.find(temp1),temp1.length());
				for (std::string temp2 : id_list) {
					if (s.find(temp2) != std::string::npos) {
						relations.at(findid(temp1)).push_back(findid(temp2));
						relations.at(findid(temp2)).push_back(findid(temp1));
					}
				}
			}
		}
	}
}

void StarkMatrix::cleanrelations()
{
	for (int i{};i <= relations.size() - 1;i++) {
		for (int j{}; j <= relations.at(i).size() - 1;j++) {
			int k = j + 1;
			while (k <= relations.at(i).size() - 1) {
				if (relations.at(i).at(k) == relations.at(i).at(j)) {
					relations.at(i).erase(relations.at(i).begin() + k);
				}
				else {
					k++;
				}
				
			}
		}
	}
}

void StarkMatrix::setadjmatrix()
{
	adjmatrix.resize(id_list.size());
	for (int i{};i <= adjmatrix.size() - 1;i++) {
		adjmatrix.at(i).resize(id_list.size(),0);
	}

	for (int i{};i <= adjmatrix.size() - 1;i++) {
		for (int j{};j <= adjmatrix.size() - 1;j++) {
			if (isRelation(i, j) == true) {
				adjmatrix.at(i).at(j) = 1;
			}
		}
	}
}

void StarkMatrix::print(std::vector<std::vector<int>> v)
{
	for (std::vector<int> w : v) {
		for (int i : w) {
			std::cout << i << "--";
		}
		std::cout << std::endl;
	}
}


void StarkMatrix::properties()
{
	std::cout << "Number of nodes: " << n_nodes() << std::endl;
	std::cout << "Number of links: " << n_links() << std::endl;
	std::cout << "Average degree: " << average_degree() << std::endl;
	std::cout << "Average Clustering Coefficient: " << average_clustering_coefficient() << std::endl;
	std::cout << "Mean Value of all Average Nearest Neighbor Degrees: " << average_nearest_degree() << std::endl;

}

bool StarkMatrix::isDuplicate(std::string s)
{
	for (std::string i : id_list) {
		if (s == i) {
			return true;
		}
	}
	return false;
}

bool StarkMatrix::isRelation(int i, int j)
{
	for (int n : relations.at(i)) {
		if (n == j) {
			return true;
		}
	}

	return false;
}

int StarkMatrix::findid(std::string s)
{
	std::string i_string{};
	for (int i{};i <= id_list.size() - 1;i++) {
		if (s == id_list.at(i)) {
			return i;
		}
	}
	return -1;
}

std::string StarkMatrix::purged_string(std::string s)
{
	std::string newString{};
	newString = s;
	while (newString.length() > 1 and isalpha(newString.at(newString.length() - 1)) == 0)
		newString.erase(newString.length()-1,1);
	return newString;
}

void StarkMatrix::print_nodes()
{
	for (std::string s : id_list) {
		std::cout << "Character: " << s << std::endl;
		std::cout << "Node ID: " << findid(s) << std::endl;
		std::cout << "Degree: " << degree(findid(s)) << std::endl;
		std::cout << "Relationships: ";
		for (int i : relations.at(findid(s))) {
			std::cout << i << "---";
		}
		std::cout << std::endl;
		std::cout << "Clustering Coefficient: " << clustering_coefficient(findid(s)) << std::endl;
		std::cout << "Average Nearest-Neighbor Degree: " << nearest_degree(findid(s)) << std::endl;
		std::cout << std::endl;
	}
	
}

void StarkMatrix::print_relations()
{
	for (int i{}; i <= id_list.size() - 1; i++) {

		std::cout << "Relations of " << i << ": ";
		for (int j : relations.at(i)) {
			std::cout << j << "-----";
		}
		std::cout << std::endl;
	}
	
}

void StarkMatrix::print_adjmatrix()
{
	/*
	for (std::vector<int> v : adjmatrix) {
		for (int i : v) {
			std::cout << i;
		}
		std::cout << std::endl;
	}
	*/
	std::cout << "Adjacency Matrix:" << std::endl;
	print(adjmatrix);
	std::cout << std::endl;
	std::cout << "Do you want to obtain a power of the adjacency matrix? (YES/NO) ";
	std::string answer;
	std::cin >> answer;
	while (answer != "YES" and answer != "NO") {
		std::cout << "\nEDITH Protocol Confused. Please repeat: (YES/NO) ";
		std::cin >> answer;
		std::cout << std::endl;
	}
	if (answer == "YES") {
		int power{};
		std::cout << "\nWhich power do you want to obtain? ";
		std::cin >> power;
		std::cout << "\nAdjacency matrix to the power of " << power << ": \n";
		print(powerMatrix(adjmatrix,power));
	}
}

void StarkMatrix::file_output()
{
	std::ofstream file1{"degree-distribution.csv",std::ios::trunc};
	for (int i{};i <= id_list.size() - 1;i++) {
		file1 << degree(i) << std::endl;
	}


	
	std::ofstream file2{ "degree-clustering-correlation.csv",std::ios::trunc };
	std::vector<int> temp_degree_list{};
	std::vector<float> temp_clustering_list{};
	for (int i{};i <= id_list.size() - 1;i++) {
		if (degree(i) >= 2) {
			temp_degree_list.push_back(degree(i));
			temp_clustering_list.push_back(clustering_coefficient(i));
		}
	}
	for (int i{};i <= temp_degree_list.size() - 1;i++) {
		file2 << temp_degree_list.at(i) << ";" << temp_clustering_list.at(i) << std::endl;
	}



	std::ofstream file3{ "degree-nearest-neighbor-degree-correlation.csv",std::ios::trunc };
	std::vector<int> temp_degree_list_2{};
	std::vector<float> temp_nearest_list{};
	for (int i{};i <= id_list.size() - 1;i++) {
		if (degree(i) >= 1) {
			temp_degree_list_2.push_back(degree(i));
			temp_nearest_list.push_back(nearest_degree(i));
		}
	}
	for (int i{};i <= temp_degree_list_2.size() - 1;i++) {
		file3 << temp_degree_list_2.at(i) << ";" << temp_nearest_list.at(i) << std::endl;
	}

	
	file1.close();
	file2.close();
	file3.close();
}

void StarkMatrix::all_output()
{
	properties();
	print_nodes();
	print_adjmatrix();
	file_output();
}

int StarkMatrix::n_nodes()
{
	int n = id_list.size();
	return n;
}

int StarkMatrix::n_links()
{
	int n{};
	for (std::vector<int> v : adjmatrix) {
		for (int i : v) {
			n = n + i;
		}
		
	}
	n = n / 2;
	return n;
}

int StarkMatrix::degree(int i)
{
	int d{};
	for (int n : adjmatrix.at(i)) {
		d = d + n;
	}
	return d;
}


int StarkMatrix::average_degree()
{
	int total{};
	for (int i{}; i <= id_list.size() - 1;i++) {
		total = total + degree(i);
	}
	int average = total / n_nodes();
	return average;
}

float StarkMatrix::nearest_degree(int i)
{
	std::vector<int> neighbors{ relations.at(i) };
	float sum{};
	if (neighbors.size() >= 1) {
		for (int i : neighbors) {
			sum += degree(i);
		}
		return sum / static_cast<float>(neighbors.size());
	}
	else {
		return 0;
	}
	
	
}

float StarkMatrix::average_nearest_degree()
{
	float sum{};
	for (int i{};i <= id_list.size() - 1;i++) {
		sum += nearest_degree(i);
	}

	return sum/static_cast<float>(n_nodes());
}

float StarkMatrix::clustering_coefficient(int i)
{
	std::vector<std::vector<int>> v{ multiplyMatrices(multiplyMatrices(adjmatrix, adjmatrix),adjmatrix) };
	int actual_triads{ v.at(i).at(i) };
	int possible_triads{ degree(i) * (degree(i) - 1) };

	if (degree(i) == 0 or degree(i) == 1) {
		return 0;
	}
	else {
		return static_cast<float>(actual_triads) / static_cast<float>(possible_triads);
	}
}

float StarkMatrix::average_clustering_coefficient()
{
	float sum{};

	for (int i{};i <= id_list.size() - 1;i++) {
		sum += clustering_coefficient(i);
	}
	return sum / static_cast<float>(n_nodes());
}

std::vector<int> StarkMatrix::degree_list()
{
	std::vector<int> v{};
	for (int i{};i <= id_list.size() - 1;i++) {
		v.push_back(degree(i));
	}
	return v;
}

std::vector<int> StarkMatrix::clustering_coefficient_list()
{
	std::vector<int> v{};
	for (int i{};i <= id_list.size() - 1;i++) {
		v.push_back(clustering_coefficient(i));
	}

	return v;
}

std::vector<std::vector<int>> StarkMatrix::multiplyMatrices(std::vector<std::vector<int>> a, std::vector<std::vector<int>> b)
{
	if (a.at(0).size() == b.size()) {
		std::vector<std::vector<int>> result{};
		int result_n_rows{ static_cast<int>(a.size()) };
		int result_n_cols{ static_cast<int>(b.at(0).size()) };
		for (int i{}; i <= result_n_rows - 1;i++) {
			std::vector<int> v(result_n_cols, 0);
			result.push_back(v);
		}
		for (int i{};i<=result_n_rows - 1;i++) {
			for (int j{};j <= result_n_cols - 1;j++) {
				//For each (i,j) -> dot product of row i of A (a.at(i).at(k)) and column j (b.at(j).at(k))
				for (int k{};k <= b.size()-1;k++) {
					result.at(i).at(j) = result.at(i).at(j) + a.at(i).at(k) * b.at(k).at(j);
				}
			}
		}
		return result;
	}
	else {
		throw std::invalid_argument("MULTIPLICATION ERROR.");
	}

}

std::vector<std::vector<int>> StarkMatrix::powerMatrix(std::vector<std::vector<int>> initial_matrix, int n)
{
	std::vector<std::vector<int>> result_matrix{initial_matrix};
	for (int i{1};i <= n - 1;i++) {
		result_matrix = multiplyMatrices(result_matrix, initial_matrix);
	}
	return result_matrix;
}
