#include "mainWindow.h"

#include "builders/htmlReportBuilder.h"
#include "builders/reportDirector.h"
#include "elements/textElement.h"
#include "elements/tableElement.h"
#include "elements/chartElement.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QScrollArea>
#include <QLabel>

#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>

#include <QFile>
#include <QByteArray>
#include <QFileInfo>
#include <QStringList>

#include <stdexcept>

using namespace std;

MainWindow::MainWindow() {
  setWindowTitle("Генератор лабораторных отчетов");
  resize(760, 800);

  auto* layout = new QVBoxLayout(this);
  auto* scroll = new QScrollArea;
  auto* page = new QWidget;
  auto* form = new QFormLayout(page);

  form->setVerticalSpacing(10);

  universityEdit = new QLineEdit;
  facultyEdit = new QLineEdit;
  departmentEdit = new QLineEdit;
  topicEdit = new QLineEdit;

  studentEdit = new QLineEdit;
  groupEdit = new QLineEdit;
  teacherEdit = new QLineEdit;
  cityEdit = new QLineEdit;

  labBox = new QSpinBox;
  variantBox = new QSpinBox;
  yearBox = new QSpinBox;

  labBox->setRange(1, 999);
  variantBox->setRange(1, 999);
  yearBox->setRange(1900, 2100);

  labBox->setValue(5);
  variantBox->setValue(10);
  yearBox->setValue(2026);

  form->addRow("Университет", universityEdit);
  form->addRow("Факультет", facultyEdit);
  form->addRow("Кафедра", departmentEdit);

  form->addRow("Дисциплина", new QLabel("Программирование"));
  form->addRow("Тема", topicEdit);
  form->addRow("Номер работы", labBox);
  form->addRow("Вариант", variantBox);

  form->addRow("Студент", studentEdit);
  form->addRow("Группа", groupEdit);
  form->addRow("Преподаватель", teacherEdit);
  form->addRow("Город", cityEdit);
  form->addRow("Год", yearBox);

  goalEdit = new QPlainTextEdit;
  assignmentEdit = new QPlainTextEdit;
  conclusionEdit = new QPlainTextEdit;

  goalEdit->setFixedHeight(75);
  assignmentEdit->setFixedHeight(90);
  conclusionEdit->setFixedHeight(90);

  form->addRow("Цель работы", goalEdit);
  form->addRow("Задание", assignmentEdit);

  umlList = new QListWidget;
  umlList->setFixedHeight(80);

  auto* umlButtons = new QHBoxLayout;
  auto* umlAdd = new QPushButton("Добавить UML");
  auto* umlRemove = new QPushButton("Удалить");

  umlButtons->addWidget(umlAdd);
  umlButtons->addWidget(umlRemove);

  form->addRow("UML-диаграммы", umlList);
  form->addRow(umlButtons);

  connect(umlAdd, &QPushButton::clicked, this, &MainWindow::addUml);
  connect(umlRemove, &QPushButton::clicked, this, &MainWindow::removeUml);

  codeList = new QListWidget;
  codeList->setFixedHeight(80);

  auto* codeButtons = new QHBoxLayout;
  auto* codeAdd = new QPushButton("Добавить файл кода");
  auto* codeRemove = new QPushButton("Удалить");

  codeButtons->addWidget(codeAdd);
  codeButtons->addWidget(codeRemove);

  form->addRow("Листинги", codeList);
  form->addRow(codeButtons);

  connect(codeAdd, &QPushButton::clicked, this, &MainWindow::addSourceCode);
  connect(codeRemove, &QPushButton::clicked, this, &MainWindow::removeSourceCode);

  resultsList = new QListWidget;
  resultsList->setFixedHeight(110);

  typeBox = new QComboBox;
  typeBox->addItems({"Текст", "Таблица", "Изображение", "Диаграмма", "Код"});

  auto* resultButtons = new QHBoxLayout;
  auto* resultAdd = new QPushButton("Добавить");
  auto* resultRemove = new QPushButton("Удалить");

  resultButtons->addWidget(typeBox);
  resultButtons->addWidget(resultAdd);
  resultButtons->addWidget(resultRemove);

  form->addRow("Результаты", resultsList);
  form->addRow(resultButtons);
  form->addRow("Вывод", conclusionEdit);

  connect(resultAdd, &QPushButton::clicked, this, &MainWindow::addResult);
  connect(resultRemove, &QPushButton::clicked, this, &MainWindow::removeResult);

  scroll->setWidget(page);
  scroll->setWidgetResizable(true);
  layout->addWidget(scroll);

  auto* generate = new QPushButton("Сформировать HTML-отчет");
  layout->addWidget(generate);

  connect(generate, &QPushButton::clicked, this, &MainWindow::generateReport);
}

