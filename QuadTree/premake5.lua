project "QuadTree"
    kind "ConsoleApp"
    language "C++"
    cppdialect "C++23"
    --staticruntime "On"
    multiprocessorcompile "On"
    targetdir (outputdir .. "/bin/")
    objdir (outputdir .. "/obj")

    defines
    {
        'LOG_DIRECTORY="%{logdir}"'
    }

    files
    {
        "include/**.hpp",
        "include/**.h",
        "src/**.cpp",
    }

    includedirs 
    {
        "include",
        "%{coreDir.Core}/include"
    }

    links
    { 
        "Core"
    }

     filter "configurations:Debug"
        runtime "Debug"
        defines { "DEBUG" }
        symbols "On"
        
    filter "configurations:Release"
        runtime "Release"
        defines { "NDEBUG" }
        optimize "On"


    -- Windows 
    filter { "system:windows", "platforms:x64" }
        toolset "msc"
        architecture "x64"
        systemversion "latest"
        buildoptions
        {
            "/wd4251",
            "/utf-8"
        }

        includedirs
        {
        }

    filter {"system:windows", "configurations:Debug" }
        libdirs 
        {

        }

        links
        {

        }

        postbuildcommands 
        {

        }
        

    filter {"system:windows", "configurations:Release" }
        libdirs 
        {

        }

        links
        {

        }