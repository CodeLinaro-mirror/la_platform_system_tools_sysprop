/*
 * Copyright (C) 2018 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <unistd.h>
#include <string>

#include <android-base/file.h>
#include <android-base/scopeguard.h>
#include <android-base/test_utils.h>
#include <gtest/gtest.h>

#include "CppGen.h"

using namespace std::string_literals;

void VerifyCppGenFull(const std::string& filename,
                      const std::string& expected_header_file,
                      const std::string& expected_public_header_file,
                      const std::string& expected_source_file) {
  std::string sysprop_path =
      android::base::GetExecutableDirectory() + "/tests/" + filename;
  std::string expected_header_path = android::base::GetExecutableDirectory() +
                                     "/tests/" + expected_header_file;
  std::string expected_public_header_path =
      android::base::GetExecutableDirectory() + "/tests/" +
      expected_public_header_file;
  std::string expected_source_path = android::base::GetExecutableDirectory() +
                                     "/tests/" + expected_source_file;

  TemporaryDir temp_dir;

  ASSERT_RESULT_OK(GenerateCppFiles(sysprop_path, temp_dir.path,
                                    temp_dir.path + "/public"s, temp_dir.path,
                                    "properties/TestProperties.sysprop.h"));

  std::string header_output_path = temp_dir.path + "/TestProperties.sysprop.h"s;
  std::string public_header_output_path =
      temp_dir.path + "/public/TestProperties.sysprop.h"s;
  std::string source_output_path =
      temp_dir.path + "/TestProperties.sysprop.cpp"s;

  auto generated_file_deleter = android::base::make_scope_guard([&] {
    unlink(header_output_path.c_str());
    unlink(public_header_output_path.c_str());
    unlink(source_output_path.c_str());
  });

  std::string header_output;
  ASSERT_TRUE(android::base::ReadFileToString(header_output_path,
                                              &header_output, true));
  std::string expected_header;
  ASSERT_TRUE(android::base::ReadFileToString(expected_header_path,
                                              &expected_header, true));
  EXPECT_EQ(header_output, expected_header);

  std::string public_header_output;
  ASSERT_TRUE(android::base::ReadFileToString(public_header_output_path,
                                              &public_header_output, true));
  std::string expected_public_header;
  ASSERT_TRUE(android::base::ReadFileToString(expected_public_header_path,
                                              &expected_public_header, true));
  EXPECT_EQ(public_header_output, expected_public_header);

  std::string source_output;
  ASSERT_TRUE(android::base::ReadFileToString(source_output_path,
                                              &source_output, true));
  std::string expected_source;
  ASSERT_TRUE(android::base::ReadFileToString(expected_source_path,
                                              &expected_source, true));
  EXPECT_EQ(source_output, expected_source);
}

TEST(SyspropTest, CppGenTest_Full) {
  VerifyCppGenFull("TestProperties.sysprop",
                   "testdata/TestProperties.sysprop.h.expected",
                   "testdata/TestProperties.sysprop.public.h.expected",
                   "testdata/TestProperties.sysprop.cpp.expected");
}
