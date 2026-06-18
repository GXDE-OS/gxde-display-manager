/*
 * Copyright (C) 2026 CharOfString <markus_verify@126.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include <sysexits.h>

#include "src/utils/logger/logger.h"
#include "src/backend/connection/connection.h"

int main(int argc, char* argv[]) {
  gxdm::utils::Logger::WriteLogWithTag(gxdm::utils::LogLevel::kInfo,
    "Frontend (Minimal)",
  "Work in progress", "This part is currently not ready yet.");

  bool is_greetd_ready = gxdm::backend::Connection::IsGreetdUp(true);
  if (!is_greetd_ready) {
    return EX_IOERR;
  }

  return EX_UNAVAILABLE;
}
