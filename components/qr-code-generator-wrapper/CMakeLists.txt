# Wrapper for including nayuki QR code generator library.
# There is also a QR code generator library in the ESP-IDF components, which is based on the same library, 
# but it wraps the QR code generation in a c-style callback which is not needed. Furhermode, this contradicts
# the C++ style of the rest of the codebase, so we use the original library instead.
# The C++ implementation of the QR code generator library cannot be used as it requires exceptions, which are
# not suited for embedded systems. 

set(COMPONENT_DIR "${CMAKE_SOURCE_DIR}/external_components/QR-Code-generator/c")

idf_component_register(
    SRCS
        "${COMPONENT_DIR}/qrcodegen.c"
    INCLUDE_DIRS
        "${COMPONENT_DIR}"
)
