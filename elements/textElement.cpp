#include "textElement.h"
#include "core/htmlUtils.h"

TextElement::TextElement(const string& text) : text(text) {}

string TextElement::toHtml() const {
	return "<p>" + HtmlUtils::escapeHtml(text) + "</p>\n";
}