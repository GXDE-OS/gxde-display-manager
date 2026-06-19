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
#include <iostream>

#include "src/utils/logger/logger.h"
#include "src/backend/connection/connection.h"
#include "src/backend/sessions/sessions.h"
#include "src/backend/users/users.h"

int main(int argc, char* argv[]) {
  gxdm::utils::Logger::WriteLogWithTag(gxdm::utils::LogLevel::kInfo,
    "Frontend (Minimal)",
  "Work in progress", "This part is currently not ready yet.");

  bool is_greetd_ready = gxdm::backend::Connection::IsGreetdUp(true);
  if (!is_greetd_ready) {
    // return EX_IOERR;
  }

  auto* session_helper = new gxdm::backend::Sessions(true);
  auto sessions_name = session_helper->GetSessionNameList();
  auto session_hash_table = session_helper->GetSessionHashTable();

  for (int i = 0; i < sessions_name.size(); i++) {
    std::cout << i << ":" << sessions_name.at(i) << std::endl;
  }

  auto* users_helper = new gxdm::backend::Users();
  auto user_list = users_helper->GetUserList();

  for (const auto& pair : user_list) {
    std::cout << pair.first << " (" << pair.second << ")" << std::endl;
  }

  return EX_UNAVAILABLE;
}
