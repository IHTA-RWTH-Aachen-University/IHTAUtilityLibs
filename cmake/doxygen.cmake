find_package (Doxygen COMPONENTS dot OPTIONAL_COMPONENTS mscgen dia)

macro (doxygen)

	set (options SIDEBAR_ONLY)
	set (oneValueArgs README_MAINPAGE ADD_DEV COLOR_STYLE LOGO)
	set (multiValueArgs SOURCES)
	cmake_parse_arguments (DOXY "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

	if (DOXYGEN_FOUND)

		CPMAddPackage (
			NAME doxygen-awesome
			GITHUB_REPOSITORY jothepro/doxygen-awesome-css
			VERSION 2.0.2
			DOWNLOAD_ONLY YES
		)

		execute_process (
			COMMAND ${DOXYGEN_EXECUTABLE} -w html ${CMAKE_BINARY_DIR}/header ${CMAKE_BINARY_DIR}/footer
					${CMAKE_BINARY_DIR}/style
		)
		file (READ ${CMAKE_BINARY_DIR}/header doc_header_tmp)
		string (
			REPLACE
				"</head>"
				[[<script type="text/javascript" src="$relpath^doxygen-awesome-darkmode-toggle.js"></script>
<script type="text/javascript" src="$relpath^doxygen-awesome-paragraph-link.js"></script>
<script type="text/javascript">
	DoxygenAwesomeDarkModeToggle.init()
	DoxygenAwesomeParagraphLink.init()
</script>
<!--BEGIN PROJECT_LOGO-->
<link rel="shortcut icon" href="$relpath^$projectlogo" type="image/x-icon" />
<!--END PROJECT_LOGO-->
</head>]]
				doc_header_tmp
				${doc_header_tmp}
		)

		file (WRITE ${CMAKE_BINARY_DIR}/header ${doc_header_tmp})
		unset (doc_header_tmp)

		set (DOXYGEN_GENERATE_TREEVIEW YES)
		set (DOXYGEN_HTML_EXTRA_STYLESHEET ${doxygen-awesome_SOURCE_DIR}/doxygen-awesome.css)

		if (DOXY_SIDEBAR_ONLY)
			list (APPEND DOXYGEN_HTML_EXTRA_STYLESHEET ${doxygen-awesome_SOURCE_DIR}/doxygen-awesome-sidebar-only.css
				  ${doxygen-awesome_SOURCE_DIR}/doxygen-awesome-sidebar-only-darkmode-toggle.css
			)
		endif ()

		if (DEFINED DOXY_COLOR_STYLE)
			list (APPEND DOXYGEN_HTML_EXTRA_STYLESHEET ${DOXY_COLOR_STYLE})
		endif ()

		set (DOXYGEN_HTML_COLORSTYLE_HUE 209)
		set (DOXYGEN_HTML_COLORSTYLE_SAT 255)
		set (DOXYGEN_HTML_COLORSTYLE_GAMMA 113)
		set (DOXYGEN_DOT_IMAGE_FORMAT svg)
		set (DOXYGEN_DOT_TRANSPARENT YES)
		set (DOXYGEN_INTERACTIVE_SVG YES)

		if (DEFINED DOXY_README_MAINPAGE)
			set (DOXYGEN_USE_MDFILE_AS_MAINPAGE ${DOXY_README_MAINPAGE})
		endif ()

		set (DOXYGEN_HTML_HEADER ${CMAKE_BINARY_DIR}/header)
		set (DOXYGEN_HTML_EXTRA_FILES ${doxygen-awesome_SOURCE_DIR}/doxygen-awesome-darkmode-toggle.js
									  ${doxygen-awesome_SOURCE_DIR}/doxygen-awesome-paragraph-link.js
		)

		if (DEFINED DOXY_LOGO)
			set (DOXYGEN_PROJECT_LOGO ${DOXY_LOGO})
			list (APPEND DOXYGEN_HTML_EXTRA_FILES ${DOXY_LOGO})
		endif ()

		if (DOXY_ADD_DEV)
			set (DOXYGEN_ENABLED_SECTIONS DEV)
		endif ()

		doxygen_add_docs (build_doc ${ARGV} ALL)

		set_property (TARGET build_doc PROPERTY FOLDER "utils")

	endif ()

endmacro ()
