#include "test/helpers/test_fixture.h"

#include <string>
#include <vector>

class TestPathExpand : public test_fixture {
  CPPUNIT_TEST_SUITE(TestPathExpand);

  CPPUNIT_TEST(test_wildcard_in_last_component);
  CPPUNIT_TEST(test_wildcard_in_middle_component);
  CPPUNIT_TEST(test_literal_path);
  CPPUNIT_TEST(test_missing_literal_component);
  CPPUNIT_TEST(test_hidden_files);
  CPPUNIT_TEST(test_escaped_and_bracketed_components);
  CPPUNIT_TEST(test_literal_component_below_unreadable_directory);

  CPPUNIT_TEST_SUITE_END();

public:
  void setUp();
  void tearDown();

  void test_wildcard_in_last_component();
  void test_wildcard_in_middle_component();
  void test_literal_path();
  void test_missing_literal_component();
  void test_hidden_files();
  void test_escaped_and_bracketed_components();
  void test_literal_component_below_unreadable_directory();

private:
  std::vector<std::string> expand(const std::string& pattern);

  std::string m_temp_dir;
};