void MainWindow::addUml() {
  const QString path = QFileDialog::getOpenFileName(
    this, "UML-диаграмма", "", "Изображения (*.png *.jpg *.jpeg)"
  );

  if (path.isEmpty()) {
    return;
  }

  bool ok = false;

  const QString caption = QInputDialog::getText(
    this, "UML", "Подпись:", QLineEdit::Normal,
    QFileInfo(path).fileName(), &ok
  );

  if (!ok) {
    return;
  }

  try {
    data.umlDiagrams.emplace_back(
      filesystem::path(path.toStdU16String()), caption.toStdString()
    );

    umlList->addItem(caption.isEmpty() ? QFileInfo(path).fileName() : caption);
  } catch (const exception& error) {
    QMessageBox::warning(this, "Ошибка", QString::fromUtf8(error.what()));
  }
}

void MainWindow::removeUml() {
  const int row = umlList->currentRow();

  if (row < 0) {
    return;
  }

  data.umlDiagrams.erase(data.umlDiagrams.begin() + row);
  delete umlList->takeItem(row);
}

void MainWindow::addSourceCode() {
  const QString path = QFileDialog::getOpenFileName(this, "Исходный код");

  if (path.isEmpty()) {
    return;
  }

  QFile file(path);

  if (!file.open(QIODevice::ReadOnly)) {
    QMessageBox::warning(this, "Ошибка", file.errorString());
    return;
  }

  const QByteArray code = file.readAll();

  if (file.error() != QFileDevice::NoError) {
    QMessageBox::warning(this, "Ошибка", file.errorString());
    return;
  }

  bool ok = false;

  const QString caption = QInputDialog::getText(
    this, "Листинг", "Подпись:", QLineEdit::Normal,
    QFileInfo(path).fileName(), &ok
  );

  if (!ok) {
    return;
  }

  data.sourceCode.emplace_back(caption.toStdString(), code.toStdString());
  codeList->addItem(caption.isEmpty() ? QFileInfo(path).fileName() : caption);
}

void MainWindow::removeSourceCode() {
  const int row = codeList->currentRow();

  if (row < 0) {
    return;
  }

  data.sourceCode.erase(data.sourceCode.begin() + row);
  delete codeList->takeItem(row);
}

void MainWindow::addResult() {
  const int type = typeBox->currentIndex();
  bool ok = false;
  QString caption;

  try {
    if (type != 0) {
      caption = QInputDialog::getText(
        this, "Элемент", "Подпись:", QLineEdit::Normal, "", &ok
      );

      if (!ok) {
        return;
      }
    }

    if (type == 0 || type == 4) {
      const QString text = QInputDialog::getMultiLineText(
        this, "Элемент", "Содержимое:", "", &ok
      );

      if (!ok) {
        return;
      }

      if (type == 0) {
        data.results.push_back(make_unique<TextElement>(text.toStdString()));
        caption = text.simplified().left(60);
      } else {
        data.results.push_back(make_unique<CodeElement>(
          caption.toStdString(), text.toStdString()
        ));
      }
    } else if (type == 1) {
      if (!addTable(caption)) {
        return;
      }
    } else if (type == 2) {
      const QString path = QFileDialog::getOpenFileName(
        this, "Изображение", "", "Изображения (*.png *.jpg *.jpeg)"
      );

      if (path.isEmpty()) {
        return;
      }

      data.results.push_back(make_unique<ImageElement>(
        filesystem::path(path.toStdU16String()), caption.toStdString()
      ));
    } else if (type == 3) {
      if (!addChart(caption)) {
        return;
      }
    } else {
      return;
    }

    resultsList->addItem(typeBox->currentText() + ": " + caption);
  } catch (const exception& error) {
    QMessageBox::warning(this, "Ошибка", QString::fromUtf8(error.what()));
  }
}

