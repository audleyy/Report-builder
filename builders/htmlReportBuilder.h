#ifndef HTML_REPORT_BUILDER_H
#define HTML_REPORT_BUILDER_H

#include "reportBuilder.h"

using namespace std;

class HtmlReportBuilder : public ReportBuilder {
private:
  string content;

public:
  void reset() override;

  void addTitlePage(const TitlePageData& data) override;

  void addHeading(const string& heading) override;

  void addElement(const ReportElement& element) override;

  Report getResult() const override;
};

#endif