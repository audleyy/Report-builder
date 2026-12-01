#include "reportDirector.h"
#include "elements/textElement.h"

Report ReportDirector::construct(ReportBuilder& builder, const ReportData& data) const {
  for (const auto& element : data.results) {
    if (!element) {
      throw invalid_argument("Report result contains a null element");
    }
  }

  builder.reset();

  builder.addTitlePage(data.titlePage);

  builder.addHeading("Цель работы");
  builder.addElement(TextElement(data.goal));

  builder.addHeading("Задание");
  builder.addElement(TextElement(data.assignment));

  builder.addHeading("UML-диаграмма классов");

  for (const auto& diagram : data.umlDiagrams) {
    builder.addElement(diagram);
  }

  builder.addHeading("Листинг программы");

  for (const auto& code : data.sourceCode) {
    builder.addElement(code);
  }

  builder.addHeading("Результаты работы");

  for (const auto& element : data.results) {
    builder.addElement(*element);
  }

  builder.addHeading("Вывод");
  builder.addElement(TextElement(data.conclusion));

  return builder.getResult();
}