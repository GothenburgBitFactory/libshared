////////////////////////////////////////////////////////////////////////////////
//
// Copyright 2016 - 2017, 2019 - 2021, 2023, 2026, Gothenburg Bit Factory.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included
// in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
// OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
// THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
// https://opensource.org/license/mit
//
////////////////////////////////////////////////////////////////////////////////

#include <shared.h>
#include <test.h>

////////////////////////////////////////////////////////////////////////////////
int main (int, char**)
{
  UnitTest t (270);

  // void wrapText (std::vector <std::string>& lines, const std::string& text, const int width, bool hyphenate)
  std::string text = "This is a test of the line wrapping code.";
  std::vector <std::string> lines;
  wrapText (lines, text, 10, true);
  t.is (lines.size (), (size_t) 5, "wrapText 'This is a test of the line wrapping code.' -> total 5 lines");
  t.is (lines[0], "This is a",     "wrapText line 0 -> 'This is a'");
  t.is (lines[1], "test of",       "wrapText line 1 -> 'test of'");
  t.is (lines[2], "the line",      "wrapText line 2 -> 'the line'");
  t.is (lines[3], "wrapping",      "wrapText line 3 -> 'wrapping'");
  t.is (lines[4], "code.",         "wrapText line 4 -> 'code.'");

  text = "This ☺ is a test of utf8 line extraction.";
  lines.clear ();
  wrapText (lines, text, 7, true);
  t.is (lines.size (), (size_t) 7, "wrapText 'This ☺ is a test of utf8 line extraction.' -> total 7 lines");
  t.is (lines[0], "This ☺",        "wrapText line 0 -> 'This ☺'");
  t.is (lines[1], "is a",          "wrapText line 1 -> 'is a'");
  t.is (lines[2], "test of",       "wrapText line 2 -> 'test of'");
  t.is (lines[3], "utf8",          "wrapText line 3 -> 'utf8'");
  t.is (lines[4], "line",          "wrapText line 4 -> 'line'");
  t.is (lines[5], "extrac-",       "wrapText line 5 -> 'extrac-'");
  t.is (lines[6], "tion.",         "wrapText line 6 -> 'tion.'");

  text = "😍tag_test😍 测试 测试";  // wide characters
  lines.clear ();
  wrapText (lines, text, 4, false);
  t.is (lines.size (), (size_t) 5, "wrapText '😍tag_test😍 测试 测试' -> 5 lines");
  t.is (lines[0], "😍ta", "wrapText line 0 -> '😍ta'");
  t.is (lines[1], "g_te", "wrapText line 1 -> 'g_te'");
  t.is (lines[2], "st😍", "wrapText line 2 -> 'st😍'");
  t.is (lines[3], "测试", "wrapText line 3 -> '测试'");
  t.is (lines[4], "测试", "wrapText line 4 -> '测试'");

  text = "😍tag_test😍 测试 测试";  // wide characters, single column
  lines.clear ();
  wrapText (lines, text, 1, false);
  t.is (lines.size (), (size_t) 14, "wrapText '😍tag_test😍 测试 测试' -> 14 lines");
  t.is (lines[0], ".", "wrapText line 0 -> '.'");
  t.is (lines[1], "t", "wrapText line 1 -> 't'");
  t.is (lines[2], "a", "wrapText line 2 -> 'a'");
  t.is (lines[3], "g", "wrapText line 3 -> 'g'");
  t.is (lines[4], "_", "wrapText line 4 -> '_'");
  t.is (lines[5], "t", "wrapText line 5 -> 't'");
  t.is (lines[6], "e", "wrapText line 6 -> 'e'");
  t.is (lines[7], "s", "wrapText line 7 -> 's'");
  t.is (lines[8], "t", "wrapText line 8 -> 't'");
  t.is (lines[9], ".", "wrapText line 9 -> '.'");
  t.is (lines[10], ".", "wrapText line 10 -> '.'");
  t.is (lines[11], ".", "wrapText line 11 -> '.'");
  t.is (lines[12], ".", "wrapText line 12 -> '.'");
  t.is (lines[13], ".", "wrapText line 13 -> '.'");

  text = "😍tag_test😍 测试 测试";  // wide characters, hyphenation
  lines.clear ();
  wrapText (lines, text, 11, true);
  t.is (lines.size (), (size_t) 3, "wrapText '😍tag_test😍 测试 测试' -> 3 lines");
  t.is (lines[0], "😍tag_test-", "wrapText line 0 -> '😍tag_test-'");
  t.is (lines[1], "😍 测试", "wrapText line 1 -> '😍 测试'");
  t.is (lines[2], "测试", "wrapText line 2 -> '测试'");

  text = " 测试 测试";  // initial space, wide characters, two columns
  lines.clear ();
  wrapText (lines, text, 2, false);
  t.is (lines.size (), (size_t) 5, "wrapText ' 测试 测试' -> 5 lines");
  t.is (lines[0], "", "wrapText line 0 -> ''");
  t.is (lines[1], "测", "wrapText line 1 -> '测'");
  t.is (lines[2], "试", "wrapText line 2 -> '试'");
  t.is (lines[3], "测", "wrapText line 3 -> '测'");
  t.is (lines[4], "试", "wrapText line 4 -> '试'");

  text = " 测试 测试";  // initial space, wide characters, two columns, hyphenation
  lines.clear ();
  wrapText (lines, text, 2, true);
  t.is (lines.size (), (size_t) 5, "wrapText ' 测试 测试' -> 5 lines");
  t.is (lines[0], "", "wrapText line 0 -> ''");
  t.is (lines[1], "测", "wrapText line 1 -> '测'");
  t.is (lines[2], "试", "wrapText line 2 -> '试'");
  t.is (lines[3], "测", "wrapText line 3 -> '测'");
  t.is (lines[4], "试", "wrapText line 4 -> '试'");

  text = " 测试 测试";  // initial space, wide characters, three columns, hyphenation
  lines.clear ();
  wrapText (lines, text, 3, true);
  t.is (lines.size (), (size_t) 4, "wrapText ' 测试 测试' -> 4 lines");
  t.is (lines[0], " 测", "wrapText line 0 -> ' 测'");
  t.is (lines[1], "试", "wrapText line 2 -> '试'");
  t.is (lines[2], "测-", "wrapText line 3 -> '测-'");
  t.is (lines[3], "试", "wrapText line 4 -> '试'");

  // combining diacritics (i.e. zero-width characters), two columns, hyphenation
  text = "São.Sebastião";
  lines.clear ();
  wrapText (lines, text, 2, true);
  t.is (lines.size (), (size_t) 12, "wrapText '' -> 12 lines");
  t.is (lines[0], "S-", "wrapText line 0 -> 'S-'");
  t.is (lines[1], "ã-", "wrapText line 1 -> 'ã-'");
  t.is (lines[2], "o-", "wrapText line 2 -> ''");
  t.is (lines[3], ".-", "wrapText line 3 -> ''");
  t.is (lines[4], "S-", "wrapText line 4 -> ''");
  t.is (lines[5], "e-", "wrapText line 5 -> ''");
  t.is (lines[6], "b-", "wrapText line 6 -> ''");
  t.is (lines[7], "a-", "wrapText line 7 -> ''");
  t.is (lines[8], "s-", "wrapText line 8 -> ''");
  t.is (lines[9], "t-", "wrapText line 9 -> ''");
  t.is (lines[10], "i-", "wrapText line 10 -> ''");
  t.is (lines[11], "ão", "wrapText line 11 -> 'ão'");

  text = "durr        hurr";  // internal run of spaces
  lines.clear ();
  wrapText (lines, text, 6, false);
  t.is (lines.size (), (size_t) 3, "wrapText 'durr        hurr' -> 3 lines");
  t.is (lines[0], "durr", "wrapText line 0 -> 'durr'");
  t.is (lines[1], "", "wrapText line 1 -> ''");
  t.is (lines[2], " hurr", "wrapText line 2 -> ' hurr'");

  text = "one two three\n  four";
  lines.clear ();
  wrapText (lines, text, 13, true);
  t.is (lines.size (), (size_t) 2, "wrapText 'one two three\\n  four' -> 2 lines");
  t.is (lines[0], "one two three", "wrapText line 0 -> 'one two three'");
  t.is (lines[1], "  four",        "wrapText line 1 -> '  four'");

  // void extractLine (std::string& text, std::string& line, int length, bool hyphenate, unsigned int& offset)
  text = "This ☺ is a test of utf8 line extraction.";
  std::size_t offset = 0;
  std::string line;
  extractLine (line, text, 7, true, offset);
  t.is (line, "This ☺", "extractLine 7 'This ☺ is a test of utf8 line extraction.' -> 'This ☺'");

  // void extractLine (std::string& text, std::string& line, int length, bool hyphenate, unsigned int& offset)
  text = "line 1\nlengthy second line that exceeds width";
  offset = 0;
  extractLine (line, text, 10, true, offset);
  t.is (line, "line 1", "extractLine 10 'line 1\\nlengthy second line that exceeds width' -> 'line 1'");

  extractLine (line, text, 10, true, offset);
  t.is (line, "lengthy", "extractLine 10 'lengthy second line that exceeds width' -> 'lengthy'");

  extractLine (line, text, 10, true, offset);
  t.is (line, "second", "extractLine 10 'second line that exceeds width' -> 'second'");

  extractLine (line, text, 10, true, offset);
  t.is (line, "line that", "extractLine 10 'line that exceeds width' -> 'line that'");

  extractLine (line, text, 10, true, offset);
  t.is (line, "exceeds", "extractLine 10 'exceeds width' -> 'exceeds'");

  extractLine (line, text, 10, true, offset);
  t.is (line, "width", "extractLine 10 'width' -> 'width'");

  t.notok (extractLine (line, text, 10, true, offset), "extractLine 10 '' -> ''");

  text = "AAAAAAAAAABBBBBBBBBB";
  offset = 0;
  extractLine (line, text, 10, true, offset);
  t.is (line, "AAAAAAAAA-", "extractLine hyphenated unbreakable line");
  t.diag (line);

  text = "abc\n";
  offset = 3;
  t.ok (extractLine(line, text, 10, true, offset), "extractLine succeeds at trailing newline");
  t.is (line, "", "recognized newline as a line ending");
  t.is (offset, 4u, "incremented offset");

  text = std::string("abc\0", 4);
  offset = 3;
  t.is (text.length(), (size_t)4, "trailing NUL included in string length");
  t.ok (extractLine(line, text, 10, true, offset), "extractLine succeeds at NUL");
  t.is (line, "", "recognized NUL as a line ending");
  t.is (offset, 4u, "incremented ofset");

/*
  TODO Resolve above against below, from Taskwarrior 2.6.0

  // void extractLine (std::string& text, std::string& line, int length, bool hyphenate, unsigned int& offset)
  std::string text = "This ☺ is a test of utf8 line extraction.";
  unsigned int offset = 0;
  std::string line;
  extractLine (line, text, 7, true, offset);
  t.is (line, "This ☺", "extractLine 7 'This ☺ is a test of utf8 line extraction.' -> 'This ☺'");

  // void extractLine (std::string& text, std::string& line, int length, bool hyphenate, unsigned int& offset)
  text = "line 1\nlengthy second line that exceeds width";
  offset = 0;
  extractLine (line, text, 10, true, offset);
  t.is (line, "line 1", "extractLine 10 'line 1\\nlengthy second line that exceeds width' -> 'line 1'");

  extractLine (line, text, 10, true, offset);
  t.is (line, "lengthy", "extractLine 10 'lengthy second line that exceeds width' -> 'lengthy'");

  extractLine (line, text, 10, true, offset);
  t.is (line, "second", "extractLine 10 'second line that exceeds width' -> 'second'");

  extractLine (line, text, 10, true, offset);
  t.is (line, "line that", "extractLine 10 'line that exceeds width' -> 'line that'");

  extractLine (line, text, 10, true, offset);
  t.is (line, "exceeds", "extractLine 10 'exceeds width' -> 'exceeds'");

  extractLine (line, text, 10, true, offset);
  t.is (line, "width", "extractLine 10 'width' -> 'width'");

  t.notok (extractLine (line, text, 10, true, offset), "extractLine 10 '' -> ''");

  text = "AAAAAAAAAABBBBBBBBBB";
  offset = 0;
  extractLine (line, text, 10, true, offset);
  t.is (line, "AAAAAAAAA-", "extractLine hyphenated unbreakable line 'AAAAAAAAAABBBBBBBBBB'/10 -> 'AAAAAAAAA-'");

  extractLine (line, text, 10, true, offset);
  t.is (line, "ABBBBBBBB-", "extractLine hyphenated unbreakable line 'AAAAAAAAAABBBBBBBBBB'/10 -> 'ABBBBBBBB-'");

  extractLine (line, text, 10, true, offset);
  t.is (line, "BB", "extractLine hyphenated unbreakable line 'AAAAAAAAAABBBBBBBBBB'/10 -> 'BB'");

  text = "4444 333  ";
  offset = 0;
  while (extractLine (line, text, 9, true, offset))
    std::cout << "# line '" << line << "' offset " << offset << "\n";
*/

  // std::vector <std::string> split (const std::string& input, const char delimiter)
  std::string unsplit;
  std::vector <std::string> items = split (unsplit, '-');
  t.is (items.size (), (size_t) 0, "split '' '-' -> 0 items");

  unsplit = "a";
  items = split (unsplit, '-');
  t.is (items.size (), (size_t) 1, "split 'a' '-' -> 1 item");
  t.is (items[0], "a",             "split 'a' '-' -> 'a'");

  items = split (unsplit, '-');
  t.is (items.size (), (size_t) 1, "split 'a' '-' -> 1 item");
  t.is (items[0], "a",             "split 'a' '-' -> 'a'");

  unsplit = "-";
  items = split (unsplit, '-');
  t.is (items.size (), (size_t) 2, "split '-' '-' -> '' ''");
  t.is (items[0], "",              "split '-' '-' -> [0] ''");
  t.is (items[1], "",              "split '-' '-' -> [1] ''");

  unsplit = "-a-bc--def";
  items = split (unsplit, '-');
  t.is (items.size (), (size_t) 5, "split '-a-bc--def' '-' -> '' 'a' 'bc' '' 'def'");
  t.is (items[0], "",              "split '-a-bc--def' '-' -> [0] ''");
  t.is (items[1], "a",             "split '-a-bc--def' '-' -> [1] 'a'");
  t.is (items[2], "bc",            "split '-a-bc--def' '-' -> [2] 'bc'");
  t.is (items[3], "",              "split '-a-bc--def' '-' -> [3] ''");
  t.is (items[4], "def",           "split '-a-bc--def' '-' -> [4] 'def'");

  // std::vector <std::string> split (const std::string& input);
  unsplit = "";
  items = split (unsplit);
  t.is (items.size (), (size_t) 0, "split '' -> 0 items");

  unsplit = "abc";
  items = split (unsplit);
  t.is (items.size (), (size_t) 1, "split 'abc' -> 1 item");
  t.is (items[0], "abc",           "split 'abc' -> [0] 'abc'");

  unsplit = "a b c";
  items = split (unsplit);
  t.is (items.size (), (size_t) 3, "split 'a b c' -> 3 items");
  t.is (items[0], "a",             "split 'a b c' -> [0] 'a'");
  t.is (items[1], "b",             "split 'a b c' -> [1] 'b'");
  t.is (items[2], "c",             "split 'a b c' -> [2] 'c'");

  unsplit = "  a   b   c  ";
  items = split (unsplit);
  t.is (items.size (), (size_t) 3, "split '  a  b  c  ' -> 3 items");
  t.is (items[0], "a",             "split '  a  b  c  ' -> [0] 'a'");
  t.is (items[1], "b",             "split '  a  b  c  ' -> [1] 'b'");
  t.is (items[2], "c",             "split '  a  b  c  ' -> [2] 'c'");

  // std::string join (const std::string&r, const std::vector<int>&)
  // std::string join (const std::string&r, const std::vector<std::string>&)
  std::vector <std::string> unjoined;
  std::string joined;

  joined = join ("", unjoined);
  t.is (joined.length (), (size_t) 0,  "join -> length 0");
  t.is (joined,           "",          "join -> ''");

  unjoined = {"", "a", "bc", "def"};
  joined = join ("", unjoined);
  t.is (joined.length (), (size_t) 6, "join '' 'a' 'bc' 'def' -> length 6");
  t.is (joined,           "abcdef",   "join '' 'a' 'bc' 'def' -> 'abcdef'");

  joined = join ("-", unjoined);
  t.is (joined.length (), (size_t) 9,  "join '' - 'a' - 'bc' - 'def' -> length 9");
  t.is (joined,           "-a-bc-def", "join '' - 'a' - 'bc' - 'def' -> '-a-bc-def'");

  std::vector <int> unjoined_ints {1, 2, 3, 4};
  t.is (join ("-", unjoined_ints), "1-2-3-4", "join 1 - 2 - 3 - 4 -> '1-2-3-4'");

  // std::string trim (const std::string&);
  t.is (trim ("one"),     "one",   "trim 'one' --> 'one'");
  t.is (trim ("  one"),   "one",   "trim '  one' --> 'one'");
  t.is (trim ("one  "),   "one",   "trim 'one  ' --> 'one'");
  t.is (trim ("  one  "), "one",   "trim '  one  ' --> 'one'");
  t.is (trim (""),        "",      "trim '' --> ''");
  t.is (trim (" \t\r\f\nfoo\n\f\r\t "), "foo",
                                   "trim ' \t\r\f\nfoo\n\f\r\t ' --> 'foo'");

  t.is (trim ("abcdedcba", "abc"), "ded", "trim 'abcdedcba', 'abc' --> 'ded'");

  // std::string ltrim (const std::string&);
  t.is (ltrim ("one"),     "one",   "ltrim 'one' --> 'one'");
  t.is (ltrim ("  one"),   "one",   "ltrim '  one' --> 'one'");
  t.is (ltrim ("one  "),   "one  ", "ltrim 'one  ' --> 'one  '");
  t.is (ltrim ("  one  "), "one  ", "ltrim '  one  ' --> 'one  '");
  t.is (ltrim (""),        "",      "ltrim '' --> ''");
  t.is (ltrim ("  "),      "",      "ltrim '  ' --> ''");
  t.is (ltrim (" \t\r\f\nfoo\n\f\r\t "), "foo\n\f\r\t ",
                                    "ltrim ' \t\r\f\nfoo\n\f\r\t ' --> 'foo\\n\\f\\r\\t '");

  // std::string rtrim (const std::string&);
  t.is (rtrim ("one"),     "one",   "rtrim 'one' --> 'one'");
  t.is (rtrim ("  one"),   "  one", "rtrim '  one' --> '  one'");
  t.is (rtrim ("one  "),   "one",   "rtrim 'one  ' --> 'one'");
  t.is (rtrim ("  one  "), "  one", "rtrim '  one' --> '  one'");
  t.is (rtrim (""),        "",      "rtrim '' --> ''");
  t.is (rtrim ("  "),      "",      "rtrim '  ' --> ''");
  t.is (rtrim (" \t\r\f\nfoo\n\f\r\t "), " \t\r\f\nfoo",
                                    "rtrim ' \t\r\f\nfoo\n\f\r\t ' --> ' \\t\\r\\f\\nfoo'");

  // int longestWord (const std::string&)
  t.is (longestWord ("    "),                   0u, "longestWord (    ) --> 0");
  t.is (longestWord ("this is a test"),         4u, "longestWord (this is a test) --> 4");
  t.is (longestWord ("this is a better test"),  6u, "longestWord (this is a better test) --> 6");
  t.is (longestWord ("house Çirçös clown"),     6u, "longestWord (Çirçös) --> 6");

  // int longestLine (const std::string&)
  t.is (longestLine ("one two three four"),    18u, "longestLine (one two three four) --> 18");
  t.is (longestLine ("one\ntwo three four"),   14u, "longestLine (one\\ntwo three four) --> 14");
  t.is (longestLine ("one\ntwo\nthree\nfour"),  5u, "longestLine (one\\ntwo\\nthree\\nfour) --> 5");

  // bool compare (const std::string&, const std::string&, bool sensitive = true);
  t.notok (compare ("a", "b"), "compare 'a' : 'b' --> false");
  t.notok (compare ("a", ""),  "compare 'a' : ''  --> false");
  t.notok (compare ("", "b"),  "compare ''  : 'b' --> false");
  t.ok    (compare ("", ""),   "compare ''  : ''  --> true");
  t.notok (compare ("A", "a"),        "compare            'A' : 'a' --> false");
  t.notok (compare ("A", "a", true),  "compare sensitive  'A' : 'a' --> false");
  t.ok    (compare ("A", "a", false), "compare !sensitive 'A' : 'a' --> true");

  // bool closeEnough (const std::string&, const std::string&, unsigned int minLength = 0);
  t.ok (closeEnough ("foobar", "foobar"),      "closeEnough foobar == foobar");
  t.ok (closeEnough ("foobar", "foobar", 0),   "closeEnough foobar == foobar,0");
  t.ok (closeEnough ("foobar", "foobar", 1),   "closeEnough foobar == foobar,1");
  t.ok (closeEnough ("foobar", "foobar", 2),   "closeEnough foobar == foobar,2");
  t.ok (closeEnough ("foobar", "foobar", 3),   "closeEnough foobar == foobar,3");
  t.ok (closeEnough ("foobar", "foobar", 4),   "closeEnough foobar == foobar,4");
  t.ok (closeEnough ("foobar", "foobar", 5),   "closeEnough foobar == foobar,5");
  t.ok (closeEnough ("foobar", "foobar", 6),   "closeEnough foobar == foobar,6");
  t.ok (closeEnough ("foobar", "foo",    3),   "closeEnough foobar == foo,3");

  // int matchLength (const std::string&, const std::string&, unsigned int minLength = 0);
  t.is (matchLength ("",       "foobar"), 0u, "matchLength '' == foobar --> 0");
  t.is (matchLength ("f",      "foobar"), 1u, "matchLength f == foobar --> 1");
  t.is (matchLength ("fo",     "foobar"), 2u, "matchLength fo == foobar --> 2");
  t.is (matchLength ("foo",    "foobar"), 3u, "matchLength foo == foobar --> 3");
  t.is (matchLength ("foob",   "foobar"), 4u, "matchLength foob == foobar --> 4");
  t.is (matchLength ("fooba",  "foobar"), 5u, "matchLength fooba == foobar --> 5");
  t.is (matchLength ("foobar", "foobar"), 6u, "matchLength foobar == foobar --> 6");
  t.is (matchLength ("foobar", "fooba"),  5u, "matchLength foobar == fooba --> 5");
  t.is (matchLength ("foobar", "foob"),   4u, "matchLength foobar == foob --> 4");
  t.is (matchLength ("foobar", "foo"),    3u, "matchLength foobar == foo --> 3");
  t.is (matchLength ("foobar", "fo"),     2u, "matchLength foobar == fo --> 2");
  t.is (matchLength ("foobar", "f"),      1u, "matchLength foobar == f --> 1");
  t.is (matchLength ("foobar", ""),       0u, "matchLength foobar == '' --> 0");

  t.is (matchLength ("foobar", "foodmixer"), 3u, "matchLength foobar == foodmixer --> 3");
  t.is (matchLength ("foodmixer", "foobar"), 3u, "matchLength foodmixer == foobar --> 3");

  // std::string lowerCase (const std::string&);
  t.is (lowerCase (""),   "",   "lowerCase '' --> ''");
  t.is (lowerCase ("a"),  "a",  "lowerCase 'a' --> 'a'");
  t.is (lowerCase ("aA"), "aa", "lowerCase 'aA' --> 'aa'");
  t.is (lowerCase ("A"),  "a",  "lowerCase 'A' --> 'a'");
  t.is (lowerCase ("$"),  "$",  "lowerCase '$' --> '$'");

  // std::string upperCase (const std::string&);
  t.is (upperCase (""),   "",   "upperCase '' --> ''");
  t.is (upperCase ("a"),  "A",  "upperCase 'a' --> 'A'");
  t.is (upperCase ("aA"), "AA", "upperCase 'aA' --> 'AA'");
  t.is (upperCase ("A"),  "A",  "upperCase 'A' --> 'A'");
  t.is (upperCase ("$"),  "$",  "upperCase '$' --> '$'");

  // std::string upperCaseFirst (const std::string&);
  t.is (upperCaseFirst (""),   "",   "upperCaseFirst '' --> ''");
  t.is (upperCaseFirst ("a"),  "A",  "upperCaseFirst 'a' --> 'A'");
  t.is (upperCaseFirst ("A"),  "A",  "upperCaseFirst 'A' --> 'A'");
  t.is (upperCaseFirst ("aa"), "Aa", "upperCaseFirst 'aa' --> 'Aa'");
  t.is (upperCaseFirst ("$"),  "$",  "upperCaseFirst '$' --> '$'");

  // std::string str_replace (const std::string&, const std::string&, const std::string&);
  std::string input = "Lorem ipsum dolor sit amet, est aliquip scaevola dignissim in, vim nominavi electram te.";
  t.is (str_replace (input, "x", "X"),
        "Lorem ipsum dolor sit amet, est aliquip scaevola dignissim in, vim nominavi electram te.",
        "str_replace 'x' -- 'X' (NOP)");

  t.is (str_replace (input, "e", "E"),
        "LorEm ipsum dolor sit amEt, Est aliquip scaEvola dignissim in, vim nominavi ElEctram tE.",
        "str_replace 'e' -- 'E'");

  // std::string::size_type find (const std::string&, const std::string&, bool sensitive = true);
  // std::string::size_type find (const std::string&, const std::string&, std::string::size_type, bool sensitive = true);
  // Make sure degenerate cases are handled.
  t.is ((int) find ("foo", ""), (int) 0,                           "find foo !contains ''");
  t.is ((int) find ("", "foo"), (int) std::string::npos,           "find '' !contains foo");

  // Make sure the default is case-sensitive.
  t.is ((int) find ("foo", "fo"), 0,                               "find foo contains fo");
  t.is ((int) find ("foo", "FO"), (int) std::string::npos,         "find foo !contains fo");

  // Test case-sensitive.
  t.is ((int) find ("foo", "xx", true), (int) std::string::npos,   "find foo !contains xx");
  t.is ((int) find ("foo", "oo", true), 1,                         "find foo contains oo");

  t.is ((int) find ("foo", "fo", true), 0,                         "find foo contains fo");
  t.is ((int) find ("foo", "FO", true), (int) std::string::npos,   "find foo !contains fo");
  t.is ((int) find ("FOO", "fo", true), (int) std::string::npos,   "find foo !contains fo");
  t.is ((int) find ("FOO", "FO", true), 0,                         "find foo contains fo");

  // Test case-insensitive.
  t.is ((int) find ("foo", "xx", false),  (int) std::string::npos, "find foo !contains xx (caseless)");
  t.is ((int) find ("foo", "oo", false),  1,                       "find foo contains oo (caseless)");

  t.is ((int) find ("foo", "fo", false),  0,                       "find foo contains fo (caseless)");
  t.is ((int) find ("foo", "FO", false),  0,                       "find foo contains FO (caseless)");
  t.is ((int) find ("FOO", "fo", false),  0,                       "find FOO contains fo (caseless)");
  t.is ((int) find ("FOO", "FO", false),  0,                       "find FOO contains FO (caseless)");

  // Test start offset.
  t.is ((int) find ("one two three", "e",  3, true), (int) 11,     "find offset obeyed");
  t.is ((int) find ("one two three", "e", 11, true), (int) 11,     "find offset obeyed");

  t.is ((int) find ("one two three", "e",  3, false), (int) 11,    "find offset obeyed");
  t.is ((int) find ("one two three", "e", 11, false), (int) 11,    "find offset obeyed");

  // Test osName actually recognizes OS.
  t.ok (osName () != "<unknown>",                                  "osName: Recognizes OS as: " + osName ());

  // Test cppCompliance actually recognizes compliance level.
  t.ok (cppCompliance () != "non-compliant",                       "cppCompliance: Recognizes compiler compliance level as: " + cppCompliance ());

  // Test IPv4/IPv6 address parsing.
  std::string address;
  int port;
  input = "127.0.0.1";
  t.ok    (isIPv4Address (input, address, port),           "isIPv4Address " + input + " --> yes");
  t.is    (address, "127.0.0.1",                           "isIPv4Address " + input + " --> address correct");
  t.is    (port, 0,                                        "isIPv4Address " + input + " --> port correct");
  t.notok (isIPv6Address (input, address, port),           "isIPv6Address " + input + " --> no");

  input = "127.0.0.1:80";
  t.ok    (isIPv4Address (input, address, port),           "isIPv4Address " + input + " --> yes");
  t.is    (address, "127.0.0.1",                           "isIPv4Address " + input + " --> address correct");
  t.is    (port, 80,                                       "isIPv4Address " + input + " --> port correct");
  t.notok (isIPv6Address (input, address, port),           "isIPv6Address " + input + " --> no");

  input = "::1";
  t.notok (isIPv4Address (input, address, port),           "isIPv4Address " + input + " --> no");
  t.ok    (isIPv6Address (input, address, port),           "isIPv6Address " + input + " --> yes");
  t.is    (address, "::1",                                 "isIPv6Address " + input + " --> address correct");
  t.is    (port, 0,                                        "isIPv6Address " + input + " --> port correct");

  input = "[::1]:80";
  t.notok (isIPv4Address (input, address, port),           "isIPv4Address " + input + " --> no");
  t.ok    (isIPv6Address (input, address, port),           "isIPv6Address " + input + " --> yes");
  t.is    (address, "::1",                                 "isIPv6Address " + input + " --> address correct");
  t.is    (port, 80,                                       "isIPv6Address " + input + " --> port correct");

  input = "2605:2700:0:3::4713:93e3";
  t.notok (isIPv4Address (input, address, port),           "isIPv4Address " + input + " --> no");
  t.ok    (isIPv6Address (input, address, port),           "isIPv6Address " + input + " --> yes");
  t.is    (address, "2605:2700:0:3::4713:93e3",            "isIPv6Address " + input + " --> address correct");
  t.is    (port, 0,                                        "isIPv6Address " + input + " --> port correct");

  input = "[2605:2700:0:3::4713:93e3]:80";
  t.notok (isIPv4Address (input, address, port),           "isIPv4Address " + input + " --> no");
  t.ok    (isIPv6Address (input, address, port),           "isIPv6Address " + input + " --> yes");
  t.is    (address, "2605:2700:0:3::4713:93e3",            "isIPv6Address " + input + " --> address correct");
  t.is    (port, 80,                                       "isIPv6Address " + input + " --> port correct");

  input = "2001:db8:85a3:0:0:8a2e:370:7334";
  t.notok (isIPv4Address (input, address, port),            "isIPv4Address " + input + " --> no");
  t.ok    (isIPv6Address (input, address, port),            "isIPv6Address " + input + " --> yes");
  t.is    (address, "2001:db8:85a3:0:0:8a2e:370:7334",      "isIPv6Address " + input + " --> address correct");
  t.is    (port, 0,                                         "isIPv6Address " + input + " --> port correct");

  input = "2001:db8:85a3::8a2e:370:7334";
  t.notok (isIPv4Address (input, address, port),            "isIPv4Address " + input + " --> no");
  t.ok    (isIPv6Address (input, address, port),            "isIPv6Address " + input + " --> yes");
  t.is    (address, "2001:db8:85a3::8a2e:370:7334",         "isIPv6Address " + input + " --> address correct");
  t.is    (port, 0,                                         "isIPv6Address " + input + " --> port correct");

  input = "[2001:db8:85a3:8d3:1319:8a2e:370:7348]:443";
  t.notok (isIPv4Address (input, address, port),            "isIPv4Address " + input + " --> no");
  t.ok    (isIPv6Address (input, address, port),            "isIPv6Address " + input + " --> yes");
  t.is    (address, "2001:db8:85a3:8d3:1319:8a2e:370:7348", "isIPv6Address " + input + " --> address correct");
  t.is    (port, 443,                                       "isIPv6Address " + input + " --> port correct");

  input = "::ffff:192.168.0.1";
  t.notok (isIPv4Address (input, address, port),            "isIPv4Address " + input + " --> no");
  t.ok    (isIPv6Address (input, address, port),            "isIPv6Address " + input + " --> yes");
  t.is    (address, "::ffff:192.168.0.1",                   "isIPv6Address " + input + " --> address correct");
  t.is    (port, 0,                                         "isIPv6Address " + input + " --> port correct");

  input = "[::ffff:71.19.147.227]:80";
  t.notok (isIPv4Address (input, address, port),            "isIPv4Address " + input + " --> no");
  t.ok    (isIPv6Address (input, address, port),            "isIPv6Address " + input + " --> yes");
  t.is    (address, "::ffff:71.19.147.227",                 "isIPv6Address " + input + " --> address correct");
  t.is    (port, 80,                                        "isIPv6Address " + input + " --> port correct");

  input = "::";
  t.notok (isIPv4Address (input, address, port),            "isIPv4Address " + input + " --> no");
  t.ok    (isIPv6Address (input, address, port),            "isIPv6Address " + input + " --> yes");
  t.is    (address, "::",                                   "isIPv6Address " + input + " --> address correct");
  t.is    (port, 00,                                        "isIPv6Address " + input + " --> port correct");

  return 0;
}

////////////////////////////////////////////////////////////////////////////////
