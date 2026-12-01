#ifndef CODE_ELEMENT_H
#define CODE_ELEMENT_H

#include "reportElement.h"

#include <string>

using namespace std;

class CodeElement : public ReportElement {
private:
  string caption;
  string code;

public:
  CodeElement(const string& caption, const string& code);

  string toHtml() const override;
};

#endif