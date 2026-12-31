# Sets compiler warning flags for the specified target.
#
# Parameters:
#   TARGET - The target to which the compiler warning flags will be applied.
#   SUPPRESS - Optional list of warnings to disable, each added as -Wno-<warning>.
#
# Usage:
#   SET_COMPILER_WARNING_FLAGS(TARGET <target> [SUPPRESS <warning>...])
# Keep the flags in sync with WARNING_FLAGS in `wscript`: when changing one list, change the other.
FUNCTION(SET_COMPILER_WARNING_FLAGS)
    CMAKE_PARSE_ARGUMENTS(COMPILER_WARNING
                          ""
                          "TARGET"
                          "SUPPRESS"
                          ${ARGN}
    )
    IF (NOT DEFINED COMPILER_WARNING_TARGET)
        MESSAGE(FATAL_ERROR "SET_COMPILER_WARNING_FLAGS: No target provided.")
    ENDIF (NOT DEFINED COMPILER_WARNING_TARGET)
    TARGET_COMPILE_OPTIONS(${COMPILER_WARNING_TARGET} PRIVATE
                           -Werror=all
                           -Werror=cast-align=strict
                           -Werror=conversion
                           -Werror=duplicated-branches
                           -Werror=duplicated-cond
                           -Werror=extra
                           -Werror=float-equal
                           -Werror=format-security
                           -Werror=format=2
                           -Werror=logical-op
                           -Werror=missing-include-dirs
                           -Werror=nonnull
                           -Werror=null-dereference
                           -Werror=pedantic
                           -Werror=shadow
                           -Werror=sign-conversion
                           -Werror=switch
                           -Werror=unused
                           -Werror=unused-const-variable
                           -Werror=unused-function
                           -Werror=unused-local-typedefs
                           -Werror=unused-parameter
                           -Werror=unused-result
                           -Werror=unused-variable
                           -Werror=useless-cast
                           -Werror=write-strings
    )
    # After the -Werror flags, so these win.
    IF (DEFINED COMPILER_WARNING_SUPPRESS)
        FOREACH (warning IN LISTS COMPILER_WARNING_SUPPRESS)
            TARGET_COMPILE_OPTIONS(${COMPILER_WARNING_TARGET} PRIVATE "-Wno-${warning}")
        ENDFOREACH ()
        MESSAGE(WARNING "SET_COMPILER_WARNING_FLAGS: disabled for ${COMPILER_WARNING_TARGET}: ${COMPILER_WARNING_SUPPRESS}")
    ENDIF ()
ENDFUNCTION(SET_COMPILER_WARNING_FLAGS)

# Builds and links the target with AddressSanitizer and UndefinedBehaviorSanitizer. Any finding aborts it.
#
# Parameters:
#   TARGET - The target to which the sanitizer flags will be applied.
#
# Usage:
#   SET_SANITIZER_FLAGS(TARGET <target>)
FUNCTION(SET_SANITIZER_FLAGS)
    CMAKE_PARSE_ARGUMENTS(SANITIZER_FLAGS
                          ""
                          "TARGET"
                          ""
                          ${ARGN}
    )
    IF (NOT DEFINED SANITIZER_FLAGS_TARGET)
        MESSAGE(FATAL_ERROR "SET_SANITIZER_FLAGS: No target provided.")
    ENDIF (NOT DEFINED SANITIZER_FLAGS_TARGET)
    SET(flags -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    TARGET_COMPILE_OPTIONS(${SANITIZER_FLAGS_TARGET} PRIVATE ${flags})
    TARGET_LINK_OPTIONS(${SANITIZER_FLAGS_TARGET} PRIVATE ${flags})
ENDFUNCTION(SET_SANITIZER_FLAGS)
