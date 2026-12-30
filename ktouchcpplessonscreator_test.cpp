// Tests all classes, used to measure the code coverage
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "fileio.h"
#include "ktouchcpplessonscreatorcourse.h"
#include "ktouchcpplessonscreatorhelper.h"
#include "ktouchcpplessonscreatorlesson.h"
#include "ktouchcpplessonscreatorlessons.h"
#include "ktouchcpplessonscreatormenudialog.h"
#include "ktouchcpplessonscreatorwordlist.h"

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

using namespace ribi::ktclc;

void test_versions()
{
  for (const std::string& s: { course::get_version(), helper::get_version(), lesson::get_version(),
    lessons::get_version(), word_list::get_version(), menu_dialog::get_version() })
  {
    check(!s.empty(), "A version");
  }
  for (const std::vector<std::string>& v: { course::get_version_history(), helper::get_version_history(),
    lesson::get_version_history(), lessons::get_version_history(), word_list::get_version_history(),
    menu_dialog::get_version_history() })
  {
    check(!v.empty(), "A version history");
  }
}

void test_helper()
{
  const helper h;
  check(h.convert_to_escape("<>&'\"a") == "&lt;&gt;&amp;&apos;&quot;a", "Escape characters");
  check(h.enumerate("ab") == "a and b", "Enumerate two characters");
  check(h.enumerate("a") == "a", "Enumerate one character");
  check(!h.enumerate("abc").empty(), "Enumerate three characters");
}

void test_word_list()
{
  std::mt19937 rng_engine(42);
  const word_list w("asdfjkl;", "gh", rng_engine);
  check(get_lesson_index(w) == get_lesson_index(w.get_chars_in_lesson()), "Get the lesson index");
}

void test_menu_dialog()
{
  menu_dialog d;
  check(d.execute( { "KTouchCppLessonsCreator", "--about" } ) == 0, "About");
  check(d.execute( { "KTouchCppLessonsCreator", "--help" } ) == 0, "Help");
  check(d.execute( { "KTouchCppLessonsCreator", "--version" } ) == 0, "Version");
  check(d.execute( { "KTouchCppLessonsCreator", "-r", "nonsense", "-e" } ) == 1, "Invalid RNG seed");
  const std::string filename = "ktouchcpplessonscreator_test.xml";
  check(d.execute( { "KTouchCppLessonsCreator", "-r", "42", "-o", filename } ) == 0, "Create a course in a file");
  check(ribi::fileio::FileIo().IsRegularFile(filename), "File is created");
  check(d.execute( { "KTouchCppLessonsCreator", "--rng_seed", "43", "--output_file", filename, "--silent" } ) == 0, "Create a course silently");
  std::remove(filename.c_str());
}

} //~namespace

int main()
{
  test_versions();
  test_helper();
  test_word_list();
  test_menu_dialog();
  if (n_errors != 0)
  {
    std::cerr << n_errors << " test(s) failed\n";
    return EXIT_FAILURE;
  }
  std::cout << "All tests passed\n";
  return EXIT_SUCCESS;
}
