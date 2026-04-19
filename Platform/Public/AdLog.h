// 第一步：检查 ADLOG_H 这个宏是否未定义
#ifndef ADLOG_H // 如果 ADLOG_H 没被定义过，进入下面的代码
// 第二步：定义 ADLOG_H 宏（标记“这个头文件已经被包含过了”）
#define ADLOG_H
// 防止头文件重复定义

#include "AdEngine.h"

// #define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_TRACE//对于cpp里的log级别
#include "spdlog/common.h"

namespace ve
{ // 命名空间
    class AdLog
    { // 定义类来管理spdlog
    public:
        AdLog() = delete;
        AdLog(const AdLog &) = delete;
        AdLog &operator=(const AdLog &) = delete; // 销毁构造函数不让外层new一个
        static void Init();                       //

        static AdLog *GetLoggerInstance()
        { // 用于打印log
            // assert(sLoggerInstance && "Logger instance is null, maybe you have not execute AdLog::Init().");//条件满足则执行，自定义错误提示字符串
            return &sLoggerInstance;
        }
        //包一层，h文件小些，cpp文件实现

        template <typename... Args> //= 定义一个模板，里面 Args 代表「一堆类型的列表」//... = 一包、一堆、一组
        // spdlog::format_string_t<Args...> fmt, Args &&...args)意思就是：接收一个「格式化字符串」+ 任意多个「替换参数」，和 C 语言的 printf("%s %d", str, num) 完全一个作用。
        // 逐段拆开讲（你一看就懂）
        // 1. spdlog::format_string_t<Args...>
        // 这是 spdlog 自己定义的格式化字符串类型
        // 作用：安全检查（编译期检查你的 {} 占位符和参数对不对得上）
        // 等价于：一个带格式的字符串
        // 比如："用户{} 登录成功，年龄{}"
        // 2. <Args...>
        // ... = 可变参数模板
        // 意思：支持任意类型、任意个数的参数
        // 比如：int、string、float、指针… 都能传
        // 3. fmt
        // 就是格式化字符串本身
        // 对应你写的 "hello {}. age: {}"
        // 4. Args &&...args
        // && = 万能引用（高效传参，不拷贝）
        // ...args = 所有要填进占位符里的实际参数
        // 比如你传 ("hi {}", name)，这里 args 就是 name
        void Log(spdlog::source_loc loc, spdlog::level::level_enum lvl, spdlog::format_string_t<Args...> fmt, Args &&...args) //
        {
            // 函数签名大意：
            // 参数1: source_loc，日志源位置（文件、行号、函数名）
            // 参数2: level，日志级别
            // 参数3: format_string_t<Args...>，格式串
            // 参数4: Args&&...，可变参数
            // 这层的核心动作是：

            // 创建一个内存缓冲区 buffer
            // 把 fmt + args 格式化写入 buffer
            // 调用另一个重载 Log(loc, lvl, buffer)
            // 所以它像一个“适配层”：

            // 你传进来的是“格式串 + 变参”
            // 它转换成“已经拼好的文本缓冲”
            // 再交给统一输出层
            spdlog::memory_buf_t buf;
            fmt::vformat_to(fmt::appender(buf), fmt, fmt::make_format_args(args...)); // 把你传进来的可变参数 args... 打包成一个“格式化参数列表”，供 fmt::vformat_to 按 {} 占位符去取值。
            Log(loc, lvl, buf);
        }

    private:
        void Log(spdlog::source_loc loc, spdlog::level::level_enum lvl, const spdlog::memory_buf_t &buffer);
        // 这个函数的作用是根据传入的日志级别调用对应的spdlog日志函数，并且把格式化后的消息输出到日志中

        static AdLog sLoggerInstance; // 用std::shared_ptr管理日志器的生命周期（自动释放，避免内存泄漏）；spdlog::logger是成熟的日志库对象，用于输出 Vulkan 渲染器的运行日志（比如初始化成功 / 失败、错误信息）
    };

#define AD_LOG_LOGGER_CALL(adLog,level,...) \
(adLog)->Log(spdlog::source_loc{__FILE__, __LINE__, SPDLOG_FUNCTION}, level, __VA_ARGS__) // 这个宏的作用是简化日志调用，自动传入当前文件、行号和函数名作为日志源位置，并且把日志级别和消息内容传给 AdLog::Log 函数
// 核心作用是把 spdlog 库的日志接口封装成极简的宏（LOG_T/LOG_D/LOG_I 等），让你在 Vulkan 渲染器开发中，只用一行简单的宏调用就能输出对应级别的日志，无需重复写冗长的 ve::AdLog::GetLoggerInstance() 代码
// ve::AdLog::GetLoggerInstance()->trace("Hello spdlog: {}, {}, {}, {}", __FUNCTION__, 1, 0.14f, true);
#define LOG_T(...) AD_LOG_LOGGER_CALL(ve::AdLog::GetLoggerInstance(),spdlog::level::trace, __VA_ARGS__)
#define LOG_D(...) AD_LOG_LOGGER_CALL(ve::AdLog::GetLoggerInstance(),spdlog::level::debug, __VA_ARGS__)
#define LOG_I(...) AD_LOG_LOGGER_CALL(ve::AdLog::GetLoggerInstance(),spdlog::level::info, __VA_ARGS__)
#define LOG_W(...) AD_LOG_LOGGER_CALL(ve::AdLog::GetLoggerInstance(),spdlog::level::warn, __VA_ARGS__)
#define LOG_E(...) AD_LOG_LOGGER_CALL(ve::AdLog::GetLoggerInstance(),spdlog::level::err, __VA_ARGS__)

}

#endif
// 管理log
//  使用 spdlog 库实现异步日志记录
//  支持多种日志级别：Trace、Debug、Info、Warn、Error
//  日志格式包含时间戳、进程ID、线程ID、文件名和行号