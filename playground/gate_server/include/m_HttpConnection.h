#include "const.h"
class LogicSystem;
class HttpConnection : public std::enable_shared_from_this<HttpConnection>{
public:
    friend class LogicSystem;
    HttpConnection(tcp::socket socket);
    void Start();
private:
    tcp::socket  _socket;
    beast::flat_buffer  _buffer{ 8192 };
    std::string _get_url;
    std::unordered_map<std::string, std::string> _get_params;
    
    http::request<http::dynamic_body> _request; //
    http::response<http::dynamic_body> _response;

    net::steady_timer deadline_{
        _socket.get_executor(), std::chrono::seconds(60) };

    void CheckDeadline();
    void WriteResponse();
    void HandleReq();
    void PreParseGetParam();
};