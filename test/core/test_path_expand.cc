#include "config.h"

#include "test/core/test_path_expand.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <unistd.h>

CPPUNIT_TEST_SUITE_REGISTRATION(TestPathExpand);

namespace core {
void path_expand(std::vector<std::string>* paths, const std::string& pattern);
}

using path_list = std::vector<std::string>;

void
TestPathExpand::setUp() {
  char temp_dir[] = "/tmp/rtorrent_test_expand_XXXXXX";

  CPPUNIT_ASSERT(mkdtemp(temp_dir) != nullptr);
  m_temp_dir = temp_dir;

  for (auto dir : {"/watch", "/other", "/closed", "/closed/watch"})
    std::filesystem::create_directory(m_temp_dir + dir);

  for (auto file : {"/watch/a.torrent", "/watch/b.torrent", "/watch/.c.torrent", "/watch/d.txt", "/watch/[e].torrent",
                    "/other/a.torrent", "/closed/watch/a.torrent"})
    std::ofstream(m_temp_dir + file) << "data";
}

void
TestPathExpand::tearDown() {
  std::filesystem::permissions(m_temp_dir + "/closed", std::filesystem::perms::owner_all);
  std::filesystem::remove_all(m_temp_dir);
}

path_list
TestPathExpand::expand(const std::string& pattern) {
  path_list paths;

  core::path_expand(&paths, m_temp_dir + pattern);
  std::sort(paths.begin(), paths.end());

  for (auto& path : paths)
    path = path.substr(m_temp_dir.size());

  return paths;
}

void
TestPathExpand::test_wildcard_in_last_component() {
  CPPUNIT_ASSERT((path_list{"/watch/[e].torrent", "/watch/a.torrent", "/watch/b.torrent"}) == expand("/watch/*.torrent"));
  CPPUNIT_ASSERT((path_list{"/watch/a.torrent", "/watch/b.torrent"}) == expand("/watch/?.torrent"));
}

void
TestPathExpand::test_wildcard_in_middle_component() {
  CPPUNIT_ASSERT((path_list{"/closed", "/other", "/watch"}) == expand("/*"));
  CPPUNIT_ASSERT((path_list{"/other/a.torrent", "/watch/a.torrent"}) == expand("/*/a.torrent"));
}

void
TestPathExpand::test_literal_path() {
  CPPUNIT_ASSERT((path_list{"/watch/a.torrent"}) == expand("/watch/a.torrent"));
  CPPUNIT_ASSERT((path_list{"/watch/a.torrent"}) == expand("//watch//a.torrent"));
}

void
TestPathExpand::test_missing_literal_component() {
  CPPUNIT_ASSERT(expand("/missing/*.torrent").empty());
  CPPUNIT_ASSERT(expand("/watch/missing.torrent").empty());
  CPPUNIT_ASSERT(expand("/watch/a.torrent/below").empty());
}

void
TestPathExpand::test_hidden_files() {
  CPPUNIT_ASSERT((path_list{"/watch/.c.torrent"}) == expand("/watch/.*.torrent"));
  CPPUNIT_ASSERT((path_list{"/watch/.c.torrent"}) == expand("/watch/.c.torrent"));
}

void
TestPathExpand::test_escaped_and_bracketed_components() {
  CPPUNIT_ASSERT((path_list{"/watch/[e].torrent"}) == expand("/watch/\\[e\\].torrent"));
  CPPUNIT_ASSERT((path_list{"/watch/a.torrent", "/watch/b.torrent"}) == expand("/watch/[ab].torrent"));
}

void
TestPathExpand::test_literal_component_below_unreadable_directory() {
  if (geteuid() == 0)
    return;

  std::filesystem::permissions(m_temp_dir + "/closed", std::filesystem::perms::owner_exec);

  CPPUNIT_ASSERT((path_list{"/closed/watch/a.torrent"}) == expand("/closed/watch/*.torrent"));
}
