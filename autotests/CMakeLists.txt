find_package(Qt6 6.5 REQUIRED COMPONENTS Test)
set(CMAKE_AUTOMOC ON)

add_executable(tst_bmpwriter tst_bmpwriter.cpp ${CMAKE_SOURCE_DIR}/src/util/BmpWriter.cpp)
target_link_libraries(tst_bmpwriter Qt6::Core Qt6::Test)
add_test(NAME bmpwriter COMMAND tst_bmpwriter)

if(WITH_BITTORRENT)
	add_executable(tst_torrentpiecemap tst_torrentpiecemap.cpp ${CMAKE_SOURCE_DIR}/src/engines/TorrentPieceMap.cpp)
	target_link_libraries(tst_torrentpiecemap Qt6::Core Qt6::Test LibtorrentRasterbar::torrent-rasterbar)
	add_test(NAME torrentpiecemap COMMAND tst_torrentpiecemap)

	add_executable(tst_torrentsessionoptions tst_torrentsessionoptions.cpp)
	target_include_directories(tst_torrentsessionoptions PRIVATE ${CMAKE_SOURCE_DIR}/src)
	target_link_libraries(tst_torrentsessionoptions Qt6::Core Qt6::Network Qt6::Test)
	add_test(NAME torrentsessionoptions COMMAND tst_torrentsessionoptions)

	add_executable(tst_torrentseeding tst_torrentseeding.cpp)
	target_include_directories(tst_torrentseeding PRIVATE ${CMAKE_SOURCE_DIR}/src)
	target_link_libraries(tst_torrentseeding Qt6::Core Qt6::Test)
	add_test(NAME torrentseeding COMMAND tst_torrentseeding)

	add_executable(tst_torrentedgepieces tst_torrentedgepieces.cpp)
	target_include_directories(tst_torrentedgepieces PRIVATE ${CMAKE_SOURCE_DIR}/src)
	target_link_libraries(tst_torrentedgepieces Qt6::Core Qt6::Test)
	add_test(NAME torrentedgepieces COMMAND tst_torrentedgepieces)
endif(WITH_BITTORRENT)

add_executable(tst_legacyregex tst_legacyregex.cpp)
target_compile_definitions(tst_legacyregex PRIVATE DEFAULTS_CONF="${CMAKE_SOURCE_DIR}/data/defaults.conf")
target_link_libraries(tst_legacyregex Qt6::Core Qt6::Test)
add_test(NAME legacyregex COMMAND tst_legacyregex)

add_executable(tst_rssfeedparser tst_rssfeedparser.cpp)
target_link_libraries(tst_rssfeedparser Qt6::Core Qt6::Test)
add_test(NAME rssfeedparser COMMAND tst_rssfeedparser)

add_executable(tst_restapi tst_restapi.cpp ${CMAKE_SOURCE_DIR}/src/remote/RestApi.cpp)
target_include_directories(tst_restapi PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_restapi Qt6::Core Qt6::Test)
add_test(NAME restapi COMMAND tst_restapi)

add_executable(tst_settingsstring tst_settingsstring.cpp)
target_include_directories(tst_settingsstring PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_settingsstring Qt6::Core Qt6::Test)
add_test(NAME settingsstring COMMAND tst_settingsstring)

add_executable(tst_directorylisting tst_directorylisting.cpp
	${CMAKE_SOURCE_DIR}/src/remote/RestApi.cpp
	${CMAKE_SOURCE_DIR}/src/remote/DirectoryListing.cpp)
target_include_directories(tst_directorylisting PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/remote)
target_link_libraries(tst_directorylisting Qt6::Core Qt6::Test)
add_test(NAME directorylisting COMMAND tst_directorylisting)

add_executable(tst_rssresources tst_rssresources.cpp
	${CMAKE_SOURCE_DIR}/src/remote/RestApi.cpp
	${CMAKE_SOURCE_DIR}/src/remote/RssJson.cpp
	${CMAKE_SOURCE_DIR}/src/rss/RssEpisode.cpp
	${CMAKE_SOURCE_DIR}/src/rss/RssStore.cpp)
target_include_directories(tst_rssresources PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/rss ${CMAKE_SOURCE_DIR}/src/remote)
target_link_libraries(tst_rssresources Qt6::Core Qt6::Network Qt6::Test)
add_test(NAME rssresources COMMAND tst_rssresources)

add_executable(tst_scheduleresources tst_scheduleresources.cpp
	${CMAKE_SOURCE_DIR}/src/remote/RestApi.cpp
	${CMAKE_SOURCE_DIR}/src/remote/SchedulerJson.cpp
	${CMAKE_SOURCE_DIR}/src/SchedulerStore.cpp)
target_include_directories(tst_scheduleresources PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/remote)
target_link_libraries(tst_scheduleresources Qt6::Core Qt6::Network Qt6::Test)
add_test(NAME scheduleresources COMMAND tst_scheduleresources)

