# Helpers for the targets of this project.

# Builds a target as C99 without extensions.
#
# Parameters:
#   TARGET: the target.
MACRO(SET_CMAKE_TARGET_PROPERTIES)
    CMAKE_PARSE_ARGUMENTS(TARGET_PROPERTIES
                          ""
                          "TARGET"
                          ""
                          ${ARGN}
    )
    IF (NOT DEFINED TARGET_PROPERTIES_TARGET)
        MESSAGE(FATAL_ERROR "SET_CMAKE_TARGET_PROPERTIES: No target provided.")
    ENDIF ()
    SET_TARGET_PROPERTIES(${TARGET_PROPERTIES_TARGET} PROPERTIES C_STANDARD 99 C_EXTENSIONS OFF)
ENDMACRO(SET_CMAKE_TARGET_PROPERTIES)
