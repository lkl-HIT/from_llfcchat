#include <memory>
#include <mutex>
#include <iostream>
//这是一个引入单例技巧的CRTP基类

template <typename T>
class Singleton
{
private:
    /* data */
protected:
    Singleton() = default;
    Singleton(const Singleton<T> &) = delete;
    Singleton& operator=(const Singleton<T> & st) = delete;
public:
    //c++17拓展到静态变量上，确保函数或变量全局只有一份
    inline static std::shared_ptr<T> _instance{nullptr};
    
    static std::shared_ptr<T> GetInstance(){
        static std::once_flag s_flag;
        std::call_once(s_flag,[&]{
            // _instance = make_shared<T>(new T); make_shared会去访问你的构造，这里无法使用
            _instance = std::shared_ptr<T>(new T);
        });

        return _instance;
    }

    void PrintAddress(){
        std::cout << _instance.get() << std::endl;
    }

    ~Singleton() {
        std::cout << "this is a ~Singleton" << std::endl;
    };

};




