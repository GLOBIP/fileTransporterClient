#include "CLIENT.h"
#include <boost/asio.hpp>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
void writeToFile(std::string &data, std::string &extension,
                 std::string place_to_save, std::ofstream &fileWrite) {
  std::string path2Save = place_to_save;
  std::string filename = "";
  std::string directoryname = extension;
  // std::cout << "NORMALNIE DIRECTORY TO " << directoryname << std::endl;
  if (directoryname.find('/') != std::string::npos) {
    for (int i = extension.size() - 1; extension[i] != '/'; i--) {
      filename.push_back(extension[i]);
      directoryname.pop_back();
    }
  } else {
    path2Save += directoryname;
    std::cout << "ZAPISUJEMY: " << path2Save << std::endl;

    // std::ofstream fileWrite(path2Save, std::ofstream::app);
    if (!fileWrite.is_open()) {
      fileWrite.open(path2Save);
    }
    fileWrite << data;
    // fileWrite.close(); // PROBLEM
    std::cout << "SAVED FILE! DO PLIKU " << path2Save << std::endl;

    return;
  }
  std::reverse(filename.begin(), filename.end());
  // path2Save += filename;
  //  std::cout << path2Save << '\n';
  // std::cout << "PO PRZEJSCIU TO " << directoryname << '\n';
  struct stat sb;
  path2Save += directoryname;
  if (stat(path2Save.c_str(), &sb) == 0 && (sb.st_mode & S_IFDIR)) {
    std::cout << "DIRECTORY EXISTS!";
  }

  else {
    std::filesystem::create_directories(path2Save);
    std::cout << "\nSTWORZONO DIRECTORY\n";
  }
  // std::cout << "SCIEZKA DO ZAPISU TO: " << path2Save << '\n';
  path2Save += filename;
  std::cout << "ZAPIS DO PLIKU: " << path2Save << '\n';

  // std::ofstream fileWrite(path2Save, std::ofstream::app);
  if (!fileWrite.is_open()) {
    fileWrite.open(path2Save);
  }
  fileWrite << data;
  // fileWrite.close(); // PROBLEM

  /*path2Save += extension;
  if (std::filesystem::exists(path2Save)) {
    int num{1};
    std::string copyName = path2Save;
    while (std::filesystem::exists(path2Save) &&
           path2Save.find('.') != std::string::npos) {
      path2Save = copyName;
      int index = path2Save.find('.');
      path2Save.insert(index, std::to_string(num));
      num++;
    }
    if (path2Save.find('.') == std::string::npos) {
      while (std::filesystem::exists(path2Save)) {
        path2Save = copyName;
        std::string number = std::to_string(num);
        path2Save += number;
        num++;
      }
    }
  }
*/
}

void sendGive_files(boost::asio::ip::tcp::socket &socket) {

  boost::system::error_code ignored_error;
  boost::asio::write(socket, boost::asio::buffer("GIVE_EXTENSION"),
                     ignored_error);
}
