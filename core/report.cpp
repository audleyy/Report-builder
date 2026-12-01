#include "report.h"

Report::Report(const string& content) : htmlContent(content) {}

const string& Report::getHtml() const {
	return htmlContent;
}

bool Report::save(const filesystem::path& path) const {
	ofstream file(path, ios::binary);
	
	if (!file.is_open()) return false;

	file << htmlContent;
	file.close();

	return !file.fail();

}