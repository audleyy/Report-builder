#ifndef TEXTELEMENT_H
#define TEXTELEMENT_H

#include "reportElement.h"

class TextElement : public ReportElement {
private:
	string text;

public:
	TextElement(const string& text);
	string toHtml() const override;
};

#endif