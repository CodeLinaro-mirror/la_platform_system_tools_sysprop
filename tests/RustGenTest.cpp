/* Copyright (C) 2023 The Android Open Source Project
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
#include <android-base/file.h>
#include <android-base/test_utils.h>
#include <gtest/gtest.h>
#include <unistd.h>

#include <string>

#include "RustGen.h"

using namespace std::string_literals;

void VerifyRustGenFull(const std::string& filename, sysprop::Scope scope,
                       const std::string& expected_file) {
  std::string sysprop_path =
      android::base::GetExecutableDirectory() + "/tests/" + filename;
  std::string expected_path =
      android::base::GetExecutableDirectory() + "/tests/" + expected_file;

  TemporaryDir temp_dir;
  std::string rust_output_path = temp_dir.path + "/mod.rs"s;

  ASSERT_RESULT_OK(GenerateRustLibrary(sysprop_path, scope, temp_dir.path));

  std::string rust_output;
  ASSERT_TRUE(
      android::base::ReadFileToString(rust_output_path, &rust_output, true));

  std::string expected_output;
  ASSERT_TRUE(
      android::base::ReadFileToString(expected_path, &expected_output, true));
  ASSERT_EQ(rust_output, expected_output);
}

TEST(SyspropTest, RustGenTest_Full_Internal) {
  VerifyRustGenFull("TestProperties.sysprop", sysprop::Scope::Internal,
                    "testdata/TestProperties.rs.internal.expected");
}

TEST(SyspropTest, RustGenTest_Full_Public) {
  VerifyRustGenFull("TestProperties.sysprop", sysprop::Scope::Public,
                    "testdata/TestProperties.rs.public.expected");
}
