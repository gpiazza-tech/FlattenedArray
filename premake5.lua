workspace "FlattenedArray"
    architecture "x64"

    configurations
    {
        "Debug",
        "Release",
        "Dist"
    }

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

project "FlattenedArray"
    location "."
    kind "ConsoleApp"
    language "C++"
    cppdialect "C++17"
    staticruntime "on"

    targetdir ("bin/" .. outputdir .. "/%{prj.name}")
    objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

    files
    {
        "src/**.cpp",
        "src/**.h",
        "example/**.cpp",
        "example/**.h"
    }

    includedirs 
    {
        "src"
    }

    postbuildcommands 
    {
      -- copy res folder into output directory
      "{COPYDIR} %{path.getabsolute('res')} %{cfg.targetdir}/res"
    }

    filter "system:windows"
        systemversion "latest"
        toolset "msc-v145"

        buildoptions 
        {
            "/utf-8",
        }
    
    filter "configurations:Debug"
        runtime "Debug"
        symbols "on"

    filter "configurations:Release"
        runtime "Release"
        optimize "on"

    filter "configurations:Dist"
        runtime "Release"
        optimize "on"
