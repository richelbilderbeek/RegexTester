// Tests all classes and dialogs, used to measure the code coverage
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include <boost/shared_ptr.hpp>

#include <QApplication>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTimer>

#include "qtregextestermaindialog.h"
#include "qtregextestermenudialog.h"
#include "regextesterboostxpressivemaindialog.h"
#include "regextesterconsole.h"
#include "regextestercpp11maindialog.h"
#include "regextestermaindialog.h"
#include "regextestermenudialog.h"
#include "regextesterqtmaindialog.h"

namespace {

int n_errors = 0;

void check(const bool condition, const std::string& description)
{
  if (!condition)
  {
    std::cerr << "Test failed: " << description << '\n';
    ++n_errors;
  }
}

std::vector<boost::shared_ptr<ribi::RegexTesterMainDialog>> create_dialogs()
{
  return {
    boost::shared_ptr<ribi::RegexTesterMainDialog>(new ribi::RegexTesterBoostXpressiveMainDialog),
    boost::shared_ptr<ribi::RegexTesterMainDialog>(new ribi::RegexTesterCpp11MainDialog),
    boost::shared_ptr<ribi::RegexTesterMainDialog>(new ribi::RegexTesterQtMainDialog)
  };
}

void test_main_dialogs()
{
  check(!ribi::RegexTesterMainDialog::GetTestRegexes().empty(), "GetTestRegexes");
  check(!ribi::RegexTesterMainDialog::GetTestStrings().empty(), "GetTestStrings");
  for (const auto& d: create_dialogs())
  {
    const std::string name = d->GetUsedImplementation();
    check(!name.empty(), "GetUsedImplementation");
    check(d->Clone()->GetUsedImplementation() == name, name + ": Clone");
    check(!d->GetExampleLine().empty(), name + ": GetExampleLine");
    check(!d->GetExampleFormat().empty(), name + ": GetExampleFormat");
    check(d->GetRegexValid("a+"), name + ": A valid regex");
    check(!d->GetRegexValid("(a"), name + ": An invalid regex");
    check(d->GetRegexMatchLine("aaa", "a+"), name + ": A regex that matches the line");
    check(!d->GetRegexMatchLine("aab", "a+"), name + ": A regex that does not match the line");
    check(!d->GetRegexMatchLine("aaa", "(a"), name + ": An invalid regex does not match the line");
    check(d->GetRegexMatches("x 1234 y", "([0-9]{4})") == std::vector<std::string>( {"1234"} ), name + ": GetRegexMatches");
    check(d->GetRegexMatches("x", "(a").empty(), name + ": An invalid regex has no matches");
    check(!d->GetRegexReplace("x 1234 y", "([0-9]{4})", "N").empty(), name + ": GetRegexReplace");
    d->GetRegexReplace("x 1234 y", "(a", "N");
  }
  // The Qt implementation stops at an empty match
  check(ribi::RegexTesterQtMainDialog().GetRegexMatches("abc", "(x*)").empty(), "An empty match");
}

void test_console()
{
  const std::vector<std::vector<const char *>> argvs = {
    {"RegexTester", "--help"},
    {"RegexTester", "--a"},
    {"RegexTester", "--v"},
    {"RegexTester"},
    {"RegexTester", "--r", "([0-9]{4})", "--s", "12 and 34"}
  };
  for (const auto& argv: argvs)
  {
    check(ribi::RunRegexTesterConsole(static_cast<int>(argv.size()), argv.data()) == 0, "Run the console version");
  }
}

void test_menu_dialog()
{
  ribi::RegexTesterMenuDialog d;
  for (const std::string arg: {"--about", "--help", "--history", "--licence", "--version"})
  {
    check(d.Execute( {"RegexTester", arg} ) == 0, "Command-line argument " + arg);
  }
  check(d.Execute( {"RegexTester"} ) == 1, "Without arguments, show the help");
}

/// Close every modal dialog regularly, so that a modal dialog does not block the test
void close_modal_dialogs_regularly()
{
  QTimer * const timer = new QTimer(qApp);
  QObject::connect(timer, &QTimer::timeout, []()
    {
      if (QWidget * const w = QApplication::activeModalWidget()) { w->close(); }
    }
  );
  timer->start(100);
}

/// Let the line edit act as if the user typed the text
void type_text(QLineEdit * const edit, const QString& text)
{
  edit->setText(text);
  emit edit->textEdited(text);
}

void test_qt_main_dialog()
{
  for (const auto& dialog: create_dialogs())
  {
    ribi::QtRegexTesterMainDialog d(dialog);
    type_text(d.findChild<QLineEdit*>("edit_regex"), "([0-9]{4})");
    type_text(d.findChild<QLineEdit*>("edit_line"), "x 1234 y");
    check(d.findChild<QLabel*>("label_regex_found")->text().endsWith("yes"), "A regex is found");
    check(d.findChild<QLabel*>("label_regex_match")->text().endsWith("no"), "The regex does not match the line");
    type_text(d.findChild<QLineEdit*>("edit_line"), "1234");
    check(d.findChild<QLabel*>("label_regex_match")->text().endsWith("yes"), "The regex matches the line");
    check(!d.findChild<QPlainTextEdit*>("edit_matching_regexes")->toPlainText().isEmpty(), "Show the matches");
    type_text(d.findChild<QLineEdit*>("edit_line"), "abc");
    check(d.findChild<QLabel*>("label_regex_found")->text().endsWith("no"), "No regex is found");
    type_text(d.findChild<QLineEdit*>("edit_format"), "N");
  }
}

void test_qt_menu_dialog()
{
  ribi::QtRegexTesterMenuDialog d;
  d.show();
  for (const std::string name: {"button_about", "button_boost_regex", "button_boost_xpressive", "button_qt"})
  {
    d.findChild<QPushButton*>(name.c_str())->click();
  }
  check(d.isVisible(), "The menu is visible");
  d.findChild<QPushButton*>("button_quit")->click();
  check(!d.isVisible(), "Quit closes the menu");
}

} //~namespace

int main(int argc, char * argv[])
{
  test_main_dialogs();
  test_console();
  test_menu_dialog();

  QApplication app(argc, argv);
  close_modal_dialogs_regularly();
  test_qt_main_dialog();
  test_qt_menu_dialog();

  if (n_errors != 0)
  {
    std::cerr << n_errors << " test(s) failed\n";
    return EXIT_FAILURE;
  }
  std::cout << "All tests passed\n";
  return EXIT_SUCCESS;
}
