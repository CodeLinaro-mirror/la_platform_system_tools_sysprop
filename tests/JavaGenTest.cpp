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
#include <android-base/test_utils.h>
#include <gtest/gtest.h>

#include "JavaGen.h"

using namespace std::string_literals;

void VerifyJavaGenFull(const std::string& filename, sysprop::Scope scope,
                       const std::string& expected_file) {
  std::string sysprop_path =
      android::base::GetExecutableDirectory() + "/tests/" + filename;
  std::string expected_path =
      android::base::GetExecutableDirectory() + "/tests/" + expected_file;

  TemporaryDir temp_dir;

  ASSERT_RESULT_OK(GenerateJavaLibrary(sysprop_path, scope, temp_dir.path));

  std::string java_output_path =
      temp_dir.path + "/android/sysprop/test/TestProperties.java"s;

  std::string java_output;
  ASSERT_TRUE(
      android::base::ReadFileToString(java_output_path, &java_output, true));

  std::string expected_output;
  ASSERT_TRUE(
      android::base::ReadFileToString(expected_path, &expected_output, true));
  ASSERT_EQ(java_output, expected_output);
}

TEST(SyspropTest, JavaGenTest_Full_Internal) {
  VerifyJavaGenFull("TestProperties.sysprop", sysprop::Scope::Internal,
                    "testdata/TestProperties.java.internal.expected");
}

TEST(SyspropTest, JavaGenTest_Full_Public) {
  VerifyJavaGenFull("TestProperties.sysprop", sysprop::Scope::Public,
                    "testdata/TestProperties.java.public.expected");
}
