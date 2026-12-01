#ifndef REPORT_DATA_H
#define REPORT_DATA_H

#include <iostream>

using namespace std;

struct ReportData {
	TitlePageData titlePage;

	string goal;
	string assignment;

	vector<ImageElement> umlDiagrams;
	vector<CodeElement> sourceCode;

	vector<std::unique_ptr<ReportElement>> results;

	string conclusion;
};

struct TitlePageData {
	string university;
	string faculty;
	string department;

	string discipline;
	string topic;

	string student;
	string group;
	string teacher;

	string city;

	int year;
	int labNumber;
	int variantNumber;
};


#endif