/* Copyright (C) 2026 MarcusPy827
 * This program is free software: you can redistribute it and/or modify it 
 * under the terms of the GNU General Public License as published by the Free 
 * Software Foundation, version 3.
 * 
 * This program is distributed in the hope that it will be useful, but WITHOUT 
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or 
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for 
 * more details.
 * 
 * You should have received a copy of the GNU General Public License along with
 * this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include <QString>

#include "gtest/gtest.h"
#include "absl/log/log.h"
#include "absl/log/check.h"
#include "absl/strings/str_format.h"
#include "absl/strings/str_cat.h"

#include "src/utils/color_palette_wrapper/color_palette_wrapper.h"

namespace flake {
namespace eval {
namespace {
bool VerifyValidHex(const QString hex) {
  LOG(INFO) << absl::StrCat("Verifying hex string: ", hex.toStdString(), ".");
  QString sanitized;
  if (hex.startsWith("#")) {
    if (hex.length() != 7 && hex.length() != 9) {
      LOG(ERROR) << absl::StrCat("Invalid hex string length (with #): ",
        hex.length(), ".");
      return false;
    }
    sanitized = hex.mid(1);
  } else {
    if (hex.length() != 6 && hex.length() != 8) {
      LOG(ERROR) << absl::StrCat("Invalid hex string length (without #): ",
        hex.length(), ".");
      return false;
    }
    sanitized = hex;
  }

  for (const QChar& current_char : sanitized) {
    if (current_char >= '0' && current_char <= '9') {
      LOG(ERROR) << "Invalid character in hex string: "
        << current_char.toLatin1() << ".";
      continue;
    }
    if (current_char >= 'A' && current_char <= 'F') {
      LOG(ERROR) << "Invalid character in hex string: "
        << current_char.toLatin1() << ".";
      continue;
    }
    if (current_char >= 'a' && current_char <= 'f') {
      LOG(ERROR) << "Invalid character in hex string: "
        << current_char.toLatin1() << ".";
      continue;
    }
    return false;
  }

  LOG(INFO) << absl::StrCat("Hex string ", hex.toStdString(),
    " is valid.");
  return true;
}
}  // namespace

TEST(SystemAccentColorTest, GetPassedTestResult) {
  QString result_gen = utils::ColorPaletteWrapper::GetSystemHighlightColor()
    .name();
  EXPECT_TRUE(VerifyValidHex(result_gen));
}

}  // namespace eval
}  // namespace flake
