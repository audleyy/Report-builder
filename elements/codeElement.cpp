#include "codeElement.h"
#include "core/htmlUtils.h"

using namespace std;

CodeElement::CodeElement(const string& caption, const string& code) : caption(caption), code(code) {}

string CodeElement::toHtml() const {
  string html = "<figure>\n";

  html += "<pre><code>" + escapeHtml(code) + "</code></pre>\n";

  if (!caption.empty()) {
    html += "<figcaption>" + escapeHtml(caption) + "</figcaption>\n";
  }

  html += "</figure>\n";

  return html;
}