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

#include <termios.h>
#include <unistd.h>

#include <sysexits.h>
#include <iostream>
#include <string>
#include <map>
#include <unordered_map>
#include <vector>
#include <limits>

#include "src/utils/logger/logger.h"
#include "src/utils/logger/ansi_escape_code_def.h"
#include "src/backend/connection/connection.h"
#include "src/backend/sessions/sessions.h"
#include "src/backend/users/users.h"

std::string ToAccountDisplayName(const std::string& account_name,
    const std::map<std::string, std::string> user_list) {
  if (user_list.find(account_name) != user_list.end()) {
    return user_list.at(account_name);
  } else {
    return account_name;
  }
}

std::string AskPass() {
  // Config: Hide input while typing
  termios old_termios{};
  tcgetattr(STDIN_FILENO, &old_termios);

  termios new_termios = old_termios;
  new_termios.c_lflag &= ~ECHO;
  tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);

  // Get input
  std::string result;
  std::getline(std::cin, result);
  std::cout << "\n";

  // Recover old config
  tcsetattr(STDIN_FILENO, TCSANOW, &old_termios);
  return result;
}

std::string SessionNameToString(const gxdm::backend::SessionType type) {
  switch (type) {
    case gxdm::backend::SessionType::kX11:
      return "X11";
    case gxdm::backend::SessionType::kWayland:
      return "WAYLAND";
  }
}

int PrintSessionOptions(const std::vector<std::string> session_name_list,
    const std::unordered_map<std::string, gxdm::backend::SessionProfile>
    session_infos) {
  int current_num = 0;
  for (const auto& cur : session_name_list) {
    gxdm::backend::SessionProfile cur_profile = session_infos.at(cur);
    gxdm::utils::Logger::WriteLog(gxdm::utils::LogLevel::kInfo,
    "%d: (%s)\t%s", current_num,
    SessionNameToString(cur_profile.session_type).c_str(),
    cur_profile.session_name.c_str());
    current_num += 1;
  }

  return current_num - 1;
}

bool IsNumber(std::string str) {
  for (const char& c : str) {
    if (!std::isdigit(c)) {
      return false;
    }
  }
  return true;
}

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

  gxdm::utils::Logger::WriteLog(gxdm::utils::LogLevel::kInfo,
    "Hi there, welcome to GXDE Display Manager!!");
  gxdm::utils::Logger::WriteLog(gxdm::utils::LogLevel::kInfo,
    "Please enter your username below (NOT full name).");

  std::string username_read;
  std::string display_name;
  std::cout << BOLD_GREEN_FORMAT << "username> " << RESET_FORMAT;
  std::cin >> username_read;
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  display_name = ToAccountDisplayName(username_read, user_list);

  gxdm::utils::Logger::WriteLog(gxdm::utils::LogLevel::kInfo,
    "Welcome, %s! Please enter your password below.",
    display_name.c_str());
  std::cout << BOLD_GREEN_FORMAT << "password> " << RESET_FORMAT
    << "(PASSWORD HIDDEN WHILE TYPING)";
  std::string pass = AskPass();

  gxdm::utils::Logger::WriteLog(gxdm::utils::LogLevel::kInfo,
    "Please select your preferred session by entering session number.");
  gxdm::utils::Logger::WriteLog(gxdm::utils::LogLevel::kInfo,
    "If you prefer a custom command, please enter c.");

  bool flag_session_num_ok = false;
  bool custom_cmd = false;
  int num_converted = -1;
  while (!flag_session_num_ok) {
    int session_range = PrintSessionOptions(sessions_name, session_hash_table);
    std::cout << BOLD_GREEN_FORMAT << "session> " << RESET_FORMAT;
    std::string session_num;
    std::cin >> session_num;

    if (session_num == "C" || session_num == "c") {
      flag_session_num_ok = true;
      custom_cmd = true;
      break;
    } else if (IsNumber(session_num)) {
      num_converted = std::stoi(session_num);
      if (num_converted < 0 || num_converted > session_range) {
        gxdm::utils::Logger::WriteLog(gxdm::utils::LogLevel::kError,
          "Session number out of range, please retry.");
      } else {
        flag_session_num_ok = true;
        break;
      }
    } else {
      gxdm::utils::Logger::WriteLog(gxdm::utils::LogLevel::kError,
        "Invalid session number, please retry.");
    }
  }

  std::string cmd;
  if (custom_cmd) {
    gxdm::utils::Logger::WriteLog(gxdm::utils::LogLevel::kInfo,
      "Please enter your custom command.");
    gxdm::utils::Logger::WriteLog(gxdm::utils::LogLevel::kInfo,
      "Please note that we only accept one line of command.");
    gxdm::utils::Logger::WriteLog(gxdm::utils::LogLevel::kInfo,
      "If you have a complex command it is highly recommended to write a "
      "script or session.");

    std::cout << BOLD_GREEN_FORMAT << "cmd> " << RESET_FORMAT;
    std::getline(std::cin, cmd);
  } else {
    cmd = session_hash_table.at(sessions_name.at(num_converted)).cmd;
  }

  gxdm::utils::Logger::WriteLog(gxdm::utils::LogLevel::kInfo,
    "Now loggin in %s using command 「%s」...", display_name.c_str(),
    cmd.c_str());
  return EX_UNAVAILABLE;
}