add_executable(tst_formvalidator tst_formvalidator.cpp ${CMAKE_SOURCE_DIR}/src/plugins/FormValidator.cpp)
target_include_directories(tst_formvalidator PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_formvalidator Qt6::Core Qt6::Test)
add_test(NAME formvalidator COMMAND tst_formvalidator)

set(plugin_core_SRCS
	${CMAKE_SOURCE_DIR}/src/plugins/FormValidator.cpp
	${CMAKE_SOURCE_DIR}/src/plugins/Task.cpp
	${CMAKE_SOURCE_DIR}/src/plugins/TaskManager.cpp
	${CMAKE_SOURCE_DIR}/src/plugins/TransferActions.cpp
	${CMAKE_SOURCE_DIR}/src/Logger.cpp)

add_executable(tst_taskmanager tst_taskmanager.cpp ${plugin_core_SRCS})
target_include_directories(tst_taskmanager PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_taskmanager Qt6::Core Qt6::Test)
add_test(NAME taskmanager COMMAND tst_taskmanager)

add_executable(tst_transferactions tst_transferactions.cpp ${plugin_core_SRCS})
target_include_directories(tst_transferactions PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_transferactions Qt6::Core Qt6::Test)
add_test(NAME transferactions COMMAND tst_transferactions)

# fatrat.h pulls in QNetworkProxy, and QIcon in a GUI build (see tst_pyplugins).
set(fatrat_h_LIBS Qt6::Core Qt6::Network)
if(WITH_GUI)
	set(fatrat_h_LIBS ${fatrat_h_LIBS} Qt6::Gui)
endif(WITH_GUI)

foreach(variant testaction testaction_needsgui testaction_wrongapi testaction_legacy
	testaction_noinit testaction_norequires testaction_throws)
	add_library(${variant} MODULE plugins/testaction.cpp)
	set_target_properties(${variant} PROPERTIES PREFIX "")
	target_include_directories(${variant} PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_BINARY_DIR})
	target_link_libraries(${variant} PRIVATE ${fatrat_h_LIBS})
	if(APPLE)
		# macOS ld refuses undefined symbols unless told they come from the host at load time
		target_link_options(${variant} PRIVATE -undefined dynamic_lookup)
	endif(APPLE)
endforeach()
target_compile_definitions(testaction_needsgui PRIVATE TESTACTION_NEEDS_GUI)
target_compile_definitions(testaction_wrongapi PRIVATE TESTACTION_API_VERSION=999)
target_compile_definitions(testaction_legacy PRIVATE TESTACTION_LEGACY)
target_compile_definitions(testaction_noinit PRIVATE TESTACTION_NO_INIT)
target_compile_definitions(testaction_norequires PRIVATE TESTACTION_NO_REQUIRES_GUI)
target_compile_definitions(testaction_throws PRIVATE TESTACTION_INIT_THROWS)

add_executable(tst_pluginloader tst_pluginloader.cpp ${plugin_core_SRCS}
	${CMAKE_SOURCE_DIR}/src/plugins/PluginLoader.cpp)