void MainWindow::removeResult() {
  const int row = resultsList->currentRow();

  if (row < 0) {
    return;
  }

  data.results.erase(data.results.begin() + row);
  delete resultsList->takeItem(row);
}

bool MainWindow::addTable(const QString& caption) {
  bool ok = false;

  const QString text = QInputDialog::getMultiLineText(
    this, "Таблица",
    "Первая строка — заголовки. Остальные — данные. Разделитель: ;",
    "Тест;Результат\n1;Успешно", &ok
  );

  if (!ok) {
    return false;
  }

  const QStringList lines = text.split('\n');

  if (lines.first().trimmed().isEmpty()) {
    throw invalid_argument("Empty table header");
  }

  vector<string> headers;
  vector<vector<string>> rows;

  for (const QString& cell : lines.first().split(';')) {
    headers.push_back(cell.trimmed().toStdString());
  }

  for (int i = 1; i < lines.size(); ++i) {
    if (lines[i].trimmed().isEmpty()) {
      continue;
    }

    vector<string> row;

    for (const QString& cell : lines[i].split(';')) {
      row.push_back(cell.trimmed().toStdString());
    }

    rows.push_back(row);
  }

  data.results.push_back(make_unique<TableElement>(
    caption.toStdString(), headers, rows
  ));

  return true;
}

bool MainWindow::addChart(const QString& caption) {
  bool ok = false;

  const QString text = QInputDialog::getMultiLineText(
    this, "Диаграмма",
    "Одна строка — название;значение (целое неотрицательное число)",
    "Тест 1;40\nТест 2;75", &ok
  );

  if (!ok) {
    return false;
  }

  vector<string> labels;
  vector<int> values;

  for (const QString& line : text.split('\n')) {
    if (line.trimmed().isEmpty()) {
      continue;
    }

    const QStringList parts = line.split(';');

    if (parts.size() != 2 || parts[0].trimmed().isEmpty()) {
      throw invalid_argument("Expected label;value");
    }

    const int value = parts[1].trimmed().toInt(&ok);

    if (!ok || value < 0) {
      throw invalid_argument("Invalid chart value");
    }

    labels.push_back(parts[0].trimmed().toStdString());
    values.push_back(value);
  }

  data.results.push_back(make_unique<ChartElement>(
    caption.toStdString(), labels, values
  ));

  return true;
}

void MainWindow::generateReport() {
  QString path = QFileDialog::getSaveFileName(
    this, "Сохранить отчет", "report.html", "HTML (*.html)"
  );

  if (path.isEmpty()) {
    return;
  }

  if (!path.endsWith(".html", Qt::CaseInsensitive) &&
      !path.endsWith(".htm", Qt::CaseInsensitive)) {
    path += ".html";

    if (QFileInfo::exists(path) &&
        QMessageBox::question(this, "Перезапись", "Заменить существующий файл?") != QMessageBox::Yes) {
      return;
    }
  }

  data.titlePage.university = universityEdit->text().toStdString();
  data.titlePage.faculty = facultyEdit->text().toStdString();
  data.titlePage.department = departmentEdit->text().toStdString();

  data.titlePage.discipline = "Программирование";
  data.titlePage.topic = topicEdit->text().toStdString();
  data.titlePage.labNumber = labBox->value();
  data.titlePage.variantNumber = variantBox->value();

  data.titlePage.student = studentEdit->text().toStdString();
  data.titlePage.group = groupEdit->text().toStdString();
  data.titlePage.teacher = teacherEdit->text().toStdString();
  data.titlePage.city = cityEdit->text().toStdString();
  data.titlePage.year = yearBox->value();

  data.goal = goalEdit->toPlainText().toStdString();
  data.assignment = assignmentEdit->toPlainText().toStdString();
  data.conclusion = conclusionEdit->toPlainText().toStdString();

  try {
    HtmlReportBuilder builder;
    ReportDirector director;

    const Report report = director.construct(builder, data);

    if (!report.save(filesystem::path(path.toStdU16String()))) {
      throw runtime_error("Cannot save report");
    }

    QMessageBox::information(this, "Готово", "Отчет сохранен:\n" + path);
  } catch (const exception& error) {
    QMessageBox::warning(this, "Ошибка", QString::fromUtf8(error.what()));
  }
}
