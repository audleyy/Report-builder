#include "chartElement.h"

ChartElement::ChartElement(const string& caption, const vector<string>& labels, const vector<int>& values) : caption(caption), labels(labels), values(values) {
  if (labels.empty() || labels.size() != values.size()) {
    throw invalid_argument("Invalid chart data");
  }

  for (int value : values) {
    if (value < 0) {
      throw invalid_argument("Chart values must be non-negative");
    }
  }
}

string ChartElement::toHtml() const {
  const int maxValue = max(1, *max_element(values.begin(), values.end()));
  const size_t width = 70 + labels.size() * 100;

  ostringstream html;
  html.imbue(locale::classic());

  html << "<figure>\n";

  html << "<svg xmlns=\"http://www.w3.org/2000/svg\" "
       << "viewBox=\"0 0 " << width << " 280\" "
       << "width=\"" << width << "\" height=\"280\">\n";

  html << "<line x1=\"50\" y1=\"30\" x2=\"50\" y2=\"230\" stroke=\"black\"/>\n";

  html << "<line x1=\"50\" y1=\"230\" x2=\"" << width - 20
       << "\" y2=\"230\" stroke=\"black\"/>\n";

  html << "<text x=\"40\" y=\"34\" text-anchor=\"end\">"
       << maxValue << "</text>\n";

  html << "<text x=\"40\" y=\"234\" text-anchor=\"end\">0</text>\n";

  for (size_t i = 0; i < values.size(); ++i) {
    const size_t x = 70 + i * 100;
    const double barHeight = 200.0 * values[i] / maxValue;
    const double y = 230 - barHeight;

    html << "<rect x=\"" << x << "\" y=\"" << y
         << "\" width=\"60\" height=\"" << barHeight
         << "\" fill=\"steelblue\"/>\n";

    html << "<text x=\"" << x + 30 << "\" y=\"" << y - 6
         << "\" text-anchor=\"middle\">" << values[i] << "</text>\n";

    html << "<text x=\"" << x + 30
         << "\" y=\"250\" text-anchor=\"middle\">"
         << escapeHtml(labels[i]) << "</text>\n";
  }

  html << "</svg>\n";

  if (!caption.empty()) {
    html << "<figcaption>" << escapeHtml(caption) << "</figcaption>\n";
  }

  html << "</figure>\n";

  return html.str();
}