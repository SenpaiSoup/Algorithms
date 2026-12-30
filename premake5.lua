workspace "Algorithms"
    configurations {"Debug", "Release"}
    platforms { "x64" }
    startproject "QuadTree"

    outputdir = "%{wks.location}/.build/%{prj.name}/%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

    vendorDir = {}
    vendorDir["spdlog"] = "%{wks.location}/Vendor/spdlog"

    coreDir = {}
    coreDir["Core"] = "%{wks.location}/Core"

    logdir = "%{wks.location}/Logs/%{prj.name}"

    group "Core"
        include "Core"

    group "Application"
        include "QuadTree"

    group "Vendors"
        include "Vendor/spdlog"