target_include_directories(tst_pluginloader PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_compile_definitions(tst_pluginloader PRIVATE
	TESTACTION_PATH="$<TARGET_FILE:testaction>"
	TESTACTION_NEEDSGUI_PATH="$<TARGET_FILE:testaction_needsgui>"
	TESTACTION_WRONGAPI_PATH="$<TARGET_FILE:testaction_wrongapi>"
	TESTACTION_LEGACY_PATH="$<TARGET_FILE:testaction_legacy>"
	TESTACTION_NOINIT_PATH="$<TARGET_FILE:testaction_noinit>"
	TESTACTION_NOREQUIRES_PATH="$<TARGET_FILE:testaction_norequires>"
	TESTACTION_THROWS_PATH="$<TARGET_FILE:testaction_throws>")
# The plugins resolve registerTransferAction() & co. from the executable, as they do from fatrat.
set_target_properties(tst_pluginloader PROPERTIES ENABLE_EXPORTS ON)
target_link_libraries(tst_pluginloader ${fatrat_h_LIBS} Qt6::Test ${CMAKE_DL_LIBS})
add_dependencies(tst_pluginloader testaction testaction_needsgui testaction_wrongapi testaction_legacy
	testaction_noinit testaction_norequires testaction_throws)
add_test(NAME pluginloader COMMAND tst_pluginloader)

if(WITH_WEBINTERFACE)
	add_executable(tst_resttasks tst_resttasks.cpp ${plugin_core_SRCS}
		${CMAKE_SOURCE_DIR}/src/remote/RestApi.cpp
		${CMAKE_SOURCE_DIR}/src/remote/RestTasks.cpp
		${CMAKE_SOURCE_DIR}/src/remote/TasksJson.cpp)
	target_include_directories(tst_resttasks PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/remote)
	target_link_libraries(tst_resttasks Qt6::Core Qt6::Test)
	add_test(NAME resttasks COMMAND tst_resttasks)

	add_executable(tst_taskpush tst_taskpush.cpp ${plugin_core_SRCS}
		${CMAKE_SOURCE_DIR}/src/remote/TaskPush.cpp
		${CMAKE_SOURCE_DIR}/src/remote/TasksJson.cpp)
	target_include_directories(tst_taskpush PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/remote)
	target_link_libraries(tst_taskpush Qt6::Core Qt6::Test)
	add_test(NAME taskpush COMMAND tst_taskpush)
endif(WITH_WEBINTERFACE)

if(WITH_TUI)
	foreach(t format httpclient store keymap render connection settings extensions options properties)
		add_executable(tst_tui_${t} tst_tui_${t}.cpp)
		target_link_libraries(tst_tui_${t} fatrat_tui_core Qt6::Test)
		add_test(NAME tui_${t} COMMAND tst_tui_${t})
	endforeach()
endif(WITH_TUI)

if(WITH_PYPLUGINS)
	add_executable(tst_pluginmanifest tst_pluginmanifest.cpp
		${CMAKE_SOURCE_DIR}/src/python/PluginManifest.cpp)
	target_include_directories(tst_pluginmanifest PRIVATE ${CMAKE_SOURCE_DIR}/src)
	target_compile_definitions(tst_pluginmanifest PRIVATE
		EXAMPLE_REPO_DIR="${CMAKE_SOURCE_DIR}/examples/plugin-repo")
	target_link_libraries(tst_pluginmanifest Qt6::Core Qt6::Test)
	add_test(NAME pluginmanifest COMMAND tst_pluginmanifest)

	add_executable(tst_pluginsettingsvalues tst_pluginsettingsvalues.cpp
		${CMAKE_SOURCE_DIR}/src/engines/PluginSettingsValues.cpp)
	target_include_directories(tst_pluginsettingsvalues PRIVATE ${CMAKE_SOURCE_DIR}/src)
	target_link_libraries(tst_pluginsettingsvalues Qt6::Core Qt6::Test)
	add_test(NAME pluginsettingsvalues COMMAND tst_pluginsettingsvalues)

	add_executable(tst_restplugins tst_restplugins.cpp
		${CMAKE_SOURCE_DIR}/src/remote/RestApi.cpp
		${CMAKE_SOURCE_DIR}/src/remote/RestPlugins.cpp
		${CMAKE_SOURCE_DIR}/src/python/PluginRepository.cpp
		${CMAKE_SOURCE_DIR}/src/python/PluginManifest.cpp)
	target_include_directories(tst_restplugins PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/remote)
	target_link_libraries(tst_restplugins Qt6::Core Qt6::Test)
	add_test(NAME restplugins COMMAND tst_restplugins)

	add_executable(tst_pluginrepository tst_pluginrepository.cpp
		${CMAKE_SOURCE_DIR}/src/python/PluginRepository.cpp
		${CMAKE_SOURCE_DIR}/src/python/PluginManifest.cpp)
	target_include_directories(tst_pluginrepository PRIVATE ${CMAKE_SOURCE_DIR}/src)
	target_link_libraries(tst_pluginrepository Qt6::Core Qt6::Test)
	add_test(NAME pluginrepository COMMAND tst_pluginrepository)

	add_executable(tst_pyplugins tst_pyplugins.cpp pystubs.cpp
		${CMAKE_SOURCE_DIR}/src/python/PyVM.cpp
		${CMAKE_SOURCE_DIR}/src/python/PyRef.cpp
		${CMAKE_SOURCE_DIR}/src/python/PyPython.cpp
		${CMAKE_SOURCE_DIR}/src/python/PyCore.cpp
		${CMAKE_SOURCE_DIR}/src/python/PyModule.cpp
		${CMAKE_SOURCE_DIR}/src/python/PyPlugin.cpp
		${CMAKE_SOURCE_DIR}/src/Logger.cpp)
	target_include_directories(tst_pyplugins PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/python)
	target_compile_definitions(tst_pyplugins PRIVATE
		FATRAT_PYTHON_RUNTIME="${CMAKE_SOURCE_DIR}/data/python"
		EXAMPLE_PLUGIN_DIR="${CMAKE_SOURCE_DIR}/examples/plugin-repo/dummy")
	# Qt6::Gui only in a GUI build: that is where DelayedIcon pulls in QIcon.
	set(tst_pyplugins_LIBS Qt6::Core Qt6::Network Qt6::Xml Qt6::Test pybind11::embed)
	if(WITH_GUI)
		set(tst_pyplugins_LIBS ${tst_pyplugins_LIBS} Qt6::Gui)
	endif(WITH_GUI)
	target_link_libraries(tst_pyplugins ${tst_pyplugins_LIBS})
	add_test(NAME pyplugins COMMAND tst_pyplugins)
endif(WITH_PYPLUGINS)

if(WITH_GUI)
	find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)

	add_executable(tst_formwidgets tst_formwidgets.cpp ${CMAKE_SOURCE_DIR}/src/FormWidgets.cpp)
	target_include_directories(tst_formwidgets PRIVATE ${CMAKE_SOURCE_DIR}/src)
	target_link_libraries(tst_formwidgets Qt6::Widgets Qt6::Test)
	add_test(NAME formwidgets COMMAND tst_formwidgets)
	set_tests_properties(formwidgets PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

	add_executable(tst_formdialog tst_formdialog.cpp ${plugin_core_SRCS}
		${CMAKE_SOURCE_DIR}/src/FormWidgets.cpp
		${CMAKE_SOURCE_DIR}/src/FormDialog.cpp)
	target_include_directories(tst_formdialog PRIVATE ${CMAKE_SOURCE_DIR}/src)
	target_link_libraries(tst_formdialog ${fatrat_h_LIBS} Qt6::Widgets Qt6::Test)
	add_test(NAME formdialog COMMAND tst_formdialog)
	set_tests_properties(formdialog PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif(WITH_GUI)

add_executable(tst_uploadtarget tst_uploadtarget.cpp)
target_include_directories(tst_uploadtarget PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_uploadtarget Qt6::Core Qt6::Test)
add_test(NAME uploadtarget COMMAND tst_uploadtarget)

add_executable(tst_watchfile tst_watchfile.cpp ${CMAKE_SOURCE_DIR}/src/watch/WatchFile.cpp)
target_include_directories(tst_watchfile PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_watchfile Qt6::Core Qt6::Test)
add_test(NAME watchfile COMMAND tst_watchfile)

add_executable(tst_watchfolderscanner tst_watchfolderscanner.cpp
	${CMAKE_SOURCE_DIR}/src/watch/WatchFolderScanner.cpp
	${CMAKE_SOURCE_DIR}/src/watch/WatchFile.cpp)
target_include_directories(tst_watchfolderscanner PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_watchfolderscanner Qt6::Core Qt6::Test)
add_test(NAME watchfolderscanner COMMAND tst_watchfolderscanner)

add_executable(tst_watchfolderstatus tst_watchfolderstatus.cpp ${CMAKE_SOURCE_DIR}/src/watch/WatchFolderStatus.cpp)
target_include_directories(tst_watchfolderstatus PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_watchfolderstatus Qt6::Core Qt6::Test)
add_test(NAME watchfolderstatus COMMAND tst_watchfolderstatus)

add_executable(tst_watchfolderservice tst_watchfolderservice.cpp
	${CMAKE_SOURCE_DIR}/src/watch/WatchFolderService.cpp
	${CMAKE_SOURCE_DIR}/src/watch/WatchFolderScanner.cpp
	${CMAKE_SOURCE_DIR}/src/watch/WatchFolderStatus.cpp
	${CMAKE_SOURCE_DIR}/src/watch/WatchFile.cpp
	${CMAKE_SOURCE_DIR}/src/Logger.cpp)
target_include_directories(tst_watchfolderservice PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_watchfolderservice Qt6::Core Qt6::Test)
add_test(NAME watchfolderservice COMMAND tst_watchfolderservice)

add_executable(tst_metalinksourcestore tst_metalinksourcestore.cpp ${CMAKE_SOURCE_DIR}/src/engines/MetalinkSourceStore.cpp)
target_include_directories(tst_metalinksourcestore PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_BINARY_DIR})
target_link_libraries(tst_metalinksourcestore Qt6::Core Qt6::Test)
add_test(NAME metalinksourcestore COMMAND tst_metalinksourcestore)

add_executable(tst_retrypolicy tst_retrypolicy.cpp)
target_include_directories(tst_retrypolicy PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_retrypolicy Qt6::Core Qt6::Test)
add_test(NAME retrypolicy COMMAND tst_retrypolicy)

add_executable(tst_defaultsconf tst_defaultsconf.cpp)
target_compile_definitions(tst_defaultsconf PRIVATE SOURCE_DIR="${CMAKE_SOURCE_DIR}")
target_link_libraries(tst_defaultsconf Qt6::Core Qt6::Test)
add_test(NAME defaultsconf COMMAND tst_defaultsconf)

add_executable(tst_httpmultipart tst_httpmultipart.cpp)
target_include_directories(tst_httpmultipart PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(tst_httpmultipart Qt6::Core Qt6::Test OpenSSL::SSL OpenSSL::Crypto)
add_test(NAME httpmultipart COMMAND tst_httpmultipart)
