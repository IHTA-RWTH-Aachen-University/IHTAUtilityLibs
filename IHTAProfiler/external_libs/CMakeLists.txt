# nlojmann json is a populer lib, check if it has been added before.
if (NOT TARGET nlohmann_json::nlohmann_json)
	CPMAddPackage (
		NAME nlohmann_json
		GITHUB_REPOSITORY nlohmann/json
		VERSION 3.10.1
		OPTIONS "JSON_BuildTests OFF" "JSON_Install ON"
	)
endif ()
