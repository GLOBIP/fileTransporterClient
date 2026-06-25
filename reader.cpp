#include "CLIENT.h"
#include "boost/asio/buffers_iterator.hpp"
#include "boost/asio/streambuf.hpp"
#include <boost/asio.hpp>
#include <iostream>
#include <string>

using boost::asio::ip::tcp;
std::string readData(tcp::socket &mysocket, std::string &mydata) {}

void readExtension(boost::asio::ip::tcp::socket &mysocket,
                   std::string &myExtension, std::string &mydata) {

  boost::system::error_code ignored_error;
  // std::string mydata;
  size_t len = boost::asio::read_until(
      mysocket, boost::asio::dynamic_buffer(mydata), '|',
      ignored_error); // NIEWIEM poprostu nie mam ni huja pojęcia
                      // nie daje rady czemu ? NIEWIEM
                      // COS Z DYNAMIC BUFFOREM I TYM

  std::string myData = mydata.substr(0, len);
  mydata.erase(0, len);
  // std::cout << myData;
  myExtension = std::move(myData);

  // std::cout << "real DATA W EXTENSION TO " << realdata << std::endl;
}

std::string readConentFile(boost::asio::ip::tcp::socket &sockets,
                           std::string &linia, std::string &mydata) {

  boost::system::error_code error;
  // LENGTH
  // std::array<char,128 > buf;
  // std::string mydata;

  size_t len = boost::asio::read_until(
      sockets, boost::asio::dynamic_buffer(mydata), "DATA_END~");
  // std::cout << "LENGTH IS: " << len << '\n';

  std::string myData = mydata.substr(0, len);
  mydata.erase(0, len);
  // std::cout << myData;
  if (error) {
    throw boost::system::system_error(error); // Some other error.}
  }
  //

  std::string sendData = std::move(myData);
  // std::cout << "SEND DATA TO read file content: " << sendData << std::endl;
  /*
for (int i{0}; i < 9; i++) {
sendData.pop_back();
}*/
  return sendData;
}

void whatWithData(boost::asio::ip::tcp::socket &sockets, short &reading,
                  std::string &mydata) {
  boost::system::error_code ignored_error;
  // std::string mydata;
  size_t len = boost::asio::read_until(
      sockets, boost::asio::dynamic_buffer(mydata), '<');

  std::string myData = mydata.substr(0, len);
  mydata.erase(0, len);
  // std::cout << myData;
  std::string fixed = std::move(myData);

  if (fixed.find("MORE_DATA<") != std::string::npos) {
    reading = 1;
    // std::cout << "STILL MORE DATA";
  } else if (fixed.find("NO_DATA<") != std::string::npos) {
    reading = 0;
    // std::cout << "STOP DATA";
  } else if (fixed.find("PROGRAM_STILL<") != std::string::npos) {
    reading = 3;
  } else if (fixed.find("PROGRAM_END<") != std::string::npos) {

    reading = 4;
  }

  // std::cout << "FIXED TO JEST whatwithDATA: " << fixed << std::endl;
}
std::string readDefaultPath(boost::asio::ip::tcp::socket &sockets,
                            std::string &mydata) {
  boost::system::error_code ignored_error;
  // std::string mydata;
  size_t len = boost::asio::read_until(
      sockets, boost::asio::dynamic_buffer(mydata), '~');

  std::string myData = mydata.substr(0, len);
  mydata.erase(0, len);
  // std::cout << myData;
  std::string fixed = std::move(myData);
  return fixed;
}
