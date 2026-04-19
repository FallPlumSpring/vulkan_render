#ifndef AD_VK_PIPELINE_H
#define AD_VK_PIPELINE_H
#include "AdVKDevice.h"
#include "AdFileUtil.h"
#include "AdVKRenderPass.h"
namespace ve
{
    struct ShaderLayout
    { // 后续根据需要添加更多的布局信息，比如描述符集布局、推送常量范围等

        std::vector<VkDescriptorSetLayout> mDescriptorSetLayouts; // 描述符集布局数组，后续根据需要添加更多的布局信息，比如推送常量范围等
        std::vector<VkPushConstantRange> mPushConstantRanges;     // 推送常量范围数组
    };

    // typedef struct VkPipelineVertexInputStateCreateInfo {
    //     VkStructureType                             sType;
    //     const void*                                 pNext;
    //     VkPipelineVertexInputStateCreateFlags       flags;
    //     uint32_t                                    vertexBindingDescriptionCount;
    //     const VkVertexInputBindingDescription*      pVertexBindingDescriptions;
    //     uint32_t                                    vertexAttributeDescriptionCount;
    //     const VkVertexInputAttributeDescription*    pVertexAttributeDescriptions;
    // } VkPipelineVertexInputStateCreateInfo;
    struct PipelineVertexInputStateCreateInfo
    { // 改写vk原哟结构体
        // VkPipelineVertexInputStateCreateFlags flags;
        std::vector<VkVertexInputBindingDescription> vertexBindingDescriptions;
        std::vector<VkVertexInputAttributeDescription> vertexAttributeDescriptions;
    };
    //      typedef struct VkPipelineInputAssemblyStateCreateInfo {
    //     VkStructureType                            sType;
    //     const void*                                pNext;
    //     VkPipelineInputAssemblyStateCreateFlags    flags;
    //     VkPrimitiveTopology                        topology;
    //     VkBool32                                   primitiveRestartEnable;
    // } VkPipelineInputAssemblyStateCreateInfo;
    struct PipelineInputAssemblyStateCreateInfo
    {                                                                       // 改写vk原结构体
        VkPrimitiveTopology topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST; // 图元类型
        VkBool32 primitiveRestartEnable = VK_FALSE;                         // 是否启用图元重启
    };

    // typedef struct VkPipelineRasterizationStateCreateInfo {
    //     VkStructureType                            sType;
    //     const void*                                pNext;
    //     VkPipelineRasterizationStateCreateFlags    flags;
    //     VkBool32                                   depthClampEnable;
    //     VkBool32                                   rasterizerDiscardEnable;
    //     VkPolygonMode                              polygonMode;
    //     VkCullModeFlags                            cullMode;
    //     VkFrontFace                                frontFace;
    //     VkBool32                                   depthBiasEnable;
    //     float                                      depthBiasConstantFactor;
    //     float                                      depthBiasClamp;
    //     float                                      depthBiasSlopeFactor;
    //     float                                      lineWidth;
    // } VkPipelineRasterizationStateCreateInfo;
    struct PipelineRasterizationStateCreateInfo
    { // 改写vk原结构体

        VkBool32 depthClampEnable = VK_FALSE;                    // 是否启用深度裁剪
        VkBool32 rasterizerDiscardEnable = VK_FALSE;             // 是否启用光栅化器丢弃
        VkPolygonMode polygonMode = VK_POLYGON_MODE_FILL;        // 填充模式来渲染你
        VkCullModeFlags cullMode = VK_CULL_MODE_NONE;            // 剔除模式
        VkFrontFace frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE; // 正面朝向,顶点逆时针方向
        VkBool32 depthBiasEnable = VK_FALSE;                     // 是否启用深度偏移
        float depthBiasConstantFactor = 0.0f;                    // 深度偏移常数因子
        float depthBiasClamp = 0.0f;                             // 深度偏移夹紧值
        float depthBiasSlopeFactor = 0.0f;                       // 深度偏移斜率因子
        float lineWidth = 1.0f;                                  // 线宽，必须大于0.0f
    };
    struct PipelineMultisampleStateCreateInfo
    {                                                                       // 改写vk原结构体
        VkSampleCountFlagBits rasterizationSamples = VK_SAMPLE_COUNT_1_BIT; // 光栅化采样数,默认一次
        VkBool32 sampleShadingEnable = VK_FALSE;                            // 是否启用样本着色
        float minSampleShading = 1.0f;                                      // 最小样本着色值，范围[0.0,1.0]
    };
    // typedef struct VkPipelineMultisampleStateCreateInfo {
    //     VkStructureType                          sType;
    //     const void*                              pNext;
    //     VkPipelineMultisampleStateCreateFlags    flags;
    //     VkSampleCountFlagBits                    rasterizationSamples;
    //     VkBool32                                 sampleShadingEnable;
    //     float                                    minSampleShading;
    //     const VkSampleMask*                      pSampleMask;
    //     VkBool32                                 alphaToCoverageEnable;
    //     VkBool32                                 alphaToOneEnable;
    // } VkPipelineMultisampleStateCreateInfo;
    struct PipelineDepthStencilStateCreateInfo
    {                                                      // 改写vk原结构体,深度模板
        VkBool32 depthTestEnable = VK_FALSE;               // 是否启用深度测试
        VkBool32 depthWriteEnable = VK_FALSE;              // 是否启用深度写入
        VkCompareOp depthCompareOp = VK_COMPARE_OP_ALWAYS; // 深度比较操作符
        VkBool32 depthBoundsTestEnable = VK_FALSE;         // 是否启用深度范围测试
        VkBool32 stencilTestEnable = VK_FALSE;             // 是否启用模板测试
    };
    //  typedef struct VkPipelineDepthStencilStateCreateInfo {
    //     VkStructureType                           sType;
    //     const void*                               pNext;
    //     VkPipelineDepthStencilStateCreateFlags    flags;
    //     VkBool32                                  depthTestEnable;
    //     VkBool32                                  depthWriteEnable;
    //     VkCompareOp                               depthCompareOp;
    //     VkBool32                                  depthBoundsTestEnable;
    //     VkBool32                                  stencilTestEnable;
    //     VkStencilOpState                          front;
    //     VkStencilOpState                          back;
    //     float                                     minDepthBounds;
    //     float                                     maxDepthBounds;
    // } VkPipelineDepthStencilStateCreateInfo;
    struct PipelineDynamicStateCreateInfo
    {
        std::vector<VkDynamicState> dynamicStates; // 动态状态数组
    };
    struct PipelineConfig
    {
        PipelineVertexInputStateCreateInfo vertexInputState;           // 顶点输入状态
        PipelineInputAssemblyStateCreateInfo inputAssemblyState;       // 输入装配状态
        PipelineRasterizationStateCreateInfo rasterizationState;       // 光栅化状态
        PipelineMultisampleStateCreateInfo multisampleState;           // 多重采样状态
        VkPipelineColorBlendAttachmentState colorBlendAttachmentState{
            .blendEnable = VK_FALSE, // 是否启用混合
            .srcColorBlendFactor = VK_BLEND_FACTOR_ONE, // 源颜色混合因子
            .dstColorBlendFactor = VK_BLEND_FACTOR_ZERO, // 目标颜色混合因子
            .colorBlendOp = VK_BLEND_OP_ADD, // 颜色混合操作
            .srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE, // 源alpha混合因子
            .dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO, // 目标alpha混合因子
            .alphaBlendOp = VK_BLEND_OP_ADD, // alpha混合操作
            .colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT // 颜色写入掩码，默认写入所有颜色分量

            
        }; // 颜色混合状态
        PipelineDepthStencilStateCreateInfo depthStencilState;         // 深度模板状态
        PipelineDynamicStateCreateInfo dynamicState;                   // 动态状态
    };

