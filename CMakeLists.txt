cmake_minimum_required(VERSION 3.21)

project(GNWidgets VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# AUTOMOC/AUTOUIC/AUTORCC 生成的文件（moc_*.cpp、qrc_*.cpp 等）在配置阶段并不存在，
# 无法通过 source_group 指定；用这几个全局属性让 IDE（如 VS 的解决方案资源管理器）
# 把它们统一归到一个 “Generated Files” 过滤器里，不再和源码混在同一层。
set_property(GLOBAL PROPERTY AUTOGEN_SOURCE_GROUP "Generated Files")
set_property(GLOBAL PROPERTY AUTOMOC_SOURCE_GROUP "Generated Files")
set_property(GLOBAL PROPERTY AUTOUIC_SOURCE_GROUP "Generated Files")
set_property(GLOBAL PROPERTY AUTORCC_SOURCE_GROUP "Generated Files")

# ---------------------------------------------------------------------------
# 查找 Qt6（配合“傻瓜式构建”：不传 -DCMAKE_PREFIX_PATH 也能自动找到本机 Qt）
#   查找顺序：
#     1. 命令行传入的 CMAKE_PREFIX_PATH / Qt6_DIR（用户显式指定，优先）
#     2. 环境变量 QTDIR / QT_ROOT / QT_INSTALL_PREFIX
#     3. 本机 Qt 默认安装目录 C:/Qt/6.*/ 下与当前编译器匹配的套件（取最新版本）
# ---------------------------------------------------------------------------
find_package(Qt6 6.10 QUIET COMPONENTS Core Gui Widgets)

if(NOT Qt6_FOUND)
	# 1) 环境变量提示的 Qt 安装目录
	foreach(gn_env_var QTDIR QT_ROOT QT_INSTALL_PREFIX)
		if(DEFINED ENV{${gn_env_var}})
			file(TO_CMAKE_PATH "$ENV{${gn_env_var}}" gn_env_path)
			if(EXISTS "${gn_env_path}/lib/cmake/Qt6/Qt6Config.cmake")
				list(APPEND CMAKE_PREFIX_PATH "${gn_env_path}")
			endif()
		endif()
	endforeach()

	# 2) 本机 Qt 默认安装位置，按编译器挑选套件（MSVC 用 msvc*_64，MinGW 用 mingw*）
	if(MSVC)
		set(gn_qt_kit_globs "C:/Qt/6.*/msvc*_64")
	elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
		set(gn_qt_kit_globs "C:/Qt/6.*/mingw*_64")
	else()
		set(gn_qt_kit_globs "")
	endif()

	foreach(gn_glob IN LISTS gn_qt_kit_globs)
		file(GLOB gn_qt_candidates LIST_DIRECTORIES true "${gn_glob}")
		if(gn_qt_candidates)
			# NATURAL 排序保证 6.10 排在 6.9 之后，再取最新的一个
			list(SORT gn_qt_candidates COMPARE NATURAL)
			list(REVERSE gn_qt_candidates)
			foreach(gn_candidate IN LISTS gn_qt_candidates)
				if(EXISTS "${gn_candidate}/lib/cmake/Qt6/Qt6Config.cmake")
					list(APPEND CMAKE_PREFIX_PATH "${gn_candidate}")
					message(STATUS "自动检测到 Qt6：${gn_candidate}")
					break()
				endif()
			endforeach()
		endif()
	endforeach()

	find_package(Qt6 6.10 QUIET COMPONENTS Core Gui Widgets)
endif()

if(NOT Qt6_FOUND)
	message(FATAL_ERROR
		"未找到 Qt6（要求 6.10 及以上）。\n"
		"请先安装 Qt，然后任选一种方式告知本工程 Qt 的位置：\n"
		"  1) 配置时指定：cmake -S . -B build -DCMAKE_PREFIX_PATH=C:/Qt/6.10.1/msvc2022_64\n"
		"  2) 设置环境变量 QTDIR=C:/Qt/6.10.1/msvc2022_64\n"
		"  3) 把 Qt 安装到 C:/Qt/6.10.1/msvc2022_64（默认位置可被自动检测）\n"
		"下载地址：https://www.qt.io/download-open-source")
endif()

# 单配置生成器（Ninja、MinGW Makefiles）未指定构建类型时默认 Debug
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	set(CMAKE_BUILD_TYPE Debug CACHE STRING "构建类型" FORCE)
endif()

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(RES_DIR ${CMAKE_CURRENT_SOURCE_DIR}/res)

# 按当前目录结构组织：头文件与对应的实现文件成对放在一起
set(PROJECT_FILES
	# src 根目录
	${SRC_DIR}/main.cpp
	${SRC_DIR}/launcherapp.h
	${SRC_DIR}/launcherapp.cpp
	${SRC_DIR}/mainwindow.h
	${SRC_DIR}/mainwindow.cpp
	${SRC_DIR}/utils.hpp

	# src/customui 自定义控件
	${SRC_DIR}/customui/gnbuttons.h
	${SRC_DIR}/customui/gnbuttons.cpp
	${SRC_DIR}/customui/gnpopupwidget.h
	${SRC_DIR}/customui/gnpopupwidget.cpp

	# 资源
	${RES_DIR}/resource.qrc
)

add_executable(${PROJECT_NAME} WIN32
	${PROJECT_FILES}
)

# 兜底：AUTORCC 生成的 qrc_*.cpp 在部分 CMake 版本里不会被 AUTOGEN_SOURCE_GROUP 归组，
# 这里再用正则把它们也放进同一个 “Generated Files” 过滤器
source_group("Generated Files" REGULAR_EXPRESSION "${CMAKE_BINARY_DIR}/generated/")

# src 作为根包含目录，customui 下的头文件通过 "customui/xxx.h" 引用
target_include_directories(${PROJECT_NAME} PRIVATE
	${SRC_DIR}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
	Qt6::Core
	Qt6::Gui
	Qt6::Widgets
)

if(MSVC)
	target_compile_options(${PROJECT_NAME} PRIVATE /W3 /wd4996)
endif()

# 可执行文件（以及 PDB、资源库等其它产物）统一输出到 <源码>/build/debug 或 <源码>/build/release
# Debug 走 debug 目录，其余配置（Release、RelWithDebInfo、MinSizeRel）走 release 目录
set(GN_OUTPUT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/$<IF:$<CONFIG:Debug>,debug,release>)

set_target_properties(${PROJECT_NAME} PROPERTIES
	WIN32_EXECUTABLE TRUE
	RUNTIME_OUTPUT_DIRECTORY ${GN_OUTPUT_DIR}
	LIBRARY_OUTPUT_DIRECTORY ${GN_OUTPUT_DIR}
	ARCHIVE_OUTPUT_DIRECTORY ${GN_OUTPUT_DIR}
	PDB_OUTPUT_DIRECTORY ${GN_OUTPUT_DIR}
	COMPILE_PDB_OUTPUT_DIRECTORY ${GN_OUTPUT_DIR}
	# moc_*.cpp、qrc_*.cpp 等中间文件统一生成到 build\generated，
	# 不再散落在构建目录根部的 <target>_autogen 里
	AUTOGEN_BUILD_DIR "${CMAKE_BINARY_DIR}/generated"
)

# ---------------------------------------------------------------------------
# 构建完成后自动查找并部署 Qt 运行时依赖
# 把 exe 需要的 Qt DLL、平台插件（platforms/qwindows*.dll）等拷到 exe 同级目录，
# 这样 build/debug、build/release 里是可直接运行/分发的完整目录。
# ---------------------------------------------------------------------------

# 优先使用 Qt6 提供的 windeployqt 导入目标，老版本 Qt 没有该目标时从 qmake 目录查找
set(GN_WINDEPLOYQT "")
if(TARGET Qt6::windeployqt)
	set(GN_WINDEPLOYQT "$<TARGET_FILE:Qt6::windeployqt>")
else()
	get_target_property(GN_QMAKE Qt6::qmake IMPORTED_LOCATION)
	if(GN_QMAKE)
		get_filename_component(GN_QT_BIN_DIR "${GN_QMAKE}" DIRECTORY)
		find_program(GN_WINDEPLOYQT_EXE NAMES windeployqt HINTS "${GN_QT_BIN_DIR}")
		if(GN_WINDEPLOYQT_EXE)
			set(GN_WINDEPLOYQT "${GN_WINDEPLOYQT_EXE}")
		endif()
	endif()
endif()

if(GN_WINDEPLOYQT)
	add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
		COMMAND "${GN_WINDEPLOYQT}"
			--$<IF:$<CONFIG:Debug>,debug,release>
			--no-translations
			--no-system-d3d-compiler
			--no-opengl-sw
			--dir "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
			"$<TARGET_FILE:${PROJECT_NAME}>"
		COMMENT "部署 Qt 依赖库到 $<TARGET_FILE_DIR:${PROJECT_NAME}>"
		VERBATIM
	)
else()
	message(WARNING "未找到 windeployqt，构建后不会自动拷贝 Qt 运行库；请检查 Qt 套件是否完整")
endif()
