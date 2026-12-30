project "spdlog"
    kind "StaticLib"
    language "C++"
    cppdialect "C++23"
    multiprocessorcompile "On"
    targetdir (outputdir .. "/bin/")
    objdir (outputdir .. "/obj")

    files 
    { 
        "include/spdlog/**.h",
        "src/**.cpp"
        
    }

    includedirs 
    {
        "include"
    }

    defines { "SPDLOG_COMPILED_LIB" }

    filter "configurations:Debug"
        runtime "Debug"
        defines {"DEBUG"}
        symbols "On"
    
    filter "Configurations:Release"
        runtime "Release"
        defines {"NDEBUG"}
        optimize "On"

        -- Windows
    filter { "system:windows" }
        toolset "msc"
        systemversion "latest"
        buildoptions
        {
            "/wd4251",
            "/utf-8"
        }

    filter { "system:windows", "platforms:x64" }
        architecture "x64"

    filter {"system:windows", "configurations:Debug" }
        -- Empty

    filter {"system:windows", "configurations:Release" }
        -- Empty