    class AdVKPipelineLayout
    {

    public:
        AdVKPipelineLayout(AdVKDevice *device, const std::string &vertShaderCodeFile, const std::string &fragShaderCodeFile, const ShaderLayout &shderlayout = {});
        ~AdVKPipelineLayout();
        VkPipelineLayout GetHandle() const { return mHandle; }
        VkShaderModule GetVertShaderModule() const { return mVertShaderModule; }
        VkShaderModule GetFragShaderModule() const { return mFragShaderModule; }

    private:
        AdVKDevice *mDevice;
        VkShaderModule mVertShaderModule = VK_NULL_HANDLE;
        VkShaderModule mFragShaderModule = VK_NULL_HANDLE;
        VkPipelineLayout mHandle = VK_NULL_HANDLE;
        VkResult CreateShaderModule(const std::string &codeFile, VkShaderModule *outShaderModule) const;
    };
    class AdVKPipeline
    {
    public:
        AdVKPipeline(AdVKDevice *device, AdVKRenderPass *renderPass, AdVKPipelineLayout *pipelineLayout);
        ~AdVKPipeline();
        VkPipeline GetHandle() const { return mHandle; };
        VkResult Create();
        void Bind(VkCommandBuffer cmdBuffer);
        AdVKPipeline *SetVertexInputState(std::vector<VkVertexInputBindingDescription> &vertexBindingDescriptions,
                                          std::vector<VkVertexInputAttributeDescription> &vertexAttributeDescriptions);
        AdVKPipeline *SetInputAssemblyState(VkPrimitiveTopology topology, VkBool32 primitiveRestartEnable);
        AdVKPipeline *SetRasterizationState(const PipelineRasterizationStateCreateInfo &rasterizationState);
        AdVKPipeline *SetMultisampleState(VkSampleCountFlagBits rasterizationSamples, VkBool32 sampleShadingEnable = VK_FALSE, float minSampleShading = 1.0f);
        AdVKPipeline *SetDepthStencilState(const PipelineDepthStencilStateCreateInfo &depthStencilState);
        AdVKPipeline *SetColorBlendAttachmentState(VkBool32 blendEnable, VkBlendFactor srcColorBlendFactor, VkBlendFactor dstColorBlendFactor, VkBlendFactor srcAlphaBlendFactor, VkBlendFactor dstAlphaBlendFactor, VkBlendOp alphaBlendOp);
        AdVKPipeline *SetDynamicState(const std::vector<VkDynamicState> &dynamicStates);
        AdVKPipeline *EnableAlphaBlending();
        AdVKPipeline *EnableDepthTest(VkCompareOp depthCompareOp = VK_COMPARE_OP_LESS);
        AdVKPipeline *EnableDepthWrite();
        AdVKPipeline *EnableDepthBoundsTest(float minDepthBounds, float maxDepthBounds);
        AdVKPipeline *EnableStencilTest(const VkStencilOpState &front, const VkStencilOpState &back);
        AdVKPipeline *SetLineWidth(float lineWidth);
        AdVKPipeline *SetPolygonMode(VkPolygonMode polygonMode);
        AdVKPipeline *SetCullMode(VkCullModeFlags cullMode);
        AdVKPipeline *SetFrontFace(VkFrontFace frontFace);

    private:
        VkPipeline mHandle = VK_NULL_HANDLE;
        AdVKDevice *mDevice;
        PipelineConfig mPipelineConfig; // 管线配置结构体，包含了管线的各种状态信息,用于创建pipeline时各种vk结构体的填充
        AdVKRenderPass *mRenderPass;
        AdVKPipelineLayout *mPipelineLayout;
    };
}
#endif