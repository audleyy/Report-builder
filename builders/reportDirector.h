#ifndef REPORT_DIRECTOR_H
#define REPORT_DIRECTOR_H

#include "reportBuilder.h"

using namespace std;

class ReportDirector {
public:
  Report construct(ReportBuilder& builder, const ReportData& data) const;
};

#endif