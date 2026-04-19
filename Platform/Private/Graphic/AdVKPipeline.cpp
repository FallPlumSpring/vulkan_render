#include "Graphic/AdVKPipeline.h"
#include "AdFileUtil.h"

namespace ve
{
    AdVKPipelineLayout::AdVKPipelineLayout(AdVKDevice *device, const std::string &vertShaderCodeFile, const std::string &fragShaderCodeFile, const ShaderLayout &shaderLayout) : mDevice(device)
    {

        // 1.创建着色器模块
        CALL_VK(CreateShaderModule(vertShaderCodeFile + ".spv", &mVertShaderModule));
        CALL_VK(CreateShaderModule(fragShaderCodeFile + ".spv", &mFragShaderModule));
        // 2.创建管线布局
        VkPipelineLayoutCreateInfo pipelineLayoutInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .setLayoutCount = static_cast<uint32_t>(shaderLayout.mDescriptorSetLayouts.size()),
            .pSetLayouts = shaderLayout.mDescriptorSetLayouts.data(),
            .pushConstantRangeCount = static_cast<uint32_t>(shaderLayout.mPushConstantRanges.size()),
            .pPushConstantRanges = shaderLayout.mPushConstantRanges.data()};
        CALL_VK(vkCreatePipelineLayout(mDevice->GetHandle(), &pipelineLayoutInfo, nullptr, &mHandle));
        LOG_T("{0}:Vulkan pipeline layout{1} created successfully", __FUNCTION__, (void *)mHandle);
    }
    VkResult AdVKPipelineLayout::CreateShaderModule(const std::string &codeFile, VkShaderModule *outShaderModule) const
    {
        std::vector<char> code = ReadCharArrayFromFile(codeFile);
        VkShaderModuleCreateInfo shadermodulecreateinfo = {
            .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .codeSize = code.size(),
            .pCode = reinterpret_cast<const uint32_t *>(code.data())};
        
        VkResult result = vkCreateShaderModule(mDevice->GetHandle(), &shadermodulecreateinfo, nullptr, outShaderModule);

        CALL_VK(result);
        return result;
        // std::vector<char> codeData(code.begin(), code.end());
        // VkShaderModuleCreateInfo createInfo = {
        //     .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        //     .pNext = nullptr,
        //     .flags = 0,
        //     .codeSize = codeData.size(),
        //     .pCode = reinterpret_cast<const uint32_t *>(codeData.data())
        // };
        // return vkCreateShaderModule(mDevice->GetHandle(), &createInfo, nullptr, shaderModule);
    }
    AdVKPipelineLayout::~AdVKPipelineLayout()
    {
        if (mHandle != VK_NULL_HANDLE)
        {
            VK_D(PipelineLayout, mDevice->GetHandle(), mHandle);
            LOG_T("{0}:Vulkan pipeline layout{1} destroyed successfully", __FUNCTION__, (void *)mHandle);
            mHandle = VK_NULL_HANDLE;
        }
        VK_D(ShaderModule, mDevice->GetHandle(), mVertShaderModule);
        VK_D(ShaderModule, mDevice->GetHandle(), mFragShaderModule);
    }
    AdVKPipeline::AdVKPipeline(AdVKDevice *device, AdVKRenderPass *renderPass, AdVKPipelineLayout *pipelineLayout) : mDevice(device), mRenderPass(renderPass), mPipelineLayout(pipelineLayout)
    {

       
    }
    AdVKPipeline::~AdVKPipeline()
    {
        if (mHandle != VK_NULL_HANDLE)
        {
            VK_D(Pipeline, mDevice->GetHandle(), mHandle);
            LOG_T("{0}:Vulkan pipeline{1} destroyed successfully", __FUNCTION__, (void *)mHandle);
            mHandle = VK_NULL_HANDLE;
        }

    }

    VkResult AdVKPipeline::Create()


    {
//         typedef struct VkPipelineShaderStageCreateInfo {
//     VkStructureType                     sType;
//     const void*                         pNext;
//     VkPipelineShaderStageCreateFlags    flags;
//     VkShaderStageFlagBits               stage;
//     VkShaderModule                      module;
//     const char*                         pName;
//     const VkSpecializationInfo*         pSpecializationInfo;
// } VkPipelineShaderStageCreateInfo;
       VkPipelineShaderStageCreateInfo ShaderStageInfo[] = {
            {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .stage = VK_SHADER_STAGE_VERTEX_BIT,// 着色器阶段，这里是顶点着色器
            .module = mPipelineLayout->GetVertShaderModule(),
            .pName = "main",// 着色器入口函数名称，通常是"main"
            .pSpecializationInfo = nullptr},
             {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .stage = VK_SHADER_STAGE_FRAGMENT_BIT,// 着色器阶段，这里是片段着色器
            .module = mPipelineLayout->GetFragShaderModule(),
            .pName = "main",// 着色器入口函数名称，通常是"main"
            .pSpecializationInfo = nullptr},

       };
       
       
        //        typedef struct VkGraphicsPipelineCreateInfo {
        //     VkStructureType                                  sType;
        //     const void*                                      pNext;
        //     VkPipelineCreateFlags                            flags;
        //     uint32_t                                         stageCount;
        //     const VkPipelineShaderStageCreateInfo*           pStages;
        //     const VkPipelineVertexInputStateCreateInfo*      pVertexInputState;
        //     const VkPipelineInputAssemblyStateCreateInfo*    pInputAssemblyState;
        //     const VkPipelineTessellationStateCreateInfo*     pTessellationState;
        //     const VkPipelineViewportStateCreateInfo*         pViewportState;
        //     const VkPipelineRasterizationStateCreateInfo*    pRasterizationState;
        //     const VkPipelineMultisampleStateCreateInfo*      pMultisampleState;
        //     const VkPipelineDepthStencilStateCreateInfo*     pDepthStencilState;
        //     const VkPipelineColorBlendStateCreateInfo*       pColorBlendState;
        //     const VkPipelineDynamicStateCreateInfo*          pDynamicState;
        //     VkPipelineLayout                                 layout;
        //     VkRenderPass                                     renderPass;
        //     uint32_t                                         subpass;
        //     VkPipeline                                       basePipelineHandle;
        //     int32_t                                          basePipelineIndex;
        // } VkGraphicsPipelineCreateInfo;

        VkPipelineVertexInputStateCreateInfo vertexInputState = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .vertexBindingDescriptionCount = static_cast<uint32_t>(mPipelineConfig.vertexInputState.vertexBindingDescriptions.size()),
            .pVertexBindingDescriptions = mPipelineConfig.vertexInputState.vertexBindingDescriptions.data(),
            .vertexAttributeDescriptionCount = static_cast<uint32_t>(mPipelineConfig.vertexInputState.vertexAttributeDescriptions.size()),
            .pVertexAttributeDescriptions = mPipelineConfig.vertexInputState.vertexAttributeDescriptions.data()};
        VkPipelineInputAssemblyStateCreateInfo inputAssemblyState = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,  
            .pNext = nullptr,
            .flags = 0,
            .topology = mPipelineConfig.inputAssemblyState.topology,
            .primitiveRestartEnable = mPipelineConfig.inputAssemblyState.primitiveRestartEnable};   
        
        
        

        VkViewport defaultViewport = {
            .x = 0.0f,
            .y = 0.0f,
            .width = 800.0f, // 默认宽度，后续根据需要设置
            .height = 600.0f, // 默认高度，后续根据需要设置
            .minDepth = 0.0f,
            .maxDepth = 1.0f
        };
            VkRect2D defaultScissor = {
                .offset = {0, 0},
                .extent = {800, 600} // 默认剪裁矩形大小，后续根据需要设置
            };
        VkPipelineViewportStateCreateInfo viewportState = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .viewportCount = 1, // 视口数量，通常为1
            .pViewports = &defaultViewport, // 后续根据需要设置视口信息
            .scissorCount = 1, // 剪裁矩形数量，通常为1
            .pScissors = &defaultScissor // 后续根据需要设置剪裁矩形信息
        };
        VkPipelineRasterizationStateCreateInfo rasterizationState = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
        
            .pNext = nullptr,
            .flags = 0, 
            .depthClampEnable = mPipelineConfig.rasterizationState.depthClampEnable,
            .rasterizerDiscardEnable = mPipelineConfig.rasterizationState.rasterizerDiscardEnable,
            .polygonMode = mPipelineConfig.rasterizationState.polygonMode,
            .cullMode = mPipelineConfig.rasterizationState.cullMode,
            .frontFace = mPipelineConfig.rasterizationState.frontFace,
            .depthBiasEnable = mPipelineConfig.rasterizationState.depthBiasEnable,
            .depthBiasConstantFactor = mPipelineConfig.rasterizationState.depthBiasConstantFactor,
            .depthBiasClamp = mPipelineConfig.rasterizationState.depthBiasClamp,
            .depthBiasSlopeFactor = mPipelineConfig.rasterizationState.depthBiasSlopeFactor,
            
            .lineWidth = mPipelineConfig.rasterizationState.lineWidth
        };
        VkPipelineMultisampleStateCreateInfo multisampleState = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .rasterizationSamples = mPipelineConfig.multisampleState.rasterizationSamples,
            .sampleShadingEnable = mPipelineConfig.multisampleState.sampleShadingEnable,
            .minSampleShading = mPipelineConfig.multisampleState.minSampleShading,
            .pSampleMask = nullptr, // 后续根据需要设置样本掩码
            .alphaToCoverageEnable = VK_FALSE, // 后续根据需要设置alpha-to-coverage
            .alphaToOneEnable = VK_FALSE // 后续根据需要设置alpha-to-one
        };
        VkPipelineDepthStencilStateCreateInfo depthStencilState = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .depthTestEnable = mPipelineConfig.depthStencilState.depthTestEnable,
            .depthWriteEnable = mPipelineConfig.depthStencilState.depthWriteEnable,
            .depthCompareOp = mPipelineConfig.depthStencilState.depthCompareOp,
            .depthBoundsTestEnable = mPipelineConfig.depthStencilState.depthBoundsTestEnable,
            .stencilTestEnable = mPipelineConfig.depthStencilState.stencilTestEnable,
            .front = {},
            .back = {},
            .minDepthBounds = 0.0f, // 后续根据需要设置深度范围测试的最小深度边界
            .maxDepthBounds = 0.0f  // 后续根据需要设置深度范围测试的最大深度边界
        };
        VkPipelineColorBlendStateCreateInfo colorBlendState = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .logicOpEnable = VK_FALSE, // 后续根据需要设置逻辑操作
            .logicOp = VK_LOGIC_OP_COPY, // 后续根据需要设置逻辑操作类型
            .attachmentCount = 1, // 颜色混合附件数量，通常为1
            .pAttachments = &mPipelineConfig.colorBlendAttachmentState, // 后续根据需要设置颜色混合附件状态信息
            .blendConstants = {0.0f, 0.0f, 0.0f, 0.0f} // 后续根据需要设置混合常量
        
        
        };

        VkPipelineDynamicStateCreateInfo dynamicState = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0, 
            .dynamicStateCount = static_cast<uint32_t>(mPipelineConfig.dynamicState.dynamicStates.size()),
            .pDynamicStates = mPipelineConfig.dynamicState.dynamicStates.data() // 后续根据
            //需要设置动态状态信息
        };
            VkGraphicsPipelineCreateInfo pipelineInfo = {
            .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .stageCount = ARRAY_SIZE(ShaderStageInfo),// 着色器阶段数量，这里是2个（顶点着色器和片段着色器）
            .pStages = ShaderStageInfo,     // 着色器阶段信息数组
            .pVertexInputState = &vertexInputState,   // 后续根据需要设置顶点输入状态信息
            .pInputAssemblyState = &inputAssemblyState, // 后续根据需要设置输入装配状态信息
            .pTessellationState = nullptr,  // 后续根据需要设置细分状态信息
            .pViewportState = &viewportState,      // 后续根据需要设置视口状态信息
            .pRasterizationState = &rasterizationState, // 后续根据需要设置光栅化状态信息
            .pMultisampleState = &multisampleState,   // 后续根据需要设置多重采样状态信息
            .pDepthStencilState = &depthStencilState,  // 后续根据需要设置深度模板状态信息
            .pColorBlendState = &colorBlendState,    // 后续根据需要设置颜色混合状态信息
            .pDynamicState = &dynamicState,       // 后续根据需要设置动态状态信息
            .layout = mPipelineLayout->GetHandle(),
            .renderPass = mRenderPass->GetHandle(),
            .subpass = 0,// 子通道索引，通常为0
            .basePipelineHandle = VK_NULL_HANDLE,
            .basePipelineIndex = 0};
        CALL_VK(vkCreateGraphicsPipelines(mDevice->GetHandle(), mDevice->GetPipelineCache(), 1, &pipelineInfo, nullptr, &mHandle)); // pipnelinecache是多个pipeline创建的时候可以优化性能
        LOG_T("{0}:Vulkan pipeline{1} created successfully", __FUNCTION__, (void *)mHandle);
        return VkResult();
    }

    void AdVKPipeline::Bind(VkCommandBuffer cmdBuffer)
    {
        vkCmdBindPipeline(cmdBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, mHandle);// 绑定图形管线到命令缓冲区
    }
    AdVKPipeline *AdVKPipeline::SetVertexInputState(std::vector<VkVertexInputBindingDescription> &vertexBindingDescriptions, std::vector<VkVertexInputAttributeDescription> &vertexAttributeDescriptions)
    {
        mPipelineConfig.vertexInputState.vertexBindingDescriptions = vertexBindingDescriptions;
        mPipelineConfig.vertexInputState.vertexAttributeDescriptions = vertexAttributeDescriptions;
        return this;
    }

    AdVKPipeline*   AdVKPipeline::SetInputAssemblyState(VkPrimitiveTopology topology, VkBool32 primitiveRestartEnable)
    {
        mPipelineConfig.inputAssemblyState.topology = topology;
        mPipelineConfig.inputAssemblyState.primitiveRestartEnable = primitiveRestartEnable;
        return this;
    }

    AdVKPipeline* AdVKPipeline::SetRasterizationState(const PipelineRasterizationStateCreateInfo &rasterizationState)
    {
        mPipelineConfig.rasterizationState = rasterizationState;
        return this;
    }
    AdVKPipeline* AdVKPipeline::SetMultisampleState(VkSampleCountFlagBits rasterizationSamples, VkBool32 sampleShadingEnable , float minSampleShading )
    {
        mPipelineConfig.multisampleState.rasterizationSamples = rasterizationSamples;
        mPipelineConfig.multisampleState.sampleShadingEnable = sampleShadingEnable;
        mPipelineConfig.multisampleState.minSampleShading = minSampleShading;
        return this;
    }

    AdVKPipeline* AdVKPipeline::SetDepthStencilState(const PipelineDepthStencilStateCreateInfo &depthStencilState)
    {
        mPipelineConfig.depthStencilState = depthStencilState;
        return this;
    }



    AdVKPipeline* AdVKPipeline::SetColorBlendAttachmentState(VkBool32 blendEnable, VkBlendFactor srcColorBlendFactor, VkBlendFactor dstColorBlendFactor, VkBlendFactor srcAlphaBlendFactor, VkBlendFactor dstAlphaBlendFactor, VkBlendOp alphaBlendOp)
    {
        mPipelineConfig.colorBlendAttachmentState.blendEnable = blendEnable;
        mPipelineConfig.colorBlendAttachmentState.srcColorBlendFactor = srcColorBlendFactor;
        mPipelineConfig.colorBlendAttachmentState.dstColorBlendFactor = dstColorBlendFactor;

        mPipelineConfig.colorBlendAttachmentState.srcAlphaBlendFactor = srcAlphaBlendFactor;
        mPipelineConfig.colorBlendAttachmentState.dstAlphaBlendFactor = dstAlphaBlendFactor;
        mPipelineConfig.colorBlendAttachmentState.alphaBlendOp = alphaBlendOp;
  
        return this;
    }

    AdVKPipeline* AdVKPipeline::SetDynamicState(const std::vector<VkDynamicState> &dynamicStates)
    {
        mPipelineConfig.dynamicState.dynamicStates = dynamicStates;
        return this;
    }

    AdVKPipeline* AdVKPipeline::EnableAlphaBlending()
    {
        mPipelineConfig.colorBlendAttachmentState={
            .blendEnable = VK_TRUE,
            .srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA,
            .dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA,
            .colorBlendOp = VK_BLEND_OP_ADD,
            .srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA,
            .dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO,
            .alphaBlendOp = VK_BLEND_OP_ADD,
            .colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT
        };
        return this;
    }

    AdVKPipeline* AdVKPipeline::EnableDepthTest(VkCompareOp depthCompareOp)
    {
        mPipelineConfig.depthStencilState.depthTestEnable = VK_TRUE;
        mPipelineConfig.depthStencilState.depthWriteEnable = VK_TRUE;
        mPipelineConfig.depthStencilState.depthCompareOp = VK_COMPARE_OP_LESS;// 默认使用小于比较操作符
        return this;
    }

}
