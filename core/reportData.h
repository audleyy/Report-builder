#ifndef REPORT_DATA_H
#define REPORT_DATA_H

#include "elements/reportElement.h"
#include "elements/imageElement.h"
#include "elements/codeElement.h"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

struct ReportData {
	TitlePageData titlePage;

	string goal;
	string assignment;

	vector<ImageElement> umlDiagrams;
	vector<CodeElement> sourceCode;

	vector<unique_ptr<ReportElement>> results;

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