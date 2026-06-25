#include "boost/asio/ip/tcp.hpp"
#include <boost/asio.hpp>
#include <fstream>
#include <string>
using boost::asio::ip::tcp;
std::string readData(tcp::socket &mysocket);
std::string readDefaultPath(boost::asio::ip::tcp::socket &sockets,
                            std::string &mydata);
void whatWithData(boost::asio::ip::tcp::socket &sockets, short &reading,
                  std::string &mydata);
std::string readConentFile(boost::asio::ip::tcp::socket &mysocket,
                           std::string &linia, std::string &mydata);
void writeToFile(std::string &data, std::string &extension,
                 std::string placesave, std::ofstream &fileWrite);
void sendGive_files(boost::asio::ip::tcp::socket &socket);
void sendRequestExtension(boost::asio::ip::tcp::socket &socket);
void readExtension(boost::asio::ip::tcp::socket &mysocket,
                   std::string &my_extension, std::string &mydata);
