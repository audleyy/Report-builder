#ifndef IMAGE_ELEMENT_H
#define IMAGE_ELEMENT_H

#include "reportElement.h"
#include "core/htmlUtils.h"

#include <filesystem>
#include <sstream>
#include <string>
#include <fstream>
#include <stdexcept>
#include <system_error>

using namespace std;

class ImageElement : public ReportElement {
private:
  string caption;
  string dataCodec;

	string readImage(const filesystem::path& path) const;
  string detectType(const string& bytes) const;

public:
  ImageElement(const filesystem::path& path, const string& caption);

  string toHtml() const override;
};

#endif