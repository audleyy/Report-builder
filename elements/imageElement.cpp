#include "imageElement.h"

string ImageElement::detectType(const string& bytes) const {
  if (bytes.compare(0, 8, "\x89PNG\r\n\x1a\n") == 0) {
    return "image/png";
  }

  if (bytes.compare(0, 3, "\xff\xd8\xff") == 0) {
    return "image/jpeg";
  }

  throw invalid_argument("Only PNG and JPEG images are supported");
}

ImageElement::ImageElement(const filesystem::path& path, const string& caption) : caption(caption) {
  const string bytes = readImage(path);
  const string mimeType = detectType(bytes);

  dataCodec = "data:" + mimeType + ";base64," + encodeBase64(bytes);
}

string ImageElement::readImage(const filesystem::path& path) const {
	if(!filesystem::is_regular_file(path)) {
		throw runtime_error("Not image file");
	}

	if(filesystem::file_size(path) > 10 * 1024 * 1024) {
		throw invalid_argument("Image exceeds 10MB");
	}

	ifstream file(path, ios::binary);

	if (!file) throw runtime_error("Cannot open image file");

	ostringstream stream;

	if (!(stream << file.rdbuf())) {
		throw runtime_error("Cannot read image file");
	}

	return stream.str();
}

string ImageElement::toHtml() const {
  const string escapedCaption = escapeHtml(caption);

  string html = "<figure>\n";

  html += "<img src=\"" + dataCodec + "\" alt=\"" + escapedCaption + "\">\n";

  if (!caption.empty()) {
    html += "<figcaption>" + escapedCaption + "</figcaption>\n";
  }

  html += "</figure>\n";

  return html;
}