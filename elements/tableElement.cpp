#include "tableElement.h"
#include "core/htmlUtils.h"

#include <stdexcept>

TableElement::TableElement(const string& caption,
	const vector<string>& headers,
	const vector<vector<string>>& rows
) : caption(caption), headers(headers), rows(rows) {
	if (headers.empty()) {
		throw invalid_argument("Table must have at least one column");
	}

	for (const auto& row : rows) {
		if (row.size() != headers.size()) {
			throw invalid_argument("Invalid number of cells in a row");
		}
	}
}

string TableElement::toHtml() const {
	string html = "<table>\n";

	if (!caption.empty()) {
		html += "<caption>" + escapeHtml(caption) + "</caption>\n";
	}

	html += "<thead>\n<tr>\n";

	for (const auto& header : headers) {
		html += "<th>" + escapeHtml(header) + "</th>\n";
	}

	html += "</tr>\n</thead>\n<tbody>\n";

	for (const auto& row : rows) {
		html += "<tr>\n";

		for (const auto& cell : row) {
			html += "<td>" + escapeHtml(cell) + "</td>\n";
		}

		html += "</tr>\n";
	}

	html += "</tbody>\n</table>\n";

	return html;
}