-- 定义项目名称和版本
set_project("sdcc_mcs51_project")
set_version("1.0.0")

-- 全局指定使用 sdcc 工具链
set_toolchains("sdcc")

-- 定义目标固件
target("firmware")
    -- 编译为二进制可执行文件（在 SDCC 中通常最终输出 .ihx 或 .hex 文件）
    set_kind("binary")
    
    -- 明确指定默认编译架构为 mcs51
    set_arch("mcs51")
    
    -- 添加源代码目录下的所有 C 文件
    add_files("src/**.c")
    
    -- 添加头文件搜索路径
    add_includedirs("include")
	
    add_cflags("--std-c23")


    -- ==========================================
    -- 以下为 SDCC 常用编译和链接选项（按需取消注释）
    -- ==========================================
    
    -- SDCC 默认的内存模型是 Small 模型（变量默认存放在内部 RAM）。
    -- 如果你的程序需要使用 Medium、Large 或 Huge 模型，可以通过以下方式显式指定：
    -- add_cflags("--model-large", {force = true})
    -- add_ldflags("--model-large", {force = true})
    
    -- 优化选项：
    -- 偏向代码体积优化：
    add_cflags("--opt-code-size", {force = true})
    -- 偏向代码执行速度优化：
    -- add_cflags("--opt-code-speed", {force = true})

    -- 链接器选项（内存布局调整）：
    -- 指定代码段起始地址 (默认值为 0)
    -- add_ldflags("--code-loc 0x0000", {force = true})
    -- 指定外部 RAM (xdata) 起始地址 (默认值为 0)
    -- add_ldflags("--xram-loc 0x0000", {force = true})
    -- 指定栈的起始位置
    -- add_ldflags("--stack-loc 0x20", {force = true})

    after_build(function (target)
        -- 获取编译输出的原始 .ihx 文件路径
        local targetfile = target:targetfile()
        local hexfile = path.join(target:targetdir(), target:name() .. ".hex")
        cprint("${green}[packihx]: ${clear}converting %s to %s", targetfile, hexfile)
        -- 运行 packihx 工具并捕获其输出（packihx 会将转换后的内容输出到 stdout）
        local output = os.iorunv("packihx", {targetfile})

        io.writefile(hexfile, output)
        
        cprint("${green}[packihx]: ${clear}generate hex success!")
    end)