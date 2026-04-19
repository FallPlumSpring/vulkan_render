#include "AdLog.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/async.h"

namespace ve{

    AdLog AdLog::sLoggerInstance{};//这是“把静态成员对象创建出来”的那一行，

    static std::shared_ptr<spdlog::logger> sSpdLogger{}; // 定义静态成员变量，存储spdlog的日志器实例；使用智能指针管理生命周期，自动释放资源，避免内存泄漏；spdlog::logger是成熟的日志库对象，用于输出 Vulkan 渲染器的运行日志（比如初始化成功 / 失败、错误信息）
    void AdLog::Init() {
//         spdlog::stdout_color_mt：spdlog 库的核心函数，含义是「创建多线程安全（mt=multi-thread）的彩色日志器，输出到控制台（stdout）」；
// <spdlog::async_factory>：指定日志器为异步模式（核心！）—— 日志输出不会阻塞主线程（比如 Vulkan 渲染循环），日志内容先存入队列，由后台线程输出，避免日志 IO 拖慢渲染性能；
// "async_logger"：日志器的名称（可自定义，比如改成 "VulkanRenderer"），输出日志时可区分不同模块的日志器；
// 赋值给sLoggerInstance：把创建好的日志器绑定到全局静态智能指针，让整个项目能通过这个指针调用日志功能。
        sSpdLogger = spdlog::stdout_color_mt<spdlog::async_factory>("async_logger");

//         spdlog 的日志级别从低到高分为：trace < debug < info < warn < err < critical < off，这里设为trace表示：
// 会输出所有级别的日志（包括最细的调试信息），适合开发 / 调试阶段；
// 发布（Release）时可改为info或warn，只输出关键信息，减少日志开销；
// 对 Vulkan 开发：trace级别能打印 Shader 编译、管线创建等细粒度调试信息，快速定位问题。
        sSpdLogger->set_level(spdlog::level::trace);
//         占位符	含义（结合 Vulkan 场景）	示例输出
// %H:%M:%S:%e	日志输出时间（时：分: 秒：毫秒）	16:30:25:123
// [%P-%t]	进程 ID（% P）- 线程 ID（% t）	[1234-5678]（Vulkan 多线程渲染时能定位哪个线程报错）
// [%1!L]	日志级别（%1!L 表示取 1 个字符的级别缩写）	[T]（trace）/[I]（info）/[E]（error）
// [%20s:%-4#]	代码文件路径（%20s，占 20 字符）: 行号（%-4#，占 4 字符左对齐）	[VulkanContext.cpp:123]
// %v	日志的实际内容（你写的日志文本）	"Vulkan Instance 创建成功"
// %^/%$	彩色输出的起止标记（不同级别日志显不同颜色：trace = 蓝、info = 绿、error = 红）	自动上色，控制台更易区分
        sSpdLogger->set_pattern("%^%H:%M:%S:%e [%P-%t] [%1!L] [%20s:%-4#] - %v%$");
    }
    void AdLog::Log(spdlog::source_loc loc, spdlog::level::level_enum lvl, const spdlog::memory_buf_t &buffer)
    {
        // 根据日志级别调用对应的spdlog日志函数输出日志
        sSpdLogger->log(loc, lvl, spdlog::string_view_t(buffer.data(),buffer.size())); // fmt::to_string(buffer)把格式化后的消息从内存缓冲区转换成字符串，传给spdlog输出
    }
}