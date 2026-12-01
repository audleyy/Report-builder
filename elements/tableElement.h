#ifndef TABLE_ELEMENT_H
#define TABLE_ELEMENT_H

#include "reportElement.h"

#include <string>
#include <vector>

class TableElement : public ReportElement {
private:
	string caption;
	vector<string> headers;
	vector<vector<string>> rows;

public:
	TableElement(
		const string& caption,
		const vector<string>& headers,
		const vector<vector<string>>& rows
	);

	string toHtml() const override;
};

#endif