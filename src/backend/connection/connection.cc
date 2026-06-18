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

#include <cstdlib>

#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#include "src/backend/connection/connection.h"
#include "src/backend/global_def/global.h"
#include "src/utils/logger/logger.h"

namespace gxdm {
namespace backend {

/**
 * @brief Check if greetd is available & running.
  * 
  * @details It checks both if greetd socket is there & is connectable.
  * @param (none)
  * @return (bool) Is greetd socket avaliable.
  */
bool Connection::IsGreetdUp(bool report_success) {
  const char* kGreetdSockPath = std::getenv("GREETD_SOCK");
  if (!kGreetdSockPath) {
    utils::Logger::WriteLogWithTag(utils::LogLevel::kError, BACKEND_TAG,
      "Failed to get greetd socket path",
      "Please check if you have installed greetd or if greetd daemon "
      "is running.");
    return false;
  }

  int sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);
  if (sock_fd < 0) {
    utils::Logger::WriteLogWithTag(utils::LogLevel::kError, BACKEND_TAG,
      "Failed to get greetd socket",
      "Please check if you have installed greetd or if greetd daemon "
      "is running.");
    return false;
  }

  sockaddr_un addr{};
  addr.sun_family = AF_UNIX;
  strncpy(addr.sun_path, kGreetdSockPath, sizeof(addr.sun_path) - 1);
  int connect_status = connect(sock_fd, reinterpret_cast<sockaddr*>(&addr),
    sizeof(addr));
  close(sock_fd);

  if (connect_status != 0) {
    utils::Logger::WriteLogWithTag(utils::LogLevel::kError, BACKEND_TAG,
      "Failed to connect greetd socket",
      "Seems that greetd socket exists but connection failed.");
    return false;
  }

  if (report_success) {
    utils::Logger::WriteLogWithTag(utils::LogLevel::kOk, BACKEND_TAG,
      "Congratulations",
      "Greetd daemon check passed!");
  }

  return true;
}

}  // namespace backend
}  // namespace gxdm
