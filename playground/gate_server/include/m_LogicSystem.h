#include "Singleton.h"
#include <functional>
#include <unordered_map>
#include "const.h"

class HttpConnection;
using HttpHandler = std::function<void(std::shared_ptr<HttpConnection>)>;

class LogicSystem : public Singleton<LogicSystem>{
    friend class Singleton<LogicSystem>;
    friend class HttpConnection;
public:
    ~LogicSystem() = default;
    bool HandleGet(std::string, std::shared_ptr<HttpConnection>);
    bool HandlePost(std::string, std::shared_ptr<HttpConnection>);
    void RegGet(std::string, HttpHandler handler);
    void RegPost(std::string, HttpHandler handler);

private:
    LogicSystem();
    std::unordered_map<std::string, HttpHandler> _post_handlers;
    std::unordered_map<std::string, HttpHandler> _get_handlers;

};