#pragma once
#include<iostream>
#include <vector>
#include<fstream>
#include<string>
#include<algorithm>

class StarkMatrix {
private:
	std::vector<std::string> id_list{};
	std::vector<std::vector<int>> relations{};
	std::vector<std::vector<int>> adjmatrix{};
	
public:
	StarkMatrix();
	StarkMatrix(std::vector<std::string> v);
	~StarkMatrix();
	
	void initializeid(std::vector<std::string> v);
	void setrelationships(std::vector<std::string> v);
	void cleanrelations();
	void setadjmatrix();
	void print(std::vector<std::vector<int>> v);
	void properties();
	bool isDuplicate(std::string s);
	bool isRelation(int i, int j);
	
	int findid(std::string s);
	
	std::string purged_string(std::string s);

	//Proper Homework starts here. Everything above was just "setting up the stage" (or, probably, reinventing the wheel...)
	void print_nodes();
	void print_relations();
	void print_adjmatrix();
	void file_output();
	void all_output();
	
	int n_nodes();
	int n_links();
	int degree(int i);
	int average_degree();
	
	float nearest_degree(int i);
	float average_nearest_degree();
	float clustering_coefficient(int i);
	float average_clustering_coefficient();
	
	std::vector<int> degree_list();
	std::vector<int> clustering_coefficient_list();
	std::vector < std::vector<int>> multiplyMatrices(std::vector<std::vector<int>> a, std::vector<std::vector<int>> b);
	std::vector < std::vector<int>> powerMatrix(std::vector<std::vector<int>> initial_matrix, int n);

};