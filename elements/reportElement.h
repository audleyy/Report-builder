#ifndef REPORT_ELEMENT_H
#define REPORT_ELEMENT_H

#include <string>
using namespace std;

class ReportElement {
public:
	virtual string toHtml() const = 0;

	virtual ~ReportElement() = default;
};

#endif
