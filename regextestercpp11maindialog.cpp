#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include "regextestercpp11maindialog.h"
#include <regex>
#pragma GCC diagnostic pop

boost::shared_ptr<ribi::RegexTesterMainDialog>
  ribi::RegexTesterCpp11MainDialog::Clone() const noexcept
{
  boost::shared_ptr<RegexTesterMainDialog> d(
    new RegexTesterCpp11MainDialog);
  return d;
}

std::vector<std::string> ribi::RegexTesterCpp11MainDialog::GetRegexMatches(
  const std::string& s,
  const std::string& r) const
{
  if (!this->GetRegexValid(r)) return std::vector<std::string>();
  return GetRegexMatches(s,std::regex(r));
}

//From http://www.richelbilderbeek.nl/CppGetRegexMatches.htm
std::vector<std::string> ribi::RegexTesterCpp11MainDialog::GetRegexMatches(
  const std::string& s,
  const std::regex& r) const
{
  std::vector<std::string> v;
  const std::sregex_iterator end;
  for (std::sregex_iterator i(s.begin(), s.end(), r); i != end; ++i)
  {
    v.push_back(i->str());
  }
  return v;
}

bool ribi::RegexTesterCpp11MainDialog::GetRegexMatchLine(
  const std::string &line, const std::string &regex_str) const noexcept
{
  if (!GetRegexValid(regex_str)) return false;
  const std::regex r(regex_str);
  return std::regex_match(line,r);
}

std::string ribi::RegexTesterCpp11MainDialog::GetRegexReplace(
  const std::string& str,
  const std::string& regex_str,
  const std::string& format_str) const
{
  try
  {
    return std::regex_replace(
      str, std::regex(regex_str), format_str,
      std::regex_constants::match_default | std::regex_constants::format_default);
  }
  catch (std::regex_error& e)
  {
    const std::string s = "std::regex_error: " + std::string(e.what());
    return s;
  }
}

bool ribi::RegexTesterCpp11MainDialog::GetRegexValid(
  const std::string &regex_str) const noexcept
{
  try { const std::regex regex_temp( regex_str ); }
  catch (std::regex_error& e) { return false; }
  return true;
}
