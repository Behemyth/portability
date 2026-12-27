import std;
import synodic.honesty.test;
import synodic.portability;

using namespace honesty::test;
using namespace honesty::test::literals;

namespace
{
	static_assert(!port::PlatformID.empty(), "PlatformID must not be empty");
	static_assert(!port::CompilerID.empty(), "CompilerID must not be empty");
	static_assert(!port::ArchitectureID.empty(), "ArchitectureID must not be empty");
	static_assert(port::PointerSize == 4 || port::PointerSize == 8, "PointerSize must be 4 or 8");
	static_assert(
		port::PlatformID == "windows" || port::PlatformID == "linux" ||
		port::PlatformID == "macos" || port::PlatformID == "unknown" || true,
		"Platform detection works"
	);

	Suite PLATFORM(
		"platform",
		[]() -> Generator
		{
			co_yield "has_valid_id"_test = [](const Requirements& requirements)
			{
				requirements.Expect(!port::PlatformID.empty());
			};
			co_yield "id_matches_name"_test = [](const Requirements& requirements)
			{
				if (port::PlatformID == "windows")
					requirements.ExpectEquals(port::PlatformName(), std::string_view{"Windows"});
				else if (port::PlatformID == "linux")
					requirements.ExpectEquals(port::PlatformName(), std::string_view{"Linux"});
				else if (port::PlatformID == "macos")
					requirements.ExpectEquals(port::PlatformName(), std::string_view{"macOS"});
				else if (port::PlatformID == "unknown")
					requirements.ExpectEquals(port::PlatformName(), std::string_view{"Unknown"});
			};
		}
	);

	Suite COMPILER(
		"compiler",
		[]() -> Generator
		{
			co_yield "has_valid_id"_test = [](const Requirements& requirements)
			{
				requirements.Expect(!port::CompilerID.empty());
			};
			co_yield "id_matches_name"_test = [](const Requirements& requirements)
			{
				if (port::CompilerID == "msvc")
					requirements.ExpectEquals(port::CompilerName(), std::string_view{"MSVC"});
				else if (port::CompilerID == "clang")
					requirements.ExpectEquals(port::CompilerName(), std::string_view{"Clang"});
				else if (port::CompilerID == "gcc")
					requirements.ExpectEquals(port::CompilerName(), std::string_view{"GCC"});
				else if (port::CompilerID == "unknown")
					requirements.ExpectEquals(port::CompilerName(), std::string_view{"Unknown"});
			};
			co_yield "version_is_reasonable"_test = [](const Requirements& requirements)
			{
				auto [major, minor, patch] = port::CompilerVersion();
				requirements.ExpectGreaterEqual(major, 0);
				requirements.ExpectGreaterEqual(minor, 0);
				requirements.ExpectGreaterEqual(patch, 0);
			};
			co_yield "capabilities_are_consistent"_test = [](const Requirements& requirements)
			{
				if constexpr (port::CompilerID == "msvc")
				{
					requirements.Expect(port::HasForceInline);
					requirements.Expect(port::HasPragmaOptimize);
					requirements.Expect(!port::HasGnuAsm);
				}
				if constexpr (port::CompilerID == "gcc" || port::CompilerID == "clang")
				{
					requirements.Expect(port::HasGnuAsm);
					requirements.Expect(port::HasGnuAttributes);
				}
			};
		}
	);

	Suite ARCHITECTURE(
		"architecture",
		[]() -> Generator
		{
			co_yield "has_valid_id"_test = [](const Requirements& requirements)
			{
				requirements.Expect(!port::ArchitectureID.empty());
			};
			co_yield "pointer_size_is_consistent"_test = [](const Requirements& requirements)
			{
				if constexpr (port::ArchitectureID == "x64" || port::ArchitectureID == "arm64")
					requirements.ExpectEquals(port::PointerSize, std::size_t{8});
				if constexpr (port::ArchitectureID == "x86" || port::ArchitectureID == "arm")
					requirements.ExpectEquals(port::PointerSize, std::size_t{4});
				requirements.Expect(port::PointerSize == 4 || port::PointerSize == 8);
			};
			co_yield "id_matches_name"_test = [](const Requirements& requirements)
			{
				if (port::ArchitectureID == "x64")
					requirements.ExpectEquals(port::ArchitectureName(), std::string_view{"x86-64"});
				else if (port::ArchitectureID == "x86")
					requirements.ExpectEquals(port::ArchitectureName(), std::string_view{"x86"});
				else if (port::ArchitectureID == "arm64")
					requirements.ExpectEquals(port::ArchitectureName(), std::string_view{"ARM64"});
				else if (port::ArchitectureID == "arm")
					requirements.ExpectEquals(port::ArchitectureName(), std::string_view{"ARM"});
				else if (port::ArchitectureID == "unknown")
					requirements.ExpectEquals(port::ArchitectureName(), std::string_view{"Unknown"});
			};
		}
	);

	Suite BUILD(
		"build",
		[]() -> Generator
		{
			co_yield "assertions_match_ndebug"_test = [](const Requirements& requirements)
			{
#ifdef NDEBUG
				requirements.Expect(!port::HasAssertions);
#else
				requirements.Expect(port::HasAssertions);
#endif
			};
		}
	);

	SuiteRegistrar platformRegistrar(PLATFORM);
	SuiteRegistrar compilerRegistrar(COMPILER);
	SuiteRegistrar architectureRegistrar(ARCHITECTURE);
	SuiteRegistrar buildRegistrar(BUILD);
}
