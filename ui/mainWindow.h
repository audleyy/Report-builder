#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QPlainTextEdit>
#include <QListWidget>
#include <QString>

#include "core/reportData.h"

using namespace std;

class MainWindow : public QWidget {
private:
  ReportData data{};

  QLineEdit* universityEdit;
  QLineEdit* facultyEdit;
  QLineEdit* departmentEdit;
  QLineEdit* topicEdit;

  QLineEdit* studentEdit;
  QLineEdit* groupEdit;
  QLineEdit* teacherEdit;
  QLineEdit* cityEdit;

  QSpinBox* labBox;
  QSpinBox* variantBox;
  QSpinBox* yearBox;

  QPlainTextEdit* goalEdit;
  QPlainTextEdit* assignmentEdit;
  QPlainTextEdit* conclusionEdit;

  QListWidget* umlList;
  QListWidget* codeList;
  QListWidget* resultsList;

  QComboBox* typeBox;

  void addUml();
  void removeUml();

  void addSourceCode();
  void removeSourceCode();

  void addResult();
  void removeResult();

  bool addTable(const QString& caption);
  bool addChart(const QString& caption);

  void generateReport();

public:
  MainWindow();
};

#endif
