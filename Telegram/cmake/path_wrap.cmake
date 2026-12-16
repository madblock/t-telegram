set(parser_source "${CMAKE_CURRENT_SOURCE_DIR}/lib_ui/ui/text/text_word_parser.cpp")
set(parser_output "${CMAKE_CURRENT_BINARY_DIR}/path_wrap/text_word_parser.cpp")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${parser_source}")
file(READ "${parser_source}" parser_code)
set(parser_entry "bool WordParser::isLineBreak(int index) const {")
string(FIND "${parser_code}" "${parser_entry}" parser_position)
if (parser_position EQUAL -1)
    message(FATAL_ERROR "Review the Windows path wrapping hook in WordParser")
endif()
string(REPLACE "${parser_entry}" "${parser_entry}
	const auto hook = CurrentLineBreakOverride;
	if (hook && hook->target == &*_t) {
		if (const auto result = hook->check(_tText, index)) {
			return *result;
		}
	}" parser_code "${parser_code}")
file(CONFIGURE OUTPUT "${parser_output}" CONTENT
    "#include \"${CMAKE_CURRENT_SOURCE_DIR}/SourceFiles/ui/text_line_breaks.h\"
${parser_code}" @ONLY)
set_source_files_properties("${parser_source}"
    TARGET_DIRECTORY lib_ui
    PROPERTIES HEADER_FILE_ONLY ON)
target_sources(lib_ui PRIVATE "${parser_output}")

function(patch_mention_source name marker hook placement)
    set(source "${CMAKE_CURRENT_SOURCE_DIR}/lib_ui/ui/text/text_${name}.cpp")
    set(output "${CMAKE_CURRENT_BINARY_DIR}/path_wrap/text_${name}.cpp")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${source}")
    file(READ "${source}" code)
    string(FIND "${code}" "${marker}" position)
    if (position EQUAL -1)
        message(FATAL_ERROR "Review the Windows mention hook in text_${name}")
    endif()
    set(ui "${CMAKE_CURRENT_SOURCE_DIR}/SourceFiles/ui")
    set(include "#include \"${ui}/username_mention_${hook}.inc\"")
    if (placement STREQUAL "after")
        string(REPLACE "${marker}" "${marker}\n${include}" code "${code}")
    else()
        string(REPLACE "${marker}" "${include}\n${marker}" code "${code}")
    endif()
    file(CONFIGURE OUTPUT "${output}" CONTENT
        "#include \"${ui}/username_mention.h\"\n${code}" @ONLY)
    set_source_files_properties("${source}" TARGET_DIRECTORY lib_ui
        PROPERTIES HEADER_FILE_ONLY ON)
    target_sources(lib_ui PRIVATE "${output}")
endfunction()

patch_mention_source(stack_engine "_engine.shape(item);" shape after)
patch_mention_source(renderer "			if (_background.brush) {
				fillColorizedBackground(
					itemRange," paint before)
