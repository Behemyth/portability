cmake_minimum_required(VERSION 4.5 FATAL_ERROR)

project(tests
	DESCRIPTION "Test project for the Portability library"
	LANGUAGES CXX
)

add_executable(tests unit/test_honesty.cpp)
set_target_properties(tests PROPERTIES
	CXX_STANDARD 23
	CXX_STANDARD_REQUIRED ON
	CXX_EXTENSIONS NO
)
target_link_libraries(tests PRIVATE
	synodic::portability
	synodic::honesty_testing
	synodic::honesty_main
)
if(COMMAND cppython_apply_test_runtime)
	cppython_apply_test_runtime(tests)
endif()
foreach(_test IN ITEMS
	"platform.has_valid_id|Platform.HasValidID"
	"platform.id_matches_name|Platform.IDMatchesName"
	"compiler.has_valid_id|Compiler.HasValidID"
	"compiler.id_matches_name|Compiler.IDMatchesName"
	"compiler.version_is_reasonable|Compiler.VersionIsReasonable"
	"compiler.capabilities_are_consistent|Compiler.CapabilitiesAreConsistent"
	"architecture.has_valid_id|Architecture.HasValidID"
	"architecture.pointer_size_is_consistent|Architecture.PointerSizeIsConsistent"
	"architecture.id_matches_name|Architecture.IDMatchesName"
	"build.assertions_match_ndebug|Build.AssertionsMatchNdebug"
)
	string(REPLACE "|" ";" _names "${_test}")
	list(GET _names 0 _honesty_name)
	list(GET _names 1 _ctest_name)
	string(REPLACE "." "\\." _match "${_honesty_name}")
	discover_tests(COMMAND tests
		DISCOVERY_ARGS list
		DISCOVERY_MATCH "^${_match}$"
		TEST_NAME "${_ctest_name}"
		TEST_ARGS --filter "${_honesty_name}"
		BUILD_DEPENDS tests
	)
endforeach()

if(CMAKE_CONFIGURATION_TYPES)
	set(_test_is_multi_config ON)
else()
	set(_test_is_multi_config OFF)
endif()
add_test(
	NAME test_package_consumer
	COMMAND ${CMAKE_COMMAND}
		"-DTEST_PROJECT_BINARY_DIR=${CMAKE_BINARY_DIR}"
		"-DTEST_SOURCE_DIR=${CMAKE_SOURCE_DIR}/test_package"
		"-DTEST_GENERATOR=${CMAKE_GENERATOR}"
		"-DTEST_GENERATOR_PLATFORM=${CMAKE_GENERATOR_PLATFORM}"
		"-DTEST_GENERATOR_TOOLSET=${CMAKE_GENERATOR_TOOLSET}"
		"-DTEST_CONFIG=$<CONFIG>"
		"-DTEST_BUILD_TYPE=${CMAKE_BUILD_TYPE}"
		"-DTEST_IS_MULTI_CONFIG=${_test_is_multi_config}"
		"-DTEST_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}"
		"-DTEST_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}"
		"-DTEST_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
		"-DTEST_CXX_FLAGS=${CMAKE_CXX_FLAGS}"
		"-DTEST_EXE_LINKER_FLAGS=${CMAKE_EXE_LINKER_FLAGS}"
		"-DTEST_CXX_STDLIB_MODULES_JSON=${CMAKE_CXX_STDLIB_MODULES_JSON}"
		-P "${CMAKE_CURRENT_LIST_DIR}/test_package.cmake"
)
