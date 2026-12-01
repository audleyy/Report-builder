#ifndef REPORT_BUILDER_H
#define REPORT_BUILDER_H

#include "core/report.h"
#include "core/reportData.h"

using namespace std;

class ReportBuilder {
public:
  virtual void reset() = 0;

  virtual void addTitlePage(const TitlePageData& data) = 0;

  virtual void addHeading(const string& heading) = 0;

  virtual void addElement(const ReportElement& element) = 0;

  virtual Report getResult() const = 0;

  virtual ~ReportBuilder() = default;
};

#endif