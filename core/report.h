#ifndef REPORT_H
#define REPORT_H

#include <iostream>
#include <filesystem>
#include <string>
#include <fstream>

using namespace std;

class Report {
private:
	string htmlContent;

public:
	Report(const string& content); 
	const string& getHtml() const;
	bool save(const filesystem::path& path) const;
};

#endif