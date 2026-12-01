#ifndef CHART_ELEMENT_H
#define CHART_ELEMENT_H

#include "reportElement.h"
#include "core/htmlUtils.h"

#include <string>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <locale>
#include <sstream>


using namespace std;

class ChartElement : public ReportElement {
private:
  string caption;
  vector<string> labels;
  vector<int> values;

public:
  ChartElement(const string& caption, const vector<string>& labels, const vector<int>& values);

  string toHtml() const override;
};

#endif