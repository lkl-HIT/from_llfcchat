#include "const.h"

class CServer : public std::enable_shared_from_this<CServer>
{
private:
    /* data */
public:
    CServer(boost::asio::io_context& ioc, unsigned short port);
    void start();
private:
    tcp::acceptor _acceptor;
    net::io_context& _ioc;
    boost::asio::ip::tcp::socket _socket;
};


