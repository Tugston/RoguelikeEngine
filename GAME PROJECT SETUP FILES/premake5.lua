workspace "RoguelikeEngine"
	architecture "x64"
	startproject "Game"

	configurations
	{
		"Debug",
		"Release",
		"Dist"
	}

    outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

    function CopyPDB(folderName)
	    return "{COPY} ../bin/" .. outputdir .. "/Engine/Engine.pdb ../bin/" .. outputdir .. "/" .. folderName
    end

project "Engine"
	location "Engine"
	kind "StaticLib"
	language "C"

	targetdir ("bin/" .. outputdir .. "/%{prj.name}")
	objdir ("bin-intermediates/" .. outputdir .. "/%{prj.name}")
	debugdir ("bin/" .. outputdir .. "/Game")

	files
	{
		"%{prj.name}/src/**.h",
		"%{prj.name}/src/**.c",
	}

	includedirs
	{
		"Engine/src",
		"Vendor/include",
	}

	links
	{
		"raylib"
	}

	libdirs
	{
		"Vendor/bin"
	}

	defines
	{
		"RAYLIB_STATIC"
	}

	filter "system:windows"
		cdialect "C17"
		staticruntime "Off"
		systemversion "latest"
		characterset ("Unicode")

		buildoptions
		{
			"/utf-8"
		}

		defines
		{
			"ENGINE_PLATFORM_WINDOWS",
			"_WINDLL",
			"FMT_USE_UTF8=1",
		}

		links
		{
			"winmm"
		}

	filter "configurations:Debug"
		runtime "Debug"
		defines "EG_DEBUG"
		symbols "On"
	filter "configurations:Release"
		runtime "Release"
		defines "EG_DEBUG"
		optimize "On"
	filter "configurations:Dist"
		runtime "Release"
		defines "EG_DIST"
		optimize "On"

project "Game"
	location "Game"
	kind "ConsoleApp"
	language "C"

	targetdir ("bin/" .. outputdir .. "/%{prj.name}")
	objdir ("bin-intermediates/" .. outputdir .. "/%{prj.name}")

	files
	{
		"%{prj.name}/src/**.h",
		"%{prj.name}/src/**.c"
	}

	includedirs
	{
		"Engine/src",
		"Vendor/include",
	}

	links
	{
		"Engine",
        "raylib"
	}

	dependson
	{
		"Engine"
	}

	libdirs
	{
		"bin/" .. outputdir .. "/Engine/Engine.lib",
        "Vendor/bin"
	}

	defines
	{
		"RAYLIB_STATIC"
	}

	filter "configurations:Debug"
		prebuildcommands
		{
			CopyPDB("Game")
		}
	filter "configurations:Release"
		prebuildcommands
		{
			CopyPDB("Game")
		}
	

	filter "system:windows"
		cppdialect "C++20"
		staticruntime "Off"
		systemversion "latest"
		characterset ("Unicode")

		buildoptions
		{
			"/utf-8"
		}

		defines
		{
			"ENGINE_PLATFORM_WINDOWS",
			"FMT_USE_UTF8=1"
		}

		links
		{
			"dwmapi",
			"winmm"
		}

	filter "configurations:Debug"
		runtime "Debug"
		defines "APP_DEBUG"
		symbols "On"
	filter "configurations:Release"
		runtime "Release"
		defines "APP_DEBUG"
		optimize "On"
	filter "configurations:Dist"
		runtime "Release"
		defines "APP_DIST"
		optimize "On"