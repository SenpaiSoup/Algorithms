workspace "Algorithms"
    configurations {"Debug", "Release"}
    platforms { "x64" }
    startproject "QuadTree"

    outputdir = "%{wks.location}/.build/%{prj.name}/%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

    vendorDir = {}

    coreDir = {}
    coreDir["Core"] = "%{wks.location}/Core"

    group "Core"
        include "Core"

    group "Application"
        include "QuadTree"

    group "Vendors"