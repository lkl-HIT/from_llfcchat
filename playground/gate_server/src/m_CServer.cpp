#include "m_CServer.h"
#include "m_HttpConnection.h"

CServer::CServer(boost::asio::io_context& ioc, unsigned short port) :_ioc(ioc),
_acceptor(ioc, tcp::endpoint(tcp::v4(), port)),_socket(ioc) {
;
}

void CServer::start(){
    //
    auto self = shared_from_this();
    _acceptor.async_accept(_socket, [self](beast::error_code ec){
        try
        {
            if(ec){
                self->start();
                return ;
            }

            std::make_shared<HttpConnection>(std::move(self->_socket))->Start();

            self->start();
        }
        catch(const std::exception& e)
        {
            std::cerr << "exception is " << e.what() << '\n';
            self->start();
        }
        
    });
};