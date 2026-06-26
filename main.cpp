#include "CLIENT.h"
#include "boost/asio/streambuf.hpp"
#include <boost/asio.hpp>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
using boost::asio::ip::tcp;

int main() {

  std::string linia;
  std::string Server_ip;
  std::cout << "WPISZ IP SERVERA: ";
  std::cin >> Server_ip;
  std::cout << std::endl;
  boost::asio::io_context io_context;
  tcp::socket sockets(io_context);
  boost::asio::streambuf mystreambuf;
  tcp::resolver resolver(io_context);
  tcp::resolver::results_type endpoints = resolver.resolve(Server_ip, "15556");

  boost::asio::connect(sockets, endpoints);
  std::string myExtension = "";
  std::string buffData;
  std::string defaultPath;
  // defaultPath = readDefaultPath(sockets, buffData);
  // defaultPath.pop_back();
  // std::cout << "DEFAULTOWA PATHA TO " << defaultPath << '\n';
  short reading{2};
  defaultPath = readDefaultPath(sockets, buffData);
  defaultPath.pop_back();
  // std::cout << "OUR DEFOULT PATH IS : " << defaultPath;
  std::cout << "PODAJ GDZIE ZAPISAĆ : ";
  std::string place_to_save;
  std::cin >> place_to_save;
  while (reading != 4) {
    std::ofstream file2Write;
    whatWithData(sockets, reading, buffData);

    if (reading == 4)
      break;
    readExtension(sockets, myExtension, buffData);
    myExtension.pop_back();
    std::cout << "MOJE EXTENSION TO " << myExtension << '\n';
    myExtension.erase(0, defaultPath.size());
    std::cout << "PO ERASNIECIU : " << myExtension << '\n';
    // std::cout << "WHERE TO SAVE? (PUT DIRECTORY NOT FILE): ";
    // std::cin >> place_to_save;

    while (reading >= 1) {
      whatWithData(sockets, reading, buffData);
      if (reading == 0 || reading == 4)
        break;

      // readExtension(sockets, myExtension, buffData);
      // myExtension.pop_back();
      // std::cout << "\nkoniec CZYTANIE EXTENSIONA: jego zawartość to \n"
      //         << myExtension << std::endl;
      std::string receviedFileData = readConentFile(sockets, linia, buffData);
      if (receviedFileData.empty()) {
        std::cout << "BUG , there should not be any data";
        break;
      }
      for (int i = 0; i < 9; i++) {
        receviedFileData.pop_back();
      }
      // place_to_save = "/home/kamil/Dokumenty/fileTransporterClient/DATA/";
      writeToFile(receviedFileData, myExtension, place_to_save, file2Write);
    }
    file2Write.close();
  }
  return 0;
}
/*
 if (myExtension.empty()) {
 myExtension = defaultPath;
 std::string newString;
 for (int i = myExtension.size() - 1; myExtension[i] != '/' && i >= 0;
 i--) {
 newString.push_back(myExtension[i]);
 }
 std::reverse(newString.begin(), newString.end());
 myExtension = newString;
 */
// }
