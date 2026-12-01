#include "htmlReportBuilder.h"
#include "core/htmlUtils.h"

void HtmlReportBuilder::reset() {
  content.clear();
}

void HtmlReportBuilder::addTitlePage(const TitlePageData& data) {
  content += "<section class=\"title-page\">\n";

  content += "<p>" + escapeHtml(data.university) + "</p>\n";
  content += "<p>" + escapeHtml(data.faculty) + "</p>\n";
  content += "<p>" + escapeHtml(data.department) + "</p>\n";

  content += "<h1>Лабораторная работа № " + to_string(data.labNumber) + "</h1>\n";

  content += "<p>Дисциплина: " + escapeHtml(data.discipline) + "</p>\n";

  content += "<p>Тема: " + escapeHtml(data.topic) + "</p>\n";

  content += "<p>Вариант " + to_string(data.variantNumber) + "</p>\n";

  content += "<div class=\"authors\">\n";

  content += "<p>Выполнил: " + escapeHtml(data.student) + "</p>\n";

  content += "<p>Группа: " + escapeHtml(data.group) + "</p>\n";

  content += "<p>Проверил: " + escapeHtml(data.teacher) + "</p>\n";

  content += "</div>\n";

  content += "<p>" + escapeHtml(data.city) + " — " + to_string(data.year) + "</p>\n";

  content += "</section>\n";
}

void HtmlReportBuilder::addHeading(const string& heading) {
  content += "<h2>" + escapeHtml(heading) + "</h2>\n";
}

void HtmlReportBuilder::addElement(const ReportElement& element) {
  content += element.toHtml();
}

Report HtmlReportBuilder::getResult() const {
  const string html =
    "<!DOCTYPE html>\n"
    "<html lang=\"ru\">\n"
    "<head>\n"
    "<meta charset=\"UTF-8\">\n"
    "<title>Лабораторный отчет</title>\n"
    "<style>\n"
    "body { font-family: Arial, sans-serif; margin: 40px; }\n"
    "table { border-collapse: collapse; margin: 16px 0; }\n"
    "caption { text-align: left; margin-bottom: 6px; }\n"
    "th, td { border: 1px solid black; padding: 8px; }\n"
    "figure { margin: 20px 0; text-align: center; }\n"
    "img, figure svg { max-width: 100%; height: auto; }\n"
    "figcaption { margin-top: 8px; }\n"
    "pre { text-align: left; background: #f5f5f5; padding: 12px; overflow-x: auto; }\n"
    "code { font-family: monospace; }\n"
    ".title-page { text-align: center; margin: 0 0 60px; }\n"
    ".title-page h1 { margin-top: 80px; }\n"
    ".authors { text-align: right; margin: 60px 0; }\n"
    "@media print { .title-page { break-after: page; } }\n"
    "</style>\n"
    "</head>\n"
    "<body>\n" + content + "</body>\n</html>\n";

  return Report(html);
}