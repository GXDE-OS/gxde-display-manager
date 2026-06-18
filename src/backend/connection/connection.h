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

#ifndef SRC_BACKEND_CONNECTION_CONNECTION_H_
#define SRC_BACKEND_CONNECTION_CONNECTION_H_

namespace gxdm {
namespace backend {

class Connection {
 public:
  /**
   * @brief Check if greetd is available & running.
   * 
   * @details It checks both if greetd socket is there & is connectable.
   * @param (bool) report_success Prints out a log if connection is okay.
   *                              Defaulting to false.
   * @return (bool) Is greetd socket avaliable.
   */
  static bool IsGreetdUp(bool report_success = false);
};

}  // namespace backend
}  // namespace gxdm

#endif  // SRC_BACKEND_CONNECTION_CONNECTION_H